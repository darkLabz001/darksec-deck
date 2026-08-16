# DARKSEC Deck

ESP32-C5 wardriving firmware for the DarkWars platform (darkseclabs.com).

- Scans WiGLE CSVs of surrounding Wi-Fi (plus BLE/ADS-B rows), logs them to SD,
  and syncs them to the DarkWars API for points.
- Runs a SoftAP (`DARKSEC_C5`) with a web UI for upload/config.
- GPS bridge: tiny HTTPS page served on `192.168.4.1:8443` so the phone browser
  will grant `navigator.geolocation`; fixes feed the CSV logger.
- Device API key is stored in NVS, never in source.

## Boards

| Board          | Header           |
|----------------|------------------|
| Waveshare ESP32-C5-LCD-1.47 | `boards/waveshare_c5lcd.h` |
| LilyGo T-Dongle (ESP32-C5)  | `boards/tdongle_c5.h` |

## Build

Waveshare ESP32-C5-LCD-1.47 (default):

```sh
arduino-cli compile --fqbn "esp32:esp32:esp32c5:FlashSize=4M,PartitionScheme=huge_app,CDCOnBoot=cdc" .
```

LilyGo T-Dongle C5 (16MB flash, ST7735 80x160, APA102 LED):

```sh
arduino-cli compile --fqbn "esp32:esp32:esp32c5:FlashSize=16M,PartitionScheme=app3M_fat9M_16MB,CDCOnBoot=cdc" \
  --build-property build.defines="-DDARKSEC_BOARD_TDONGLE" .
```

The GPS bridge cert is self-signed and device-local. Regenerate per build:

```sh
./gen_gps_cert.sh
```
