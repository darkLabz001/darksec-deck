#pragma once
#include <esp_wifi.h>
#include <string.h>
#include <Arduino.h>
#include "sdlog.h"

// Promiscuous-mode 802.11 capture engine.
// Populates all tables from one RX callback: probes, EAPOL/handshakes,
// deauth events (defensive), and beacons (flock / evil-twin detection).

#define CAP_MAX_PROBE 40
#define CAP_MAX_EAPOL 24
#define CAP_MAX_AP    64

#define CAP_MAX_CLIENT 48

struct CapProbe  { uint8_t mac[6]; char ssid[33]; uint32_t last; uint16_t hits; };
struct CapEapol  { uint8_t ap[6]; uint8_t cl[6]; uint8_t kind; uint32_t last; }; // kind:1 handshake,2 pmkid
struct CapAp     { uint8_t bssid[6]; char ssid[33]; uint8_t ch; int8_t rssi; };
struct CapClient { uint8_t mac[6]; uint8_t bssid[6]; int8_t rssi; uint16_t hits; };

static CapProbe  capProbe[CAP_MAX_PROBE];  static int capProbeN = 0;
static CapEapol  capEapol[CAP_MAX_EAPOL];  static int capEapolN = 0;
static CapAp     capAp[CAP_MAX_AP];        static int capApN = 0;
static CapClient capClient[CAP_MAX_CLIENT];static int capClientN = 0;
static volatile uint32_t capDeauth = 0;  // deauth/disassoc frames observed
static volatile uint32_t capPkts   = 0;  // total packets seen
static volatile bool     capActive = false;

static bool macEq(const uint8_t *a, const uint8_t *b) { return memcmp(a, b, 6) == 0; }

static void capReset() {
  capProbeN = capEapolN = capApN = capClientN = 0;
  capDeauth = capPkts = 0;
  memset(capProbe, 0, sizeof(capProbe));
  memset(capEapol, 0, sizeof(capEapol));
  memset(capAp, 0, sizeof(capAp));
  memset(capClient, 0, sizeof(capClient));
}

static bool isKnownAp(const uint8_t *mac) {
  for (int i = 0; i < capApN; i++) if (macEq(capAp[i].bssid, mac)) return true;
  return false;
}

static void addClient(const uint8_t *mac, const uint8_t *bssid, int8_t rssi) {
  // ignore broadcast/multicast and our own frames
  if (mac[0] & 0x01) return;
  for (int i = 0; i < capClientN; i++) {
    if (macEq(capClient[i].mac, mac)) {
      capClient[i].hits++; capClient[i].rssi = rssi;
      if (bssid && !(bssid[0] & 0x01)) memcpy(capClient[i].bssid, bssid, 6);
      return;
    }
  }
  if (capClientN < CAP_MAX_CLIENT) {
    memcpy(capClient[capClientN].mac, mac, 6);
    if (bssid) memcpy(capClient[capClientN].bssid, bssid, 6);
    capClient[capClientN].rssi = rssi; capClient[capClientN].hits = 1;
    capClientN++;
  }
}

static void addBeacon(const uint8_t *bssid, const uint8_t *d, int len, uint8_t ch, int8_t rssi) {
  // SSID tag for beacon is at offset 36 (12 bytes fixed params after 24-byte hdr)
  char ssid[33] = {0};
  if (len > 38 && d[36] == 0x00) {
    uint8_t sl = d[37];
    if (sl > 32) sl = 32;
    if (38 + sl <= len) { memcpy(ssid, d + 38, sl); ssid[sl] = 0; }
  }
  for (int i = 0; i < capApN; i++) {
    if (macEq(capAp[i].bssid, bssid)) { capAp[i].rssi = rssi; capAp[i].ch = ch; return; }
  }
  if (capApN < CAP_MAX_AP) {
    memcpy(capAp[capApN].bssid, bssid, 6);
    strncpy(capAp[capApN].ssid, ssid, 32);
    capAp[capApN].ch = ch; capAp[capApN].rssi = rssi;
    capApN++;
  }
}

static void addProbe(const uint8_t *mac, const uint8_t *d, int len) {
  char ssid[33] = {0};
  if (len > 26 && d[24] == 0x00) {   // probe-req tags start at offset 24
    uint8_t sl = d[25];
    if (sl > 32) sl = 32;
    if (26 + sl <= len) { memcpy(ssid, d + 26, sl); ssid[sl] = 0; }
  }
  for (int i = 0; i < capProbeN; i++) {
    if (macEq(capProbe[i].mac, mac) && strcmp(capProbe[i].ssid, ssid) == 0) {
      capProbe[i].hits++; capProbe[i].last = millis(); return;
    }
  }
  if (capProbeN < CAP_MAX_PROBE) {
    memcpy(capProbe[capProbeN].mac, mac, 6);
    strncpy(capProbe[capProbeN].ssid, ssid, 32);
    capProbe[capProbeN].hits = 1; capProbe[capProbeN].last = millis();
    capProbeN++;
  }
}

