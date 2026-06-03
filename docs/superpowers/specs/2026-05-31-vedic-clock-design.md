# Digital Vikramaditya Vedic Clock — Design Spec

**Date:** 2026-05-31
**Target hardware:** ESP32-WROOM-32 DevKitC (38-pin) + 2.4″ ST7789 SPI TFT (320×240, used landscape) combo module with EC11 rotary encoder + onboard K0 button (single 12-pin header; SPI labeled `scl`/`sda`, no MISO; firmware uses `setRotation(1)`)
**Default location:** Abbotsford, BC, Canada — 49.0504°N, 122.3045°W, TZ `America/Vancouver`

---

## 1. Goal

A self-contained desk clock that shows, for the user's location, both **standard local time** and **Vedic time** (day measured sunrise→sunrise, divided into ghati/pala and 30 muhurtas), alongside a live **Panchang** and a **Muhurta & Tithi guide** with on-screen do/don't guidance. Inspired by the Ujjain Vikramaditya Vedic Clock, localized to Abbotsford and configurable via an on-device menu (encoder + K0 button) and a WiFi captive portal.

### Locked decisions
- **Panchang computation:** fully **on-device / offline** (astronomical formulas). WiFi used only to sync the clock.
- **Time source:** **NTP over WiFi**; ESP32 internal timekeeping between syncs (no RTC module).
- **Data scope:** **full** panchang set.
- **Main face:** **Vedic + standard time together.**

---

## 2. Vedic-time & Panchang domain model (the content the device shows)

### 2.1 Vedic time units
- Day = **sunrise → next sunrise**, localized to the configured location.
- 1 day = **60 ghati**; 1 ghati = 24 min = **60 pala**; 1 pala = **60 vipala** (≈0.4 s).
- 1 day = **30 muhurtas** (1 muhurta = 2 ghati = **48 min**), each named, with deity and auspicious/neutral/inauspicious rating.
- Display elapsed time since sunrise as **ghati–pala–vipala** plus the **current muhurta** name + rating.

### 2.2 Panchang — five limbs (all computed)
- **Tithi:** `floor(((moonLon − sunLon) mod 360) / 12)` → 1..30. 1–15 = Shukla, 16–30 = Krishna. Names: Pratipada, Dwitiya, Tritiya, Chaturthi, Panchami, Shashthi, Saptami, Ashtami, Navami, Dashami, Ekadashi, Dwadashi, Trayodashi, Chaturdashi, Purnima (Shukla 15) / Amavasya (Krishna 15).
- **Vara (weekday):** taken at sunrise (Hindu day boundary).
- **Nakshatra:** `floor(moonLon / (360/27))` → 27 mansions (13°20′ each), names Ashwini … Revati.
- **Yoga:** `floor(((sunLon + moonLon) mod 360) / (360/27))` → 27 yogas.
- **Karana:** half-tithi; 11 karanas in rotation.

### 2.3 Paksha
- **Shukla Paksha** — waxing (Amavasya→Purnima). **Krishna Paksha** — waning (Purnima→Amavasya).

### 2.4 Calendar
- **Vikram Samvat year** (≈ Gregorian + 57, adjusted at Chaitra new year). North-Indian **Purnimanta** month convention.
- **Masa** (lunar month: Chaitra … Phalguna). **Ritu** (6 seasons: Vasanta, Grishma, Varsha, Sharad, Hemanta, Shishira). **Ayana** (Uttarayana / Dakshinayana).
- **Sankalpa string:** full traditional date line — `Samvat · Ayana · Ritu · Masa · Paksha · Tithi · Vara · Nakshatra`.

### 2.5 Special muhurtas / day windows (computed for today @ location)
Each is a selectable guide entry with timing + do/don't + precaution:

