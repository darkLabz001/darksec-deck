#pragma once
#include <NimBLEDevice.h>
#include "sdlog.h"

// BLE scanner (NimBLE) with tracker detection (AirTag/Find My, Tile, SmartTag).
#define BLE_MAX 64
struct BleDev { char addr[18]; char name[24]; int8_t rssi; uint8_t kind; uint16_t hits; };
// kind: 0 generic, 1 AirTag/FindMy, 2 Tile, 3 Samsung SmartTag, 4 named device
static BleDev bleTab[BLE_MAX];
static int    bleTabN = 0;
static volatile bool bleActive = false;
static uint32_t bleUntil = 0;
static bool bleInited = false;

static void bleReset() { bleTabN = 0; memset(bleTab, 0, sizeof(bleTab)); }

class DsBleCB : public NimBLEScanCallbacks {
  void onResult(const NimBLEAdvertisedDevice *d) override {
    std::string as = d->getAddress().toString();
    for (int i = 0; i < bleTabN; i++) {
      if (strncmp(bleTab[i].addr, as.c_str(), 17) == 0) {
        bleTab[i].hits++; bleTab[i].rssi = d->getRSSI(); return;
      }
    }
    if (bleTabN >= BLE_MAX) return;
    BleDev &e = bleTab[bleTabN];
    strncpy(e.addr, as.c_str(), 17); e.addr[17] = 0;
    std::string nm = d->getName();
    strncpy(e.name, nm.c_str(), 23); e.name[23] = 0;
    e.rssi = d->getRSSI(); e.hits = 1;
    e.kind = nm.length() ? 4 : 0;
    if (d->getManufacturerDataCount() > 0) {
      std::string md = d->getManufacturerData(0);
      if (md.length() >= 2) {
        uint16_t cid = (uint8_t)md[0] | ((uint8_t)md[1] << 8);
        if (cid == 0x004C) {                 // Apple
          if (md.length() >= 3 && (uint8_t)md[2] == 0x12) e.kind = 1; // Find My / AirTag
        } else if (cid == 0x0087) e.kind = 2; // Tile
        else if (cid == 0x0075) e.kind = 3;   // Samsung SmartTag
      }
    }
    bleTabN++;
  }
};
static DsBleCB dsBleCB;

static void ble_init() {
  if (bleInited) return;
  NimBLEDevice::init("DARKSEC");
  bleInited = true;
}

static void ble_start(uint32_t secs) {
  ble_init();
  bleReset();
  NimBLEScan *s = NimBLEDevice::getScan();
  s->setScanCallbacks(&dsBleCB, false);
  s->setActiveScan(true);
  s->setInterval(80);
  s->setWindow(60);
  s->start(0, false);                  // continuous, non-blocking
  bleActive = true;
  bleUntil = millis() + secs * 1000UL;
}

static void ble_stop() {
  if (!bleActive) return;
  NimBLEDevice::getScan()->stop();
  bleActive = false;
  for (int i = 0; i < bleTabN; i++) {
    const char *k = bleTab[i].kind == 1 ? "AIRTAG/FINDMY" : bleTab[i].kind == 2 ? "TILE" :
                    bleTab[i].kind == 3 ? "SAMSUNGTAG" : bleTab[i].kind == 4 ? "NAMED" : "BLE";
    String nm = bleTab[i].name; nm.replace(",", " ");
    sdlog_finding(String("BLE,") + bleTab[i].addr + "," + nm + "," + String(bleTab[i].rssi) + "," + k);
  }
}

static void ble_tick() { if (bleActive && millis() >= bleUntil) ble_stop(); }

static String bleJson() {
  String j = "{\"scanning\":" + String(bleActive ? "true" : "false") + ",\"n\":" + String(bleTabN) + ",\"devices\":[";
  for (int i = 0; i < bleTabN; i++) {
    if (i) j += ",";
    String nm = bleTab[i].name; nm.replace("\\", "\\\\"); nm.replace("\"", "\\\"");
    const char *k = bleTab[i].kind == 1 ? "AIRTAG" : bleTab[i].kind == 2 ? "TILE" :
                    bleTab[i].kind == 3 ? "SMARTTAG" : bleTab[i].kind == 4 ? "NAMED" : "BLE";
    j += "{\"addr\":\"" + String(bleTab[i].addr) + "\",\"name\":\"" + nm + "\",\"rssi\":" + String(bleTab[i].rssi) +
         ",\"hits\":" + String(bleTab[i].hits) + ",\"kind\":\"" + k + "\"}";
  }
  j += "]}";
  return j;
}
