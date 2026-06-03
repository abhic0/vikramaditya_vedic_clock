// ===========================================================================
//  TFT_eSPI configuration for the Vedic Clock — ESP32-C3 Super Mini (ST7789)
// ===========================================================================
//
//  ARDUINO IDE: TFT_eSPI reads its OWN User_Setup, not this file. Do ONE of:
//
//   (A) Easiest - edit the library's User_Setup.h directly:
//       Open  Documents/Arduino/libraries/TFT_eSPI/User_Setup.h
//       and set the driver + pins to match the values below.
//
//   (B) Cleaner - add a custom setup the library can select:
//       1. Copy this file into  .../libraries/TFT_eSPI/User_Setups/
//          renamed e.g. Setup_VedicClock.h
//       2. In  .../libraries/TFT_eSPI/User_Setup_Select.h  comment out the
//          default  #include <User_Setup.h>  line and add:
//             #include <User_Setups/Setup_VedicClock.h>
//
//  PLATFORMIO: ignore this file - the same values are set via build_flags in
//  platformio.ini, so no library edits are needed.
// ===========================================================================
#pragma once

#define ST7789_DRIVER          // this panel's controller (printed on the back)
#define TFT_WIDTH  240         // native 240x320 ST7789; landscape via setRotation(1)
#define TFT_HEIGHT 320

// Most SPI ST7789 modules need colour inversion ON. If the image appears but
// colours look like a photo negative, comment this line out (or vice-versa).
#define TFT_INVERSION_ON

// 'SCL' is the SPI clock, 'SDA' is the SPI data (MOSI). No MISO/SDO pin (-1).
// ESP32-C3 routes any GPIO through its matrix, so these are the Super Mini pins.
#define TFT_MISO -1     // module has no SDO pin
#define TFT_MOSI  6     // module 'sda'  -> C3 GPIO6
#define TFT_SCLK  4     // module 'scl'  -> C3 GPIO4
#define TFT_CS    7     // module 'cs'   -> C3 GPIO7
#define TFT_DC    5     // module 'dc'   -> C3 GPIO5
#define TFT_RST  10     // module 'res'  -> C3 GPIO10
// Backlight pin (module 'blk') is driven by the firmware via PWM on GPIO3,
// so it is intentionally NOT assigned to TFT_BL here.

#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
#define LOAD_FONT6
#define LOAD_FONT7
#define LOAD_FONT8
#define LOAD_GFXFF
#define SMOOTH_FONT

// C3 routes SPI through its GPIO matrix; 27 MHz is a safe default for jumper
// wiring (raise to 40000000 if your wiring is short/clean).
#define SPI_FREQUENCY        27000000
#define SPI_READ_FREQUENCY   20000000
