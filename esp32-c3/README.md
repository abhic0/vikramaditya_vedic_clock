# 🕉️ Vikramaditya Vedic Clock — ESP32-C3 Super Mini build

This is the **same firmware** as the main ESP32 project, retargeted to the tiny **ESP32-C3 Super Mini**.
All features are identical — two faces (Mandala + Ujjain dial), offline Panchang, Muhurta/Tithi guide,
WiFi captive-portal setup, web UI (view + edit + add locations), cosmic background, OTA, factory reset.
Only the **pin map, backlight pin, board, and serial (native USB)** differ.

> For the full feature list, controls, menu map, web UI, Panchang/Muhurta education, the Ujjain-face
> guide, and the factory-reset behaviour, see the **main project README** and `docs/` (one folder up).

## Hardware

| Part | Notes |
|---|---|
| **ESP32-C3 Super Mini** | RISC-V, WiFi+BLE, native USB-C |
| 2.4″ ST7789 **320×240** SPI TFT + EC11 encoder combo module | same panel as the ESP32 build |
| (encoder + K0 button are on the module) | |

## Wiring

Open **[`docs/wiring/vedic-clock-c3-wiring.html`](docs/wiring/vedic-clock-c3-wiring.html)**. Summary:

| Module pin | → ESP32-C3 |
|---|---|
| `scl` (SPI clock) | **GPIO4** |
| `sda` (SPI data / MOSI) | **GPIO6** |
| `cs` | **GPIO7** |
| `dc` | **GPIO5** |
| `res` | **GPIO10** |
| `blk` (backlight, PWM) | **GPIO3** |
| `a` (encoder) | **GPIO0** |
| `b` (encoder) | **GPIO1** |
| `push` (encoder switch → Enter) | **GPIO20** (RX pad) |
| `K0` (Back / long = Home) | **GPIO21** (TX pad) |
| `vcc` / `gnd` | **3V3** / **GND** |

Uses the 10 non-strapping GPIOs; the strapping pins (GPIO2/8/9) are left free. GPIO20/21 (UART pads)
are used for the buttons because logging goes over **native USB**, not UART. Power the TFT from **3V3**.

## Build — Arduino IDE

1. Install ESP32 board support (same Boards Manager URL as the main project) — needs **arduino-esp32
   core 3.x** for the C3.
2. Install libraries: **TFT_eSPI**, **AiEsp32RotaryEncoder**, **WiFiManager**.
3. Configure TFT_eSPI: in `…/libraries/TFT_eSPI/User_Setup.h` set the driver + **C3 pins** to match
   [`VedicClock/TFT_eSPI_Setup.h`](VedicClock/TFT_eSPI_Setup.h):
   ```
   #define ST7789_DRIVER
   #define TFT_WIDTH 240
   #define TFT_HEIGHT 320
   #define TFT_INVERSION_ON
   #define TFT_MISO -1
   #define TFT_MOSI 6
   #define TFT_SCLK 4
   #define TFT_CS   7
   #define TFT_DC   5
   #define TFT_RST 10
   #define SPI_FREQUENCY 27000000
   ```
   (plus the LOAD_FONT* / SMOOTH_FONT lines).
4. Open **`VedicClock/VedicClock.ino`**. Set:
   - **Board:** *ESP32C3 Dev Module*
   - **USB CDC On Boot:** **Enabled**  ← required for the Serial Monitor over USB-C
   - **Partition Scheme:** *Minimal SPIFFS (1.9MB APP with OTA)*
   - **Port:** the C3's USB-C COM port
5. **Upload.** First boot raises the `VedicClock-setup` WiFi portal (join it to set WiFi + location).

## Build — PlatformIO

```bash
pio run -e esp32c3 -t upload
pio device monitor -b 115200
```
`platformio.ini` already sets the board, native-USB CDC, partition, and the C3 TFT pins via build flags.

## Display orientation
Native **240×320 ST7789** run **landscape** via `setRotation(1)` (already set). Keep
`TFT_WIDTH 240 / TFT_HEIGHT 320`. If upside-down → `setRotation(3)`; image negative → remove
`TFT_INVERSION_ON`; red/blue swapped → add `#define TFT_RGB_ORDER TFT_BGR`.

## What's the same as the ESP32 build
Everything in `VedicClock/src/` (astro core, faces, UI, web UI, cosmic, factory reset, etc.) is
byte-for-byte the ESP32 version. Only `TFT_eSPI_Setup.h`, `src/ui/input.h` (pins), `src/app/app.cpp`
(backlight = GPIO3), and `platformio.ini` are C3-specific. Backlight PWM auto-selects the core-3.x
`ledcAttach` API.