| Window | Nature | Brief guidance |
|---|---|---|
| Brahma Muhurta | Auspicious | ~96 min before sunrise; meditation, yoga, study. |
| Abhijit Muhurta | Auspicious | ~48 min around solar noon; good for new work (avoid southward travel; some avoid Wed). |
| Rahu Kaal | Inauspicious | 1/8 of daytime, by weekday; avoid new ventures/travel/big transactions. Routine work fine. |
| Yamaganda | Inauspicious | Avoid auspicious beginnings. |
| Gulika Kaal | Inauspicious | Effects recur; avoid important starts. |
| Durmuhurtam | Inauspicious | Avoid important/auspicious work. |
| Pradosh Kaal | Devotional | Twilight after sunset; Shiva worship (esp. Trayodashi). |
| Choghadiya | Mixed | Day/night segments: Amrit/Shubh/Labh/Char (good) vs Rog/Kaal/Udveg (avoid). |

### 2.6 Tithi observances (guide entries)
- **Ekadashi (11):** Vishnu fast — *do* fast (no grains/rice/beans), japa, charity; *don't* eat grains, oversleep, quarrel.
- **Dwadashi (12):** break fast (*paran*) in correct window; charity.
- **Trayodashi (13):** Pradosh Vrat (Shiva), twilight worship.
- **Chaturdashi (14):** Masik Shivratri (Krishna); rikta tithi — avoid new ventures.
- **Purnima:** Satyanarayan puja, charity. **Amavasya:** ancestor rites (tarpan), avoid new beginnings.

### 2.7 Festival / vrat auto-flags
Auto-highlight when today is: any Ekadashi, Pradosh (Trayodashi), Purnima, Amavasya, Sankranti (solar month change), Maha Shivratri (Phalguna Krishna Chaturdashi). Shown as a badge on the home face.

### 2.8 Accuracy & precaution
Low-precision solar/lunar formulas → tithi/nakshatra/sunrise accurate to **≈ ±1–2 min**. On-screen note: computed panchang is *guidance*; confirm important ritual muhurtas with a qualified almanac/astrologer. Times localized to the configured location, so they differ from Indian almanac times.

---

## 3. Hardware & wiring

- **MCU:** ESP32-WROOM-32 DevKitC (38-pin).
- **Display:** ST7789 320×240 SPI combo module (landscape, `setRotation(1)`); driven by **TFT_eSPI**.
- **Inputs:** the module's EC11 encoder (rotate + push) + its single onboard button **K0**.
- **Backlight** on a PWM pin for software brightness + auto day/night dimming.

### Module header & pin map (match to module **labels**, not header order)
The combo module exposes one 12-pin header. Note the I²C-style SPI labels: **`scl` is the SPI clock
(SCK)** and **`sda` is the SPI data (MOSI)**. There is **no MISO/SDO** pin (write-only display).
```
Module pin   Meaning                 ESP32
scl          SPI clock (SCK)         GPIO18
sda          SPI data (MOSI)         GPIO23
res          reset                   GPIO4
dc           data/command            GPIO2
cs           chip select             GPIO5
blk          backlight (PWM)         GPIO15
a            encoder A               GPIO25
b            encoder B               GPIO26
push         encoder switch (Enter)  GPIO27
K0           button                  GPIO33
vcc / gnd    power / ground          3V3 / GND
```
Notes: `TFT_MISO = -1` (no SDO pin). GPIO2/15 are strapping pins (fine for DC/backlight after boot).
Encoder and K0 use internal pull-ups (active-low).

### Input mapping
- **Rotate** → move selection / change value / scroll.
- **Encoder push (`push`)** → Enter / confirm.
- **K0 short press** → Back (up one level / cancel).
- **K0 long press** → Home (jump to face). The Menu is opened with **Enter on the Home face**.

---

## 4. Firmware architecture

Layered, with a hardware-independent core that is unit-tested on the host (PC).

