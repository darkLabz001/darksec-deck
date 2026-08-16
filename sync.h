#pragma once
#include <Preferences.h>
#include "sdlog.h"
#include "ble.h"

// DarkWars cloud sync: the deck has no internet of its own, so the phone
// dashboard pulls the WiGLE CSV here and pushes it to darkseclabs.com with
// the user's device API key (stored in NVS).

extern double gpsLat, gpsLon;
extern bool   gpsFix;
extern String gpsTime;

static Preferences syncPrefs;
static String syncApiKey;

static void sync_load() {
  syncPrefs.begin("darksync", false);
  syncApiKey = syncPrefs.getString("apikey", "");
  syncPrefs.end();
}

static void sync_saveKey(const String &k) {
  syncApiKey = k;
  syncPrefs.begin("darksync", false);
  syncPrefs.putString("apikey", k);
  syncPrefs.end();
}

static String syncConfigJson() {
  String k = syncApiKey;
  k.replace("\\", "\\\\"); k.replace("\"", "\\\"");
  return "{\"site\":\"https://darkseclabs.com\",\"apikey\":\"" + k + "\"}";
}

// Build the WiGLE CSV for upload: /DARKSEC/wardrive.csv from SD, plus BLE
// rows (current scan, tagged with phone GPS) when includeBle. Capped to
// protect RAM on large multi-session logs / direct device uploads.
static String syncBuildCsv(bool includeBle, size_t cap = 131072) {
  String csv;
  if (sdReady && SD.exists("/DARKSEC/wardrive.csv")) {
    File f = SD.open("/DARKSEC/wardrive.csv", FILE_READ);
    if (f) {
      while (f.available() && csv.length() < cap) csv += (char)f.read();
      f.close();
    }
  }
  if (includeBle && gpsFix && bleTabN > 0) {
    if (!csv.length())
      csv += String("WigleWifi-1.4,appRelease=1.0,model=ESP32-C5,release=1.0,device=DARKSEC_C5,display=") +
             WIGLE_DISPLAY + ",board=" + WIGLE_BOARD + ",brand=DARKSEC\n";
    if (csv.indexOf("MAC,SSID,AuthMode") < 0)
      csv += "MAC,SSID,AuthMode,FirstSeen,Channel,RSSI,CurrentLatitude,CurrentLongitude,AltitudeMeters,AccuracyMeters,Type\n";
    for (int i = 0; i < bleTabN; i++) {
      if (csv.length() >= cap) break;
      String nm = bleTab[i].name; nm.replace(",", " ");
      csv += String(bleTab[i].addr) + "," + nm + ",," + gpsTime + ",0," + String(bleTab[i].rssi) +
             "," + String(gpsLat, 6) + "," + String(gpsLon, 6) + ",0,10,BLE\n";
    }
  }
  return csv;
}
