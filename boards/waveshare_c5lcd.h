#pragma once
#include <Arduino_GFX_Library.h>
#include <SPI.h>

// ---- Waveshare ESP32-C5-LCD-1.47 ----
// ST7789 172x320 + SD share one SPI bus; WS2812 RGB LED.
#define LCD_SCLK   7
#define LCD_MOSI   6
#define SD_MISO    5
#define LCD_CS     23
#define LCD_DC     24
#define LCD_RST    26
#define LCD_BL     10
#define LCD_BL_INVERT 0
#define SD_CS_PIN  4
#define RGB_PIN    8

#define DISP_ROT   3
#define DISP_W     320
#define DISP_H     172
#define DISP_SPEED 40000000UL
#define HAS_BANNER 1

#define WIGLE_DISPLAY "1.47"
#define WIGLE_BOARD   "WaveshareC5"

static SPIClass sharedSPI(FSPI);
static Arduino_DataBus *bus = new Arduino_HWSPI(LCD_DC, LCD_CS, LCD_SCLK, LCD_MOSI, SD_MISO, &sharedSPI, true);
static Arduino_GFX *gfx = new Arduino_ST7789(bus, LCD_RST, DISP_ROT, true, 172, 320, 34, 0);

static void board_setLed(uint8_t r, uint8_t g, uint8_t b) {
  rgbLedWriteOrdered(RGB_PIN, LED_COLOR_ORDER_RGB, r, g, b);
}