```
src/
  astro/        pure C++ (no Arduino deps) — host-testable
    julian.*        date <-> Julian Day
    sun.*           solar ecliptic longitude (Meeus low-precision), equation of time
    moon.*          lunar ecliptic longitude (Meeus truncated)
    sunrise.*       NOAA sunrise/sunset/solar-noon for lat/long/date
    panchang.*      tithi, paksha, nakshatra, yoga, karana, vara
    muhurta.*       30 muhurtas, ghati/pala/vipala, Abhijit/Brahma/Rahu/Yamaganda/
                    Gulika/Durmuhurtam/Choghadiya
    calendar.*      Vikram Samvat, masa, ritu, ayana, sankalpa string
    festivals.*     vrat/festival flags from tithi+masa+vara
  time/         NTP sync + POSIX TZ/DST, last-good-time holding
  store/        NVS settings (locations[], active loc, 12/24h, brightness,
                face id, auto-dim, wifi)
  net/          WiFiManager captive portal (incl. lat/long fields), OTA update
  ui/           screen state machine, input handling, list/scroll widgets
  faces/        FaceTemplate interface + "Mandala" default face
  content/      muhurta/tithi guide text (condensed §2.5–2.6)
  app/          wiring of modules, main loop
test/           host unit tests for astro/ vs reference almanac dates
```

### Time / DST
`configTime()` + POSIX TZ `PST8PDT,M3.2.0,M11.1.0` → automatic PST/PDT. Periodic resync; manual resync in menu; holds last-good time if WiFi drops.

### Data flow
NTP/RTC → UTC epoch → local civil time (TZ) → Julian Day → astro core → Panchang/Vedic snapshot struct → active FaceTemplate renders → TFT. Snapshot recomputed each minute (sub-second clock interpolated for the seconds display).

---

## 5. Screens / UX

- **Boot:** splash → WiFi connect (captive portal `VedicClock-setup` if no creds) → NTP sync → Home.
- **Home face ("Mandala", default):** big standard time; ghati–pala; **current muhurta** (color = auspicious/neutral/inauspicious) + countdown to next key window; Gregorian + Vikram Samvat date; tithi + paksha; nakshatra; sunrise/sunset arc; moon-phase glyph; festival badge. Rotate cycles compact info cards.
- **Menu** (encoder push / Home long-press):
  - **Panchang Details** — tithi, paksha, nakshatra, yoga, karana, masa, ritu, ayana, samvat, full Sankalpa string; each selectable → brief meaning.
  - **Muhurta & Tithi Guide** — list of §2.5 windows + current tithi observance; select → scrollable brief (today's timing + do/don't + precaution).
  - **Settings** — Locations (add/select/edit lat·long·TZ via digit-spin), Time format 12/24h, Brightness, Auto day/night dim on/off, WiFi (status / re-run portal), Face template (select), OTA update (check/apply), About.
- **Navigation:** rotate=move, push=enter, Back=up, Home=face.

---

## 6. Error handling

- WiFi/NTP fail → keep showing clock with **"time not synced"** flag; retry with backoff.
- Invalid lat/long/TZ → range-validated, rejected with message.
- Polar no-sunrise edge case → guarded (not an issue at 49°N).
- NVS read fail / first boot → safe defaults (Abbotsford, 24h, mid brightness).
- OTA failure → rollback to running image (ESP32 dual-partition).

---

## 7. Testing strategy

- **astro/** is pure C++ → host unit tests (built test-first) comparing **tithi, paksha, nakshatra, yoga, karana, sunrise/sunset, Vikram Samvat** against known almanac reference dates (incl. an Abbotsford date and an Ujjain date for cross-check).
- **Time/DST:** unit tests across a PST↔PDT transition.
- **UI/menu/faces:** verified on-device (manual), plus state-machine transition tests where feasible.

---

## 8. Deliverables

1. Complete PlatformIO/Arduino firmware (modules above).
2. `TFT_eSPI` User_Setup for this pin map.
3. Host test suite for `astro/`.
4. **Wiring diagram** as a standalone HTML/SVG file (double-click to open).
5. Build/flash instructions (libraries, board settings, partition scheme for OTA).

---

## 9. Out of scope (later phases)

- Additional face templates beyond "Mandala" (architecture supports them; added after the clock is working).
- Devanagari script rendering (transliteration used now; toggle later).
- Touchscreen (input is encoder + buttons).
- RTC module (NTP-only by decision).
