/*
 * Vikramaditya Vedic Clock
 * ESP32 + 2.4" ST7789 TFT + EC11 rotary encoder + K0 button.
 *
 * Open this folder in the Arduino IDE (the folder name and this .ino must match).
 * All implementation lives under src/ and is compiled automatically.
 *
 * Before compiling, see README.md:
 *   - Board: "ESP32 Dev Module"
 *   - Partition Scheme: "Minimal SPIFFS (1.9MB APP with OTA)"
 *   - Install libraries: TFT_eSPI, AiEsp32RotaryEncoder, WiFiManager
 *   - Configure TFT_eSPI for ST7789 + this pin map (see README / TFT_eSPI_Setup.h)
 */
#include "src/app/app.h"

static App app;

void setup() { app.setup(); }
void loop()  { app.loop(); }