static void addEapol(const uint8_t *ap, const uint8_t *cl, const uint8_t *eapol, int elen) {
  uint8_t kind = 1;  // handshake by default
  // EAPOL-Key: type byte at eapol[1]==3 (Key). PMKID lives in RSN KDE of message 1.
  // Heuristic: message-1 (key data length > 0, ACK bit set) often carries PMKID.
  if (elen > 95) kind = 2;  // long key-data blob => likely PMKID/M1
  for (int i = 0; i < capEapolN; i++) {
    if (macEq(capEapol[i].ap, ap) && macEq(capEapol[i].cl, cl)) {
      capEapol[i].last = millis(); if (kind == 2) capEapol[i].kind = 2; return;
    }
  }
  if (capEapolN < CAP_MAX_EAPOL) {
    memcpy(capEapol[capEapolN].ap, ap, 6);
    memcpy(capEapol[capEapolN].cl, cl, 6);
    capEapol[capEapolN].kind = kind; capEapol[capEapolN].last = millis();
    capEapolN++;
  }
}

static void capture_cb(void *buf, wifi_promiscuous_pkt_type_t type) {
  const wifi_promiscuous_pkt_t *p = (wifi_promiscuous_pkt_t *)buf;
  const uint8_t *d = p->payload;
  int len = p->rx_ctrl.sig_len;
  if (len < 24) return;
  capPkts++;
  sdlog_push(d, len);   // copy raw frame to PCAP ring buffer (fast; SD write happens in loop)

  uint8_t fc = d[0];
  uint8_t ftype = (fc >> 2) & 0x3;
  uint8_t sub   = (fc >> 4) & 0xF;
  const uint8_t *a1 = d + 4, *a2 = d + 10, *a3 = d + 16;

  if (ftype == 0) {              // management
    if (sub == 8)      addBeacon(a3, d, len, p->rx_ctrl.channel, p->rx_ctrl.rssi);
    else if (sub == 4) addProbe(a2, d, len);
    else if (sub == 12 || sub == 10) capDeauth++;   // deauth / disassoc
  } else if (ftype == 2) {       // data
    // Track client stations: transmitter (a2) associated with BSSID (a3)
    addClient(a2, a3, p->rx_ctrl.rssi);
    int hdr = 24;
    if (sub & 0x8) hdr += 2;     // QoS data
    if (len > hdr + 8 && d[hdr + 6] == 0x88 && d[hdr + 7] == 0x8E) {
      addEapol(a3, a1, d + hdr + 8, len - hdr - 8);   // EAPOL
    }
  }
}

static void capture_start(uint8_t ch) {
  esp_wifi_set_promiscuous(false);
  esp_wifi_set_channel(ch, WIFI_SECOND_CHAN_NONE);
  esp_wifi_set_promiscuous_rx_cb(&capture_cb);
  esp_wifi_set_promiscuous(true);
  capActive = true;
}

static void capture_stop(uint8_t homeCh) {
  esp_wifi_set_promiscuous(false);
  esp_wifi_set_channel(homeCh, WIFI_SECOND_CHAN_NONE);
  capActive = false;
}

static String macStr(const uint8_t *m) {
  char b[18];
  sprintf(b, "%02X:%02X:%02X:%02X:%02X:%02X", m[0], m[1], m[2], m[3], m[4], m[5]);
  return String(b);
}

static void jsonEscape(String &s) { s.replace("\\", "\\\\"); s.replace("\"", "\\\""); }

// Full capture snapshot as JSON
static String captureJson() {
  String j = "{\"pkts\":" + String(capPkts) + ",\"deauth\":" + String(capDeauth);
  j += ",\"probes\":[";
  for (int i = 0; i < capProbeN; i++) {
    String ss = capProbe[i].ssid; jsonEscape(ss);
    if (i) j += ",";
    j += "{\"mac\":\"" + macStr(capProbe[i].mac) + "\",\"ssid\":\"" + ss + "\",\"hits\":" + String(capProbe[i].hits) + "}";
  }
  j += "],\"eapol\":[";
  for (int i = 0; i < capEapolN; i++) {
    if (i) j += ",";
    j += "{\"ap\":\"" + macStr(capEapol[i].ap) + "\",\"client\":\"" + macStr(capEapol[i].cl) + "\",\"kind\":\"" + String(capEapol[i].kind == 2 ? "PMKID" : "HANDSHAKE") + "\"}";
  }
  j += "],\"clients\":[";
  for (int i = 0; i < capClientN; i++) {
    if (i) j += ",";
    j += "{\"mac\":\"" + macStr(capClient[i].mac) + "\",\"bssid\":\"" + macStr(capClient[i].bssid) + "\",\"rssi\":" + String(capClient[i].rssi) + ",\"hits\":" + String(capClient[i].hits) + "}";
  }
  // Flock/evil-twin: group beacons by SSID, report those with >1 BSSID
  j += "],\"flock\":[";
  bool ff = true;
  for (int i = 0; i < capApN; i++) {
    if (!capAp[i].ssid[0]) continue;
    int cnt = 0;
    bool dup = false;
    for (int k = 0; k < i; k++) if (strcmp(capAp[k].ssid, capAp[i].ssid) == 0) { dup = true; break; }
    if (dup) continue;
    for (int k = 0; k < capApN; k++) if (strcmp(capAp[k].ssid, capAp[i].ssid) == 0) cnt++;
    if (cnt > 1) {
      String ss = capAp[i].ssid; jsonEscape(ss);
      if (!ff) j += ","; ff = false;
      j += "{\"ssid\":\"" + ss + "\",\"bssids\":" + String(cnt) + "}";
    }
  }
  j += "]}";
  return j;
}
