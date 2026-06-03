# 🕉️ Vikramaditya Vedic Clock (ESP32)

A self-contained desk clock inspired by the **Ujjain Vikramaditya Vedic Clock**, localized to your
own geographic location (default **Abbotsford, BC, Canada**). It shows standard local time **and**
traditional **Vedic time**, with a complete **Panchang** computed entirely **offline** on the ESP32,
plus an on-screen **Muhurta & Tithi guide** explaining what to do and avoid during each period.

> **Disclaimer:** All computed values are for information and guidance. For ritual decisions and
> important muhurtas, please confirm with a qualified Panchang/almanac or astrologer. Accuracy is
> ~1–2 minutes; some values (karana, lunar-month naming) are approximations.

**Open source (MIT).** Hardware variants: this README covers the **ESP32-WROOM** build; for the
**ESP32-C3 Super Mini** build see [`esp32-c3/`](esp32-c3/README.md). Support: ☕
[Buy me a coffee](https://www.paypal.me/AbhishekChopra763).

---

## ✨ Features

- **Standard + Vedic time together** — local 12/24h clock plus *ghati–pala–vipala* elapsed since
  sunrise and the current named **muhurta** (colored by auspicious / neutral / inauspicious).
- **Full offline Panchang** — Tithi, Paksha, Nakshatra, Yoga, Karana, Vara, plus Vikram Samvat year,
  Masa (month), Ritu (season) and Ayana. No internet needed after the first time sync.
- **Muhurta & Tithi guide** — selectable entries (Brahma Muhurta, Abhijit, Rahu Kaal, Yamaganda,
  Gulika, Durmuhurtam, Pradosh, Choghadiya, + today's tithi) each opening a **detail screen** with
  *timing / do / don't / precaution*.
- **Festival auto-flags** — Ekadashi, Purnima, Amavasya, Pradosh, Maha Shivratri, Sankranti.
- **Visuals** — sunrise→sunset sun arc, moon-phase glyph, festival badge, full *Sankalpa* date line.
- **Easy setup** — WiFi captive portal (also sets latitude/longitude/timezone), no keyboard required.
- **Auto day/night dimming**, **multiple saved locations**, **OTA firmware updates**, and a
  **pluggable face-template** system for adding new clock faces later.

---

## 🧰 Hardware / Bill of Materials

| Part | Notes |
|---|---|
| ESP32-WROOM-32 DevKitC (38-pin) | TYPE-C/Micro-USB, CP2102 |
| 2.4″ ST7789 SPI TFT (320×240, landscape) | the combo module with the EC11 encoder |
| EC11 rotary encoder | rotate + push |
| 2 × momentary push buttons | Back & Home |
| Jumper wires, USB cable | |

---

## 🔌 Wiring

Open **[`docs/wiring/vedic-clock-wiring.html`](docs/wiring/vedic-clock-wiring.html)** in a browser
for a labeled diagram. This combo module has a **single 12-pin header**:

| Module pin | Meaning | → ESP32 |
|---|---|---|
| `scl` | **SPI clock** (this *is* the SCK — there's no separate "SCK" pin) | GPIO18 |
| `sda` | **SPI data** (MOSI) | GPIO23 |
| `res` | reset | GPIO4 |
| `dc` | data / command | GPIO2 |
| `cs` | chip select | GPIO5 |
| `blk` | backlight (PWM) | GPIO15 |
| `a` | encoder A | GPIO25 |
| `b` | encoder B | GPIO26 |
| `push` | encoder switch → **Enter** | GPIO27 |
| `K0` | button → **Back** (short) / **Home** (long) | GPIO33 |
| `vcc` | power | 3V3 |
| `gnd` | ground | GND |

> **About the labels:** this module names the SPI bus the I²C way — `scl` is the SPI **clock** and
> `sda` is the SPI **data** (MOSI). There is **no MISO/SDO** pin (write-only display), which is fine
> (`TFT_MISO = -1`). The board has the encoder plus **one** button (`K0`); `K0` uses the ESP32's
> internal pull-up (active-low). **Match wires by label, not header position.**

---

## 🖥️ Build with the Arduino IDE (recommended)

### 1. Install ESP32 board support
- **File → Preferences → Additional Boards Manager URLs**, add:
  `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
- **Tools → Board → Boards Manager** → install **“esp32 by Espressif Systems”**.

### 2. Install libraries
**Tools → Manage Libraries**, install:
- **TFT_eSPI** (Bodmer)
- **AiEsp32RotaryEncoder** (Igor Antolic)
- **WiFiManager** (tzapu)

### 3. Configure TFT_eSPI for this display
TFT_eSPI must be told it's an ST7789 on the pins above. Open
`Documents/Arduino/libraries/TFT_eSPI/User_Setup.h` and set the driver + pins to match
**[`VedicClock/TFT_eSPI_Setup.h`](VedicClock/TFT_eSPI_Setup.h)** (that file lists exactly what to set,
and an alternative method using `User_Setup_Select.h`).

### 4. Open and configure the sketch
- Open **`VedicClock/VedicClock.ino`** (keep the folder + sketch name identical).
- **Tools → Board** → *ESP32 Dev Module*
- **Tools → Partition Scheme** → *Minimal SPIFFS (1.9MB APP with OTA)* — required for OTA updates
- **Tools → Port** → your ESP32's COM port

### 5. Upload
Click **Upload**. Open **Serial Monitor** at **115200** baud to watch boot logs.

---

## 📶 First boot — WiFi & location

On first boot the clock raises a WiFi access point **`VedicClock-setup`**:
1. On a phone/laptop, join the `VedicClock-setup` network.
2. A captive portal opens — choose your WiFi and enter the password.
3. Optionally set your **latitude / longitude / POSIX timezone** on the same page.
4. Save. The clock connects, syncs time via NTP, and starts.

To change WiFi or location later: **Menu → Settings → WiFi Setup** (re-opens the portal) or
**Settings → Location**.

---

## 🎛️ Controls

| Action | Result |
|---|---|
| **Rotate encoder** | move selection / change value / scroll |
| **Press encoder** (`push`) | Enter / confirm |
| **K0 — short press** | Back (up one level / cancel) |
| **K0 — long press** | jump to the clock face (Home) |
| **Press encoder on Home** | open the Menu |

### Menu map
- **Panchang Details** — Vara, Paksha, Tithi, Nakshatra, Yoga, Karana, Masa, Ritu, Ayana, Vikram
  Samvat, Sun & Moon longitudes.
- **Muhurta & Tithi Guide** — list of windows + today's tithi; each opens a *do / don't / precaution* screen.
- **Settings** — Time 12/24h · Brightness · Auto day-night dim · Location (select / edit / WiFi) ·
  Face template (Mandala / Ujjain / **Auto**) · **Cosmic BG** (Off / Splash / Faces / Both) ·
  **Language** (English / Hindi) · OTA info · About · **Factory Reset**.

### Factory reset (start fresh)
**Settings → Factory Reset** (confirm with the encoder) erases **all settings *and* WiFi
credentials** and reboots into first-run state — the `VedicClock-setup` portal reappears, exactly
like a newly flashed board. The web UI has the same action under **Danger zone**.

### Cosmic background
A procedural **starfield** background (no image needed). Set where it appears via
**Settings → Cosmic BG** or the web UI: **Off**, **Splash** (intro screens only — default),
**Faces** (behind the live clock/dial), or **Both**.

> **Note:** this update adds a setting field, so on first boot your on-device settings reset to
> defaults once (brightness/face/location/cosmic). WiFi credentials are unaffected. Re-enter via the
> menu or web UI.

### Display orientation
This is a native **240×320 ST7789** (2.4″) run **landscape**. Two settings must agree:
1. In the TFT_eSPI library's `User_Setup.h` keep the **native** dims:
   **`#define TFT_WIDTH 240`** and **`#define TFT_HEIGHT 320`** (do *not* swap them — the controller
   only has 240 columns, so a swap leaves an 80 px dead strip on the right in rotation 0/2).
2. The firmware uses **`setRotation(1)`** to put the 320-pixel axis horizontal (full-width landscape).
   If the image is **upside-down**, change it to `setRotation(3)` in `src/app/app.cpp`.

Quick check: temporarily add `tft.fillScreen(TFT_RED);` right after `tft.init()` — the **whole**
panel should turn red with no dark strip. (Colors look like a negative → remove
`#define TFT_INVERSION_ON`; red/blue swapped → add `#define TFT_RGB_ORDER TFT_BGR`.)

### Boot splash (locked / attribution — do not remove)
On power-up the clock shows **"APRT Chopras present"**, then a title screen
(**"Vikramaditya Vedic Clock"** with a sacred emblem / your Ganesha image), then the main face.

> ⚠️ **The boot splash is an intentional, non-configurable attribution** and has **no setting to
> disable it by design**. Per the project's [LICENSE](LICENSE) attribution terms, please keep the
> splash intact and unchanged in any redistribution or derivative work. (You *may* still add your own
> Ganesha image to the title screen — see below.)

### Clock faces
Two faces are built in; switch with **Settings → Face** (or the web UI's *Face id*):
- **Mandala** (id 0) — vertical layout: big standard time, ghati–pala–vipala, muhurta, panchang lines,
  moon glyph and a daylight bar.
- **Ujjain** (id 1) — circular dial inspired by the Ujjain Vikramaditya clock (full element guide +
  diagram: [`docs/ujjain-face.md`](docs/ujjain-face.md)): Sun-rashi at top,
  Moon nakshatra + phase and **tithi** in the centre, running **muhurta** name, big
  **Muhurta : Kala : Kashta** Vedic time (the 30:30:30 split of the day used at Ujjain), Moon-rashi
  and Karana on the sides, **Masa / Paksha / Tithi** and **Vikram Samvat** below, and standard
  time / date / weekday / location in the corners.
- **Auto** (id 2) — automatically alternates between Mandala and Ujjain every **~3.5 minutes**.

### Language (English / Hindi)
**Settings → Language** (or the web UI) switches Panchang names between **English/transliteration**
(default) and **Hindi (Devanagari)** — tithi, paksha, nakshatra, vara, masa, ritu, rashi.

> ⚠️ **Hindi needs a Devanagari font.** TFT_eSPI's built-in fonts contain no Devanagari glyphs, so
> with the stock setup Hindi text shows as blank/boxes. To use Hindi you must add a Devanagari
> **smooth font (VLW)** to TFT_eSPI and draw with it; even then, the renderer places glyphs
> left-to-right without full conjunct/matra shaping, so complex words are approximate. **English is
> the default and recommended** until a Devanagari font is added. (Yoga, Karana and Muhurta names stay
> transliterated in both languages.)

> **Devanagari note:** the display library (TFT_eSPI) cannot shape Devanagari (joined matras /
> ligatures), so on-screen text is **transliterated Latin** (Simha, Jyeshtha, Ashtami, Girisha,
> Muhurt·Kala·Kashta…). True Devanagari would require pre-rendered word bitmaps — a possible future
> add-on.

### Adding the Ganesha image to the splash
The splash draws a generated emblem unless you provide an image:
1. Take a square Ganesha image, resize to ~**160×160** (must fit the 320×240 screen).
2. Convert to a 16-bit **RGB565** C array — e.g. [image2cpp](https://javl.github.io/image2cpp/)
   with *code output format = Arduino, draw mode = Horizontal, 16-bit (RGB565)*, or the
   `rgb565` converter bundled with TFT_eSPI.
3. Save it as `VedicClock/src/assets/ganesha.h` with this shape:
   ```cpp
   #pragma once
   #define GANESHA_W 160
   #define GANESHA_H 160
   const uint16_t ganesha[] PROGMEM = { /* ...pixel data... */ };
   ```
4. Re-upload. The splash detects the file automatically and shows the image instead of the emblem.

---

## 🌐 Web interface (view & edit over WiFi)

Once the clock is on WiFi it runs a small web server showing **the same panchang as the screen**,
plus an editable **settings** form.

- Find the address: it's shown briefly at boot, on the device under **Menu → Settings → OTA Info**
  (“Network / OTA”), and in the Serial Monitor — e.g. `http://192.168.1.42`.
- The page (dark, auto-refreshing every 5 s) shows time, ghati, current muhurta, paksha/tithi,
  nakshatra, yoga, karana, masa/ritu, ayana, Vikram Samvat, sunrise/sunset, festival, and the full
  Sankalpa line.
- The **Settings** form edits active location, time format (12/24h), brightness, auto night-dim,
  cosmic background, face id, and the active location’s latitude / longitude / POSIX timezone —
  **Save** persists to flash and re-applies the timezone immediately.
- **Locations** card: lists your saved places (★ = active) and an **Add location** form
  (name / lat / lon / TZ) — up to 4. Adding one makes it active. Pick the active location from the
  Settings dropdown.
- Endpoints: `GET /` (page), `GET /api` (JSON), `POST /save` (settings), `POST /addloc` (add location).

## 🔁 OTA (wireless) updates

After it's on WiFi (hostname `vedicclock`), upload without a cable:
- **Arduino IDE:** the board appears under **Tools → Port → Network Ports** as `vedicclock`.
- **PlatformIO:** `pio run -e esp32dev -t upload --upload-port vedicclock.local`

---

## 🧪 Optional: PlatformIO + unit tests

The same sketch also builds under [PlatformIO](https://platformio.org), which can run the
host-side astronomy unit tests on your PC:

```bash
pio test -e native            # run astro core tests on your computer
pio run  -e esp32dev          # build firmware
pio run  -e esp32dev -t upload
```

---

# 📖 Understanding the Vedic Clock

Ujjain (Avantika) has been the **prime meridian of Hindu astronomy** — the *Greenwich of Jyotisha* —
for roughly two millennia. The Vikramaditya Vedic Clock revived the traditional way of telling time,
where the **day runs from sunrise to the next sunrise** and is measured in Vedic units, shown
alongside the live Panchang. This clock reproduces that idea for **your** location.

## ⏳ Vedic time units

| Unit | Equals | Notes |
|---|---|---|
| **1 day** | sunrise → next sunrise | the fundamental cycle |
| **Ghati (ghatika)** | 24 minutes | 60 ghati = 1 day |
| **Pala** | 24 seconds | 60 pala = 1 ghati |
| **Vipala** | 0.4 seconds | 60 vipala = 1 pala |
| **Muhurta** | 48 minutes | 2 ghati; **30 muhurtas = 1 day** |

The home screen shows the time elapsed since local sunrise as **Ghati : Pala : Vipala**, and the name
of the **current muhurta** colored by its quality.

## 🌓 Panchang — the five limbs

“Panchang” means *five limbs* (`pancha` = five, `anga` = limb). Together they define the quality of a
moment:

| Limb | Meaning | How it's derived |
|---|---|---|
| **Tithi** | Lunar day | time for the Moon to gain 12° on the Sun → 30 per lunar month |
| **Vara** | Weekday | taken at sunrise (the Hindu day boundary) |
| **Nakshatra** | Lunar mansion | which of 27 segments (13°20′ each) the Moon occupies |
| **Yoga** | Sun+Moon combination | (Sun° + Moon°) split into 27 yogas |
| **Karana** | Half-tithi | 11 karanas in rotation; two per tithi |

## 🌗 Paksha — the two fortnights

A lunar month has two **pakshas** (halves):

- **Shukla Paksha (शुक्ल पक्ष)** — the **bright / waxing** half, from new moon (Amavasya) growing to
  full moon (Purnima). Traditionally favorable for **new beginnings, growth-oriented and auspicious
  activities** (marriage, housewarming, starting ventures).
- **Krishna Paksha (कृष्ण पक्ष)** — the **dark / waning** half, from full moon decreasing back to new
  moon. Better suited to **completion, reduction, introspection and ancestral rites**; many avoid
  starting major new ventures, especially near Amavasya.

The clock shows the current paksha next to the tithi (e.g. *“Shukla Tritiya”*).

## 📅 Tithis — the 30 lunar days

Each paksha has 15 tithis. The 1st–14th share names across both pakshas; the 15th differs
(**Purnima** in Shukla, **Amavasya** in Krishna):

| # | Tithi | Common significance |
|---|---|---|
| 1 | **Pratipada** | Beginnings; first day of a paksha |
| 2 | **Dwitiya** | Generally favorable |
| 3 | **Tritiya** | Auspicious (e.g. Akshaya Tritiya) |
| 4 | **Chaturthi** | Ganesha; a *rikta* (avoid new ventures) |
| 5 | **Panchami** | Auspicious; Naga Panchami, etc. |
| 6 | **Shashthi** | Kartikeya/Skanda |
| 7 | **Saptami** | Surya (Sun) |
| 8 | **Ashtami** | Durga; Krishna Janmashtami (K) |
| 9 | **Navami** | A *rikta* tithi; Rama Navami (S) |
| 10 | **Dashami** | Generally favorable; Vijayadashami |
| 11 | **Ekadashi** | **Fasting day for Vishnu** (see below) |
| 12 | **Dwadashi** | Breaking the Ekadashi fast (*paran*) |
| 13 | **Trayodashi** | **Pradosh Vrat** for Shiva |
| 14 | **Chaturdashi** | Shiva; a *rikta* tithi; Maha Shivratri (Phalguna K) |
| 15 | **Purnima / Amavasya** | Full moon / new moon |

**Rikta tithis** (Chaturthi-4, Navami-9, Chaturdashi-14) are traditionally avoided for starting
auspicious new work.

### The tithis you asked about

- **Ekadashi (11th)** — sacred to **Lord Vishnu**, observed in *both* pakshas.
  - **Do:** fast (many keep *nirjala* or fruit/milk only), chant, read scripture, give charity, stay
    devotionally awake.
  - **Don't:** eat **grains, rice or beans**; avoid daytime sleep, anger and gossip.
- **Dwadashi (12th)** — break the Ekadashi fast (**paran**) within the prescribed morning window;
  offer food and charity. *Don't* delay paran past its end time.
- **Trayodashi (13th)** — **Pradosh Vrat**, sacred to **Lord Shiva**; worship at twilight
  (*pradosh kaal*), light a lamp.
- **Chaturdashi (14th)** — **Masik Shivratri** in Krishna paksha; **Maha Shivratri** falls on
  *Phalguna Krishna Chaturdashi*. As a rikta tithi, avoid launching new ventures.
- **Purnima (full moon)** — Satyanarayan puja, charity, fasting, many festivals (Guru Purnima, Holi,
  Sharad Purnima…). Emotions/energy run high.
- **Amavasya (new moon)** — ancestral rites (*tarpan / shraddha*), quiet reflection; avoid new
  auspicious beginnings.

## 🕰️ Muhurtas — auspicious & inauspicious periods

“Muhurta” has **two related meanings**, both shown by the clock:

1. **A unit of time** — 48 minutes. The day (sunrise→sunrise) is divided into **30 named muhurtas**,
   each with a presiding deity and a quality (auspicious / neutral / inauspicious). The home screen
   shows the *running* muhurta.
2. **Electional timing** — choosing an auspicious moment for an activity. The clock computes the key
   windows below **for today, at your location** (so they differ from Indian almanac times).

### Auspicious windows

| Window | When | Good for | Notes / precautions |
|---|---|---|---|
| **Brahma Muhurta** | ~96 min before sunrise | meditation, pranayama, yoga, study | The most sattvic time; don't sleep through it. |
| **Abhijit Muhurta** | ~48 min around solar noon | almost any new/important work; signing, buying, travel | Avoid travel toward the **south**; some skip it on **Wednesday**. |
| **Pradosh Kaal** | ~twilight straddling sunset | Shiva worship, lighting a lamp | Especially powerful on **Trayodashi**. |

### Inauspicious windows (avoid starting important things)

| Window | What it is | Avoid | OK to do |
|---|---|---|---|
| **Rahu Kaal** | a 1/8 slice of daytime, by weekday | new ventures, travel, marriage talk, big transactions, signing | routine work, prayer/chanting |
| **Yamaganda** | a daytime eighth ruled by Yama | auspicious beginnings, journeys | ordinary daily tasks |
| **Gulika Kaal** | a daytime eighth (son of Saturn) | important starts — results are said to **recur** | routine/maintenance |
| **Durmuhurtam** | short inauspicious muhurta(s) of the day | important/auspicious work & decisions | neutral activity |

### Choghadiya

The day and night are each split into segments labeled **Amrit, Shubh, Labh, Char** (favorable —
good for travel and good work) and **Rog, Kaal, Udveg** (avoid for important starts). Widely used for
choosing travel timing.

### General precautions
- These are **guidance**, not absolutes; a qualified astrologer weighs the **whole chart**, not one
  window. When two indications conflict, the stronger (e.g. Abhijit can override minor blemishes) or
  expert judgment prevails.
- All times depend on your **exact location and sunrise**, which is why this clock asks for your
  latitude/longitude.

## 🗓️ Vikram Samvat, Masa, Ritu, Ayana

- **Vikram Samvat** — the calendar era of King Vikramaditya, ~**57 years ahead** of the Gregorian
  year (the New Year, *Chaitra Shukla Pratipada*, falls around March–April).
- **Masa** — the lunar month: *Chaitra, Vaishakha, Jyeshtha, Ashadha, Shravana, Bhadrapada, Ashwin,
  Kartik, Margashirsha, Pausha, Magha, Phalguna.*
- **Ritu** — the six seasons: *Vasanta* (spring), *Grishma* (summer), *Varsha* (monsoon), *Sharad*
  (autumn), *Hemanta* (pre-winter), *Shishira* (winter).
- **Ayana** — the Sun's half-year course: **Uttarayana** (northward) and **Dakshinayana** (southward).
- The **Sankalpa string** combines these into the full traditional date used in rituals.

---

## 🎯 Accuracy & caveats

- Sun (Meeus low-precision), Moon (truncated Meeus series), sunrise/sunset (NOAA). Panchang values are
  accurate to roughly **±1–2 minutes** — fine for a display clock.
- **Karana** and **lunar-month (masa) naming** use simplifications; treat them as indicative.
- Computed panchang is **guidance** — confirm important muhurtas with a qualified almanac/astrologer.

---

## 🗂️ Project structure

```
VedicClock/
  VedicClock.ino          Arduino entry point (setup/loop)
  TFT_eSPI_Setup.h        reference TFT_eSPI config for this display
  src/
    astro/    pure C++ astronomy core (also host-testable, no Arduino deps)
    time/     NTP + timezone/DST
    store/    NVS settings
    net/      WiFi captive portal + OTA
    ui/       input, widgets, menu state machine
    faces/    pluggable face templates (default: Mandala)
    content/  muhurta & tithi guide text
    app/      wiring + main loop
test/                     host unit tests (PlatformIO native)
docs/                     design spec, plan, wiring diagram, ujjain-face guide
platformio.ini            optional PlatformIO build/test config
esp32-c3/                 same project retargeted to the ESP32-C3 Super Mini
LICENSE                   MIT + attribution
```

## 🧩 Adding a new face template (later)

1. Subclass `Face` (see `VedicClock/src/faces/mandala_face.*`).
2. Call `ui.addFace(&yourFace);` in `VedicClock/src/app/app.cpp`.
3. Flash (USB or OTA), then pick it under **Settings → Face**.

## 📍 Changing the default location in code

Edit `settingsDefaults()` in `VedicClock/src/store/settings.cpp` (lat, lon, name, POSIX TZ). For
Vancouver/Abbotsford the TZ string is `PST8PDT,M3.2.0,M11.1.0` (handles daylight saving automatically).

---

## ☕ Support

If this project is useful to you, you can support its development:
**[☕ Buy me a coffee (PayPal)](https://www.paypal.me/AbhishekChopra763)** — thank you!

## 📜 License & credits

- Licensed under the **MIT License** — see [LICENSE](LICENSE).
- **Attribution:** the boot splash ("APRT Chopras present" + title) is a non-configurable attribution;
  please keep it intact in redistributions and derivative works.
- Astronomy adapted from Jean Meeus, *Astronomical Algorithms*, and the NOAA solar equations.
- Libraries: TFT_eSPI (Bodmer), AiEsp32RotaryEncoder (Igor Antolic), WiFiManager (tzapu).
- Inspired by the **Ujjain Vikramaditya Vedic Clock**.
- Author: **Abhishek Chopra (APRT Chopras)**.

*Provided as-is for educational and personal use. Verify all religious/astrological timings with a
qualified source.*
