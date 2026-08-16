#pragma once
#include <WiFi.h>
#include <HTTPClient.h>
#include <Preferences.h>
#include <Arduino.h>
#include "sync.h"

// Direct internet upload: the deck joins a configured WiFi (home router or a
// phone hotspot) and pushes the wardrive CSV itself — to darkseclabs.com and
// to WiGLE — instead of depending on the phone browser as a bridge.
// Credentials live in NVS (namespace "darksync"), never in source.

static Preferences netPrefs;
static String netSsid, netPass, wigleName, wigleKey;
static uint32_t netConnectStart = 0;
static bool    netConnecting = false;

static void net_load() {
  netPrefs.begin("darksync", false);
  netSsid   = netPrefs.getString("stassid", "");
  netPass   = netPrefs.getString("stapass", "");
  wigleName = netPrefs.getString("wglname", "");
  wigleKey  = netPrefs.getString("wglkey", "");
  netPrefs.end();
}

static void net_save(const String &ssid, const String &pass, const String &wn, const String &wk) {
  if (ssid.length()) netSsid = ssid;
  if (pass.length()) netPass = pass;
  if (wn.length())   wigleName = wn;
  if (wk.length())   wigleKey = wk;
  netPrefs.begin("darksync", false);
  if (ssid.length()) netPrefs.putString("stassid", netSsid);
  if (pass.length()) netPrefs.putString("stapass", netPass);
  if (wn.length())   netPrefs.putString("wglname", wigleName);
  if (wk.length())   netPrefs.putString("wglkey", wigleKey);
  netPrefs.end();
}

static bool net_connected() { return WiFi.status() == WL_CONNECTED; }

// One-shot STA connect to the saved network; blocks up to timeoutMs.
// SoftAP stays up, but the radio may hop channels while associated.
static bool net_connect(uint32_t timeoutMs) {
  if (!netSsid.length()) return false;
  if (!net_connected()) {
    WiFi.mode(WIFI_AP_STA);
    WiFi.setSleep(false);
    WiFi.begin(netSsid.c_str(), netPass.c_str());
    netConnectStart = millis();
    netConnecting = true;
  }
  while (netConnecting && millis() - netConnectStart < timeoutMs) {
    if (WiFi.status() == WL_CONNECTED) { netConnecting = false; return true; }
    delay(100);
  }
  netConnecting = false;
  if (WiFi.status() == WL_CONNECTED) return true;
  WiFi.disconnect();
  return false;
}

static void net_disconnect() {
  netConnecting = false;
  WiFi.disconnect();   // STA only; SoftAP keeps running
}

static void net_jsonEscape(String &s) { s.replace("\\", "\\\\"); s.replace("\"", "\\\""); }

static String netConfigJson() {
  String ssid = netSsid; net_jsonEscape(ssid);
  String wgn = wigleName; net_jsonEscape(wgn);
  String j = "{\"connected\":" + String(net_connected() ? "true" : "false");
  j += ",\"ssid\":\"" + ssid + "\",\"ip\":\"" + WiFi.localIP().toString() + "\"";
  j += ",\"rssi\":" + String(WiFi.status() == WL_CONNECTED ? WiFi.RSSI() : 0);
  j += ",\"wglname\":\"" + wgn + "\",\"has_wgl\":" + String(wigleKey.length() ? "true" : "false") + "}";
  return j;
}

static String net_err(const char *msg) {
  return String("{\"ok\":false,\"error\":\"") + msg + "\"}";
}

static String net_upload_darkwars() {
  if (!net_connected() && !net_connect(15000))
    return net_err("deck not online - save WiFi + connect first");
  String csv = syncBuildCsv(true, 65536);
  if (!csv.length()) { net_disconnect(); return net_err("no wardrive data yet"); }
  netPrefs.begin("darksync", false);
  String key = netPrefs.getString("apikey", "");
  netPrefs.end();
  if (!key.length()) { net_disconnect(); return net_err("no device API key - save one in SYNC tab"); }

  HTTPClient h;
  h.setTimeout(30000);
  h.begin("https://darkseclabs.com/api/upload/wigle");
  h.addHeader("Content-Type", "text/plain");
  h.addHeader("X-API-Key", key);
  int code = h.POST(csv);
  String body = (code > 0) ? h.getString() : "";
  h.end();
  net_disconnect();

  int pts = 0, nw = 0, nb = 0;
  int i = body.indexOf("\"points_earned\":");
  if (i >= 0) pts = atoi(body.c_str() + i + 16);
  i = body.indexOf("\"new_networks\":");
  if (i >= 0) nw = atoi(body.c_str() + i + 15);
  i = body.indexOf("\"new_ble\":");
  if (i >= 0) nb = atoi(body.c_str() + i + 10);
  String j = "{\"ok\":" + String(code == 200 ? "true" : "false") + ",\"http\":" + String(code) +
             ",\"pts\":" + String(pts) + ",\"new_networks\":" + String(nw) + ",\"new_ble\":" + String(nb) + "}";
  if (code != 200 && body.length()) {
    body.replace("\"", "'"); body.replace("\\", " ");
    if (body.length() > 160) body = body.substring(0, 160);
    j += ",\"detail\":\"" + body + "\"";
  }
  return j;
}

static String net_upload_wigle() {
  if (!net_connected() && !net_connect(15000))
    return net_err("deck not online - save WiFi + connect first");
  if (!wigleName.length() || !wigleKey.length()) {
    net_disconnect();
    return net_err("no WiGLE API name/key saved");
  }
  String csv = syncBuildCsv(false, 65536);
  if (!csv.length()) { net_disconnect(); return net_err("no wardrive data yet"); }

  String boundary = "----DARKSEC" + String((uint32_t)esp_random(), HEX);
  String body = "--" + boundary + "\r\n";
  body += "Content-Disposition: form-data; name=\"file\"; filename=\"wardrive.csv\"\r\n";
  body += "Content-Type: text/csv\r\n\r\n";
  body += csv;
  body += "\r\n--" + boundary + "--\r\n";

  HTTPClient h;
  h.setTimeout(45000);
  h.begin("https://api.wigle.net/api/v2/file/upload");
  h.addHeader("Content-Type", "multipart/form-data; boundary=" + boundary);
  h.setAuthorization(wigleName.c_str(), wigleKey.c_str());
  int code = h.POST(body);
  String r = (code > 0) ? h.getString() : "";
  h.end();
  net_disconnect();

  bool ok = code == 200;
  String j = "{\"ok\":" + String(ok ? "true" : "false") + ",\"http\":" + String(code) + "}";
  if (!ok && r.length()) {
    r.replace("\"", "'"); r.replace("\\", " ");
    if (r.length() > 160) r = r.substring(0, 160);
    j += ",\"detail\":\"" + r + "\"";
  }
  return j;
}
