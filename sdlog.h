#pragma once
#include <SD.h>
#include <SPI.h>
#include <Arduino.h>
#include "boards.h"

// SD logging: ring-buffered PCAP writer (LINKTYPE_IEEE802_11 = 105) + findings CSV.
// capture_cb() (WiFi task) only copies bytes into the ring buffer; the slow SD
// writes are drained from loop() so the RX callback stays fast.

#define RB_SIZE   32768
#define SNAP_LEN  256
#define PCAP_MAX_BYTES (4UL * 1024 * 1024)   // rotate/stop pcap at 4MB

static uint8_t  rb[RB_SIZE];
static volatile size_t rbHead = 0, rbTail = 0;
static bool     sdReady   = false;
static File     pcapFile;
static bool     pcapOpen  = false;
static uint32_t pcapPkts  = 0;
static uint32_t pcapBytes = 0;
static char     pcapName[40] = {0};
static uint16_t pcapSeq   = 0;

static bool sdlog_init(SPIClass &spi) {
  if (SD.begin(SD_CS_PIN, spi, 20000000)) {
    sdReady = true;
    if (!SD.exists("/DARKSEC")) SD.mkdir("/DARKSEC");
  }
  return sdReady;
}

static inline size_t rbFree() { return (rbTail + RB_SIZE - rbHead - 1) % RB_SIZE; }

static inline void rbPut(const uint8_t *d, size_t n) {
  for (size_t i = 0; i < n; i++) { rb[rbHead] = d[i]; rbHead = (rbHead + 1) % RB_SIZE; }
}

// Called from the WiFi RX callback — copy only, no SD I/O here.
static void sdlog_push(const uint8_t *pkt, uint16_t len) {
  if (!pcapOpen) return;
  uint16_t cap = (len > SNAP_LEN) ? SNAP_LEN : len;
  size_t need = 16 + cap;
  if (rbFree() < need) return;              // drop if buffer full
  uint32_t us = micros();
  uint32_t ts_s = us / 1000000, ts_us = us % 1000000, cl = cap;
  uint8_t hdr[16];
  memcpy(hdr, &ts_s, 4); memcpy(hdr + 4, &ts_us, 4);
  memcpy(hdr + 8, &cl, 4); memcpy(hdr + 12, &cl, 4);
  rbPut(hdr, 16);
  rbPut(pkt, cap);
}

static void pcap_start() {
  if (!sdReady || pcapOpen) return;
  snprintf(pcapName, sizeof(pcapName), "/DARKSEC/cap%03u.pcap", pcapSeq++);
  pcapFile = SD.open(pcapName, FILE_WRITE);
  if (!pcapFile) return;
  // PCAP global header
  uint8_t gh[24];
  uint32_t magic = 0xa1b2c3d4; uint16_t vmaj = 2, vmin = 4;
  uint32_t zone = 0, sig = 0, snap = SNAP_LEN, net = 105; // 105 = IEEE802.11
  memcpy(gh, &magic, 4); memcpy(gh + 4, &vmaj, 2); memcpy(gh + 6, &vmin, 2);
  memcpy(gh + 8, &zone, 4); memcpy(gh + 12, &sig, 4);
  memcpy(gh + 16, &snap, 4); memcpy(gh + 20, &net, 4);
  pcapFile.write(gh, 24);
  pcapOpen = true; pcapPkts = 0; pcapBytes = 24;
  rbHead = rbTail = 0;
}

static void pcap_stop() {
  if (!pcapOpen) return;
  pcapOpen = false;
  // drain remainder
  while (rbTail != rbHead) { pcapFile.write(rb[rbTail]); rbTail = (rbTail + 1) % RB_SIZE; }
  pcapFile.flush();
  pcapFile.close();
}

// Drain ring buffer to SD — call from loop().
static void sdlog_drain() {
  if (!pcapOpen) return;
  uint8_t chunk[256]; int n = 0;
  while (rbTail != rbHead && n < 256) { chunk[n++] = rb[rbTail]; rbTail = (rbTail + 1) % RB_SIZE; }
  if (n) {
    pcapFile.write(chunk, n);
    pcapBytes += n;
    static uint32_t sinceFlush = 0;
    if ((sinceFlush += n) > 8192) { pcapFile.flush(); sinceFlush = 0; }
  }
  if (pcapBytes >= PCAP_MAX_BYTES) pcap_stop();  // cap file size
}

// Append a line to the findings CSV.
static void sdlog_finding(const String &line) {
  if (!sdReady) return;
  File f = SD.open("/DARKSEC/findings.csv", FILE_APPEND);
  if (f) { f.println(line); f.close(); }
}

// --- Wigle-format wardriving log ---
static void wardrive_header() {
  if (!sdReady) return;
  if (SD.exists("/DARKSEC/wardrive.csv")) return;   // header once
  File f = SD.open("/DARKSEC/wardrive.csv", FILE_WRITE);
  if (!f) return;
  f.printf("WigleWifi-1.4,appRelease=1.0,model=ESP32-C5,release=1.0,device=DARKSEC_C5,display=%s,board=%s,brand=DARKSEC\n",
           WIGLE_DISPLAY, WIGLE_BOARD);
  f.println("MAC,SSID,AuthMode,FirstSeen,Channel,RSSI,CurrentLatitude,CurrentLongitude,AltitudeMeters,AccuracyMeters,Type");
  f.close();
}

static void wardrive_row(const String &mac, String ssid, const String &auth, int ch,
                         int rssi, double lat, double lon, const String &tstamp) {
  if (!sdReady) return;
  ssid.replace(",", " ");
  File f = SD.open("/DARKSEC/wardrive.csv", FILE_APPEND);
  if (!f) return;
  f.printf("%s,%s,%s,%s,%d,%d,%.6f,%.6f,0,10,WIFI\n",
           mac.c_str(), ssid.c_str(), auth.c_str(), tstamp.c_str(), ch, rssi, lat, lon);
  f.close();
}

// JSON: SD status + file list
static String sdStatusJson() {
  String j = "{\"ready\":" + String(sdReady ? "true" : "false");
  j += ",\"pcap\":\"" + String(pcapOpen ? pcapName : "") + "\"";
  j += ",\"bytes\":" + String(pcapBytes) + ",\"files\":[";
  if (sdReady) {
    File dir = SD.open("/DARKSEC");
    bool first = true;
    if (dir) {
      File e = dir.openNextFile();
      while (e) {
        if (!e.isDirectory()) {
          if (!first) j += ","; first = false;
          j += "{\"name\":\"" + String(e.name()) + "\",\"size\":" + String(e.size()) + "}";
        }
        e = dir.openNextFile();
      }
      dir.close();
    }
  }
  j += "]}";
  return j;
}
