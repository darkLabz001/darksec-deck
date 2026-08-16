#pragma once
#include <Arduino_GFX_Library.h>
#include <SPI.h>

// ---- LilyGo T-Dongle C5 (K193-A with screen) ----
// ST7735S 80x160 + TF card share SPI2; APA102 RGB LED (data=5, clock=4).
#define LCD_SCLK   6
#define LCD_MOSI   2
#define SD_MISO    7
#define LCD_CS     10
#define LCD_DC     3
#define LCD_RST    1
#define LCD_BL     0
#define LCD_BL_INVERT 1
#define SD_CS_PIN  23
#define RGB_PIN    5
#define RGB_CLK    4

#define DISP_ROT   1
#define DISP_W     160
#define DISP_H     80
#define DISP_SPEED GFX_NOT_DEFINED   // ST7735 caps at 27MHz

#define WIGLE_DISPLAY "0.96"
#define WIGLE_BOARD   "T-DongleC5"

static SPIClass sharedSPI(FSPI);
static Arduino_DataBus *bus = new Arduino_HWSPI(LCD_DC, LCD_CS, LCD_SCLK, LCD_MOSI, SD_MISO, &sharedSPI, true);
static Arduino_GFX *gfx = new Arduino_ST7735(bus, LCD_RST, DISP_ROT, true, 80, 160, 26, 1);

// APA102 single LED: data (DI) + clock (CI). No external library needed.
static void board_setLed(uint8_t r, uint8_t g, uint8_t b) {
  static bool inited = false;
  if (!inited) { pinMode(RGB_PIN, OUTPUT); pinMode(RGB_CLK, OUTPUT); inited = true; }
  for (int i = 0; i < 4; i++) shiftOut(RGB_PIN, RGB_CLK, MSBFIRST, 0x00);  // start frame
  shiftOut(RGB_PIN, RGB_CLK, MSBFIRST, 0xFF);                              // 111 + brightness 31
  shiftOut(RGB_PIN, RGB_CLK, MSBFIRST, b);
  shiftOut(RGB_PIN, RGB_CLK, MSBFIRST, g);
  shiftOut(RGB_PIN, RGB_CLK, MSBFIRST, r);
  for (int i = 0; i < 4; i++) shiftOut(RGB_PIN, RGB_CLK, MSBFIRST, 0xFF);  // end frame
}
