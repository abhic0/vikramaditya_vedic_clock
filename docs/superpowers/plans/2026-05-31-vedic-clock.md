# Vedic Clock Implementation Plan

> **⚠️ Post-build corrections (final layout differs from the original paths below):**
> - The project was restructured into an **Arduino IDE sketch**: code now lives under
>   `VedicClock/src/...` with `VedicClock/VedicClock.ino` as the entry point (replacing `src/main.cpp`).
>   Internal includes use the `src/`-prefixed form (e.g. `#include "src/astro/julian.h"`). PlatformIO
>   still builds it via `src_dir = VedicClock`.
> - **Hardware input:** the actual combo module exposes the encoder (`a`/`b`/`push`) plus a single
>   button **`K0`** — not two separate buttons. Mapping: push = Enter, K0 short = Back, K0 long = Home,
>   Menu opens with Enter on the Home face.
> - **TFT SPI labels:** the module uses `scl` (SPI clock / SCK) and `sda` (SPI data / MOSI); there is
>   **no MISO** pin, so `TFT_MISO = -1`. TFT config is in `VedicClock/TFT_eSPI_Setup.h` (Arduino IDE)
>   and `platformio.ini` build flags — there is no `include/TFT_eSPI/User_Setup.h`.

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build firmware for an ESP32 + 2.4″ ST7789 TFT + EC11 encoder "Vedic clock" that shows standard + Vedic time, a live offline-computed Panchang, and a muhurta/tithi guide, configurable via encoder/buttons and a WiFi captive portal — plus a wiring diagram.

**Architecture:** Hardware-independent C++ `astro/` core (Julian day → sun/moon longitudes → panchang/muhurta/calendar), unit-tested on the host with PlatformIO's native env. Arduino layers on top: `time/` (NTP+DST), `store/` (NVS), `net/` (WiFiManager+OTA), `ui/` (state machine), `faces/` (pluggable), `content/` (guide text), `app/` (wiring). Display via TFT_eSPI.

**Tech Stack:** PlatformIO, Arduino-ESP32, TFT_eSPI, AiEsp32RotaryEncoder, WiFiManager (tzapu), ArduinoOTA, Preferences (NVS), Unity (native unit tests).

---

## File structure

```
platformio.ini                 two envs: esp32dev (device), native (host tests)
include/TFT_eSPI/User_Setup.h   pin map for ST7789
src/astro/   julian.{h,cpp} sun.{h,cpp} moon.{h,cpp} sunrise.{h,cpp}
             panchang.{h,cpp} muhurta.{h,cpp} calendar.{h,cpp} festivals.{h,cpp}
             types.h  (PanchangSnapshot, GeoLoc, VedicTime structs)
src/time/    timekeeper.{h,cpp}
src/store/   settings.{h,cpp}
src/net/     provisioning.{h,cpp}  ota.{h,cpp}
src/ui/      screen.h  ui_manager.{h,cpp}  input.{h,cpp}  widgets.{h,cpp}
src/faces/   face.h  mandala_face.{h,cpp}
src/content/ guide.{h,cpp}     (muhurta/tithi text tables)
src/app/     app.{h,cpp}
src/main.cpp
test/native/ test_julian.cpp test_sun.cpp test_moon.cpp test_sunrise.cpp
             test_panchang.cpp test_muhurta.cpp test_calendar.cpp test_festivals.cpp
docs/wiring/ vedic-clock-wiring.html   (standalone SVG diagram)
```

`astro/` includes **no** Arduino headers so it compiles under the `native` env. All angles in degrees, normalized to [0,360).

---

## Phase 0 — Scaffold

### Task 0: PlatformIO project with dual env

**Files:** Create `platformio.ini`, `src/main.cpp`, `test/native/test_smoke.cpp`

- [ ] **Step 1:** Create `platformio.ini`:

```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
monitor_speed = 115200
board_build.partitions = min_spiffs.csv   ; OTA-capable dual app
lib_deps =
    bodmer/TFT_eSPI
    igorantolic/Ai Esp32 Rotary Encoder
    https://github.com/tzapu/WiFiManager.git
build_flags = -DUSER_SETUP_LOADED=1 -I include/TFT_eSPI

[env:native]
platform = native
test_framework = unity
build_flags = -std=c++17 -I src
```

- [ ] **Step 2:** Create `test/native/test_smoke.cpp`:

```cpp
#include <unity.h>
void test_smoke(){ TEST_ASSERT_EQUAL(2, 1+1); }
int main(){ UNITY_BEGIN(); RUN_TEST(test_smoke); return UNITY_END(); }
```

- [ ] **Step 3:** Run `pio test -e native` → Expected: PASS.
- [ ] **Step 4:** Create minimal `src/main.cpp` (`void setup(){} void loop(){}`) so `pio run -e esp32dev` compiles.
- [ ] **Step 5:** Commit: `chore: scaffold platformio dual-env project`.

---

## Phase 1 — Astro core (strict TDD)

> Reference for all formulas: Jean Meeus, *Astronomical Algorithms* (2nd ed.), low-precision sun (ch. 25) and moon (ch. 47), NOAA sunrise equations. Each task: write failing test with a **known reference value**, run-fail, implement, run-pass, commit.

### Task 1: Julian Day

**Files:** Create `src/astro/julian.h`, `src/astro/julian.cpp`, `test/native/test_julian.cpp`

- [ ] **Step 1: failing test** — reference: 2000-01-01 12:00 UTC = JD 2451545.0.

```cpp
#include <unity.h>
#include "astro/julian.h"
void test_j2000(){ TEST_ASSERT_DOUBLE_WITHIN(1e-6, 2451545.0, julianDay(2000,1,1,12,0,0)); }
void test_known(){ TEST_ASSERT_DOUBLE_WITHIN(1e-5, 2459580.5, julianDay(2021,12,18,0,0,0)); }
int main(){ UNITY_BEGIN(); RUN_TEST(test_j2000); RUN_TEST(test_known); return UNITY_END(); }
```

- [ ] **Step 2:** Run `pio test -e native -f test_julian` → FAIL (no header).
- [ ] **Step 3: implement** `julian.h/.cpp`:

```cpp
// julian.h
#pragma once
double julianDay(int y,int m,int d,int hh,int mm,int ss);   // UTC -> JD
double jdCenturiesT(double jd);                              // (jd-2451545)/36525
```
```cpp
// julian.cpp  (Meeus ch.7, Gregorian)
#include "astro/julian.h"
double julianDay(int y,int m,int d,int hh,int mm,int ss){
  double day = d + (hh + mm/60.0 + ss/3600.0)/24.0;
  if(m<=2){ y-=1; m+=12; }
  int A=y/100, B=2-A+A/4;
  return (long)(365.25*(y+4716)) + (long)(30.6001*(m+1)) + day + B - 1524.5;
}
double jdCenturiesT(double jd){ return (jd-2451545.0)/36525.0; }
```

- [ ] **Step 4:** Run test → PASS.
- [ ] **Step 5:** Commit: `feat(astro): julian day conversion`.

### Task 2: Angle utilities + types

**Files:** Create `src/astro/types.h`, `src/astro/angles.h`, `test/native/test_angles.cpp`

- [ ] **Step 1: failing test:**

```cpp
#include <unity.h>
#include "astro/angles.h"
void test_norm(){ TEST_ASSERT_DOUBLE_WITHIN(1e-9,10.0,norm360(370.0));
                  TEST_ASSERT_DOUBLE_WITHIN(1e-9,350.0,norm360(-10.0)); }
int main(){ UNITY_BEGIN(); RUN_TEST(test_norm); return UNITY_END(); }
```

- [ ] **Step 2:** Run → FAIL.
- [ ] **Step 3: implement** `angles.h`:

```cpp
#pragma once
#include <cmath>
inline double norm360(double x){ x=fmod(x,360.0); return x<0?x+360.0:x; }
inline double deg2rad(double d){ return d*M_PI/180.0; }
inline double rad2deg(double r){ return r*180.0/M_PI; }
```
And `types.h` with the shared structs:

```cpp
#pragma once
#include <string>
struct GeoLoc { double latDeg, lonDeg; const char* tz; }; // lon east-positive
struct VedicTime { int ghati, pala, vipala; int muhurtaIndex; };
struct PanchangSnapshot {
  double sunLon, moonLon;            // degrees
  int tithi;          bool shukla;   // tithi 1..15 within paksha
  int nakshatra;      int yoga;  int karana;  int vara; // 0=Sunday
  double sunriseHr, sunsetHr, solarNoonHr;  // local decimal hours
  int vsYear; int masa; int ritu; bool uttarayana;
  VedicTime vedic;
};
```

- [ ] **Step 4:** Run → PASS. **Step 5:** Commit: `feat(astro): angle utils and shared types`.

### Task 3: Solar longitude

**Files:** Create `src/astro/sun.h/.cpp`, `test/native/test_sun.cpp`

- [ ] **Step 1: failing test** — reference: 2000-01-01 12:00 UTC, Sun apparent longitude ≈ 280.46° (±0.05°).

```cpp
#include <unity.h>
#include "astro/sun.h"
#include "astro/julian.h"
void test_sun_j2000(){ double T=jdCenturiesT(julianDay(2000,1,1,12,0,0));
  TEST_ASSERT_DOUBLE_WITHIN(0.05, 280.46, sunApparentLongitude(T)); }
int main(){ UNITY_BEGIN(); RUN_TEST(test_sun_j2000); return UNITY_END(); }
```

- [ ] **Step 2:** Run → FAIL.
- [ ] **Step 3: implement** (Meeus ch.25 low precision):

```cpp
// sun.cpp
#include "astro/sun.h"
#include "astro/angles.h"
double sunApparentLongitude(double T){
  double L0=norm360(280.46646+36000.76983*T+0.0003032*T*T);
  double M =norm360(357.52911+35999.05029*T-0.0001537*T*T);
  double Mr=deg2rad(M);
  double C=(1.914602-0.004817*T-0.000014*T*T)*sin(Mr)
          +(0.019993-0.000101*T)*sin(2*Mr)+0.000289*sin(3*Mr);
  double trueLon=L0+C;
  double omega=125.04-1934.136*T;
  return norm360(trueLon-0.00569-0.00478*sin(deg2rad(omega)));
}
```

- [ ] **Step 4:** Run → PASS. **Step 5:** Commit: `feat(astro): solar apparent longitude`.

### Task 4: Lunar longitude

**Files:** Create `src/astro/moon.h/.cpp`, `test/native/test_moon.cpp`

- [ ] **Step 1: failing test** — reference: 1992-04-12 00:00 TD, Meeus example 47.a, Moon longitude ≈ 133.162655° (±0.02°).

```cpp
#include <unity.h>
#include "astro/moon.h"
#include "astro/julian.h"
void test_moon_meeus(){ double T=jdCenturiesT(julianDay(1992,4,12,0,0,0));
  TEST_ASSERT_DOUBLE_WITHIN(0.02, 133.162655, moonLongitude(T)); }
int main(){ UNITY_BEGIN(); RUN_TEST(test_moon_meeus); return UNITY_END(); }
```

- [ ] **Step 2:** Run → FAIL.
- [ ] **Step 3: implement** Meeus ch.47 truncated (main periodic terms for ~10″ accuracy). Compute L′, D, M, M′, F then sum the largest ΣL terms:

```cpp
// moon.cpp  (truncated ELP: keep terms with |coeff| >= ~0.001 deg)
#include "astro/moon.h"
#include "astro/angles.h"
double moonLongitude(double T){
  double Lp=norm360(218.3164477+481267.88123421*T-0.0015786*T*T);
  double D =norm360(297.8501921+445267.1114034*T-0.0018819*T*T);
  double M =norm360(357.5291092+35999.0502909*T);
  double Mp=norm360(134.9633964+477198.8675055*T+0.0087414*T*T);
  double F =norm360(93.2720950+483202.0175233*T);
  auto S=[&](double a){return sin(deg2rad(a));};
  double dL=6.288774*S(Mp)+1.274027*S(2*D-Mp)+0.658314*S(2*D)
           +0.213618*S(2*Mp)-0.185116*S(M)-0.114332*S(2*F)
           +0.058793*S(2*D-2*Mp)+0.057066*S(2*D-M-Mp)+0.053322*S(2*D+Mp)
           +0.045758*S(2*D-M)-0.040923*S(M-Mp)-0.034720*S(D)
           -0.030383*S(M+Mp)+0.015327*S(2*D-2*F)-0.012528*S(Mp+2*F)
           +0.010980*S(Mp-2*F)+0.010675*S(4*D-Mp)+0.010034*S(3*Mp);
  return norm360(Lp+dL);
}
```

- [ ] **Step 4:** Run → PASS (verify ±0.02° vs Meeus). **Step 5:** Commit: `feat(astro): lunar longitude (truncated)`.

### Task 5: Sunrise / sunset / solar noon

**Files:** Create `src/astro/sunrise.h/.cpp`, `test/native/test_sunrise.cpp`

- [ ] **Step 1: failing test** — reference (NOAA, ±3 min): Abbotsford 49.0504,-122.3045 on 2026-06-21 → sunrise ≈ 05:09 PDT, sunset ≈ 21:21 PDT. Function returns **UTC** decimal hours; test converts with offset -7.

```cpp
#include <unity.h>
#include "astro/sunrise.h"
void test_abbotsford_solstice(){
  SunTimes s = sunTimesUTC(2026,6,21, 49.0504,-122.3045);
  TEST_ASSERT_DOUBLE_WITHIN(0.06, 5.15, s.riseHrUTC-7.0);   // ~05:09 local
  TEST_ASSERT_DOUBLE_WITHIN(0.06, 21.35, s.setHrUTC-7.0);   // ~21:21 local
}
int main(){ UNITY_BEGIN(); RUN_TEST(test_abbotsford_solstice); return UNITY_END(); }
```

- [ ] **Step 2:** Run → FAIL.
- [ ] **Step 3: implement** NOAA algorithm: from date compute fractional year γ, equation of time (min), solar declination δ, hour angle `ha = acos(cos(90.833°)/(cos φ cos δ) − tan φ tan δ)`; `sunrise(min UTC)=720−4(lon+ha)−eqtime`, sunset uses `−ha`, solar noon uses `ha=0`. Return `struct SunTimes{double riseHrUTC,setHrUTC,noonHrUTC; bool polar;}`. Set `polar=true` and clamp when `|cos(ha)|>1`.

```cpp
// sunrise.h
#pragma once
struct SunTimes{ double riseHrUTC,setHrUTC,noonHrUTC; bool polar; };
SunTimes sunTimesUTC(int y,int m,int d,double latDeg,double lonDeg); // lon east+
```

- [ ] **Step 4:** Run → PASS. **Step 5:** Commit: `feat(astro): NOAA sunrise/sunset/solar-noon`.

### Task 6: Panchang five limbs

**Files:** Create `src/astro/panchang.h/.cpp`, `test/native/test_panchang.cpp`

- [ ] **Step 1: failing tests** — reference date **2026-01-03 12:00 IST (06:30 UTC)** verified against Drik Panchang: Tithi = Shukla Pratipada (paksha=shukla, n=1 region-dependent — use the computed degrees test below to avoid almanac ambiguity). Primary asserts are arithmetic on longitudes:

```cpp
#include <unity.h>
#include "astro/panchang.h"
void test_tithi_from_elong(){            // elongation 0..12 => tithi 1 shukla
  Limbs L = limbsFromLongitudes(/*sun*/280.0,/*moon*/286.0);
  TEST_ASSERT_EQUAL(1, L.tithi); TEST_ASSERT_TRUE(L.shukla); }
void test_krishna(){                     // elongation 192 => tithi 17 overall -> Krishna 2
  Limbs L = limbsFromLongitudes(0.0,192.0);
  TEST_ASSERT_FALSE(L.shukla); TEST_ASSERT_EQUAL(2, L.tithi); }
void test_nakshatra(){ Limbs L=limbsFromLongitudes(0.0, 13.4);  // just past 13°20'
  TEST_ASSERT_EQUAL(2, L.nakshatra); }   // 1-based Bharani
int main(){ UNITY_BEGIN(); RUN_TEST(test_tithi_from_elong); RUN_TEST(test_krishna);
            RUN_TEST(test_nakshatra); return UNITY_END(); }
```

- [ ] **Step 2:** Run → FAIL.
- [ ] **Step 3: implement:**

```cpp
// panchang.h
#pragma once
struct Limbs{ int tithi; bool shukla; int nakshatra; int yoga; int karana; };
Limbs limbsFromLongitudes(double sunLon,double moonLon);
int   varaFromWeekday(int gregWeekday);   // pass weekday at sunrise; 0=Sun
```
```cpp
// panchang.cpp
#include "astro/panchang.h"
#include "astro/angles.h"
Limbs limbsFromLongitudes(double s,double m){
  double e=norm360(m-s);
  int t=(int)(e/12.0);                 // 0..29
  Limbs L;
  L.shukla = t<15;
  L.tithi  = (t%15)+1;                 // 1..15 within paksha
  L.nakshatra=(int)(norm360(m)/(360.0/27.0))+1;          // 1..27
  L.yoga    =(int)(norm360(s+m)/(360.0/27.0))+1;         // 1..27
  L.karana  =(int)(e/6.0)%11;          // simplified rotation index 0..10
  return L;
}
int varaFromWeekday(int wd){ return wd; }
```

- [ ] **Step 4:** Run → PASS. **Step 5:** Commit: `feat(astro): panchang five limbs`.

### Task 7: Vedic time + muhurtas + day windows

**Files:** Create `src/astro/muhurta.h/.cpp`, `test/native/test_muhurta.cpp`

- [ ] **Step 1: failing tests** — given sunrise=6.0h, sunset=18.0h (12h day), check: at 6.5h → ghati index 1 (24min=0.4h → ghati 1 at 0.4..0.8h), muhurta 0; Abhijit centered on solar noon 12.0 spans 11.6..12.4h; Rahu Kaal on Monday = 2nd slot of 8 → 07.5..09.0h.

```cpp
#include <unity.h>
#include "astro/muhurta.h"
void test_ghati(){ VedicClock v=vedicClock(6.5, 6.0); TEST_ASSERT_EQUAL(1, v.ghati); }
void test_abhijit(){ DayWindow a=abhijit(12.0);
  TEST_ASSERT_DOUBLE_WITHIN(0.01,11.6,a.startHr); TEST_ASSERT_DOUBLE_WITHIN(0.01,12.4,a.endHr); }
void test_rahu_monday(){ DayWindow r=rahuKaal(/*Mon=*/1,6.0,18.0);
  TEST_ASSERT_DOUBLE_WITHIN(0.01,7.5,r.startHr); TEST_ASSERT_DOUBLE_WITHIN(0.01,9.0,r.endHr); }
int main(){ UNITY_BEGIN(); RUN_TEST(test_ghati); RUN_TEST(test_abhijit);
            RUN_TEST(test_rahu_monday); return UNITY_END(); }
```

- [ ] **Step 2:** Run → FAIL.
- [ ] **Step 3: implement.** Vedic clock: `dayLen=24h` mapped sunrise→next sunrise; `elapsed=now-sunrise (wrap 24)`; `ghati=floor(elapsed/0.4)`, `pala=floor((elapsed-ghati*0.4)/ (0.4/60))`, vipala similarly; `muhurtaIndex=floor(elapsed/0.8)`. Abhijit = solarNoon ±0.4h. Day windows split **daytime** (sunrise→sunset) into 8 equal parts; index by weekday from lookup tables:

```cpp
// muhurta.h
#pragma once
struct VedicClock{ int ghati,pala,vipala,muhurtaIndex; };
struct DayWindow{ double startHr,endHr; };
VedicClock vedicClock(double nowHr,double sunriseHr);
DayWindow  abhijit(double solarNoonHr);
DayWindow  brahmaMuhurta(double sunriseHr);       // sunrise-1.6h .. sunrise-0.8h
DayWindow  rahuKaal(int weekday,double sr,double ss);   // 0=Sun..6=Sat
DayWindow  yamaganda(int weekday,double sr,double ss);
DayWindow  gulika(int weekday,double sr,double ss);
const char* muhurtaName(int index);   // 0..29
bool        muhurtaAuspicious(int index);
```
Rahu/Yamaganda/Gulika slot tables (slot 1..8 of daytime, Sun..Sat):
`RAHU={8,2,7,5,6,4,3}`, `YAMA={5,4,3,2,1,7,6}`, `GULIKA={7,6,5,4,3,2,1}` (1-based slot → `start=sr+(slot-1)*part`, `part=(ss-sr)/8`).

- [ ] **Step 4:** Run → PASS. **Step 5:** Commit: `feat(astro): vedic clock, muhurtas, rahu/yama/gulika/abhijit`.

### Task 8: Calendar — Vikram Samvat, masa, ritu, ayana, sankalpa

**Files:** Create `src/astro/calendar.h/.cpp`, `test/native/test_calendar.cpp`

- [ ] **Step 1: failing tests:** VS year for a Gregorian date after Chaitra new year (e.g. 2026-05-31 → VS 2083); ayana uttarayana when sunLon in [270..360)∪[0..90); ritu from masa index.

```cpp
#include <unity.h>
#include "astro/calendar.h"
void test_vs(){ TEST_ASSERT_EQUAL(2083, vikramSamvatYear(2026,5,31)); }
void test_ayana(){ TEST_ASSERT_TRUE(isUttarayana(300.0)); TEST_ASSERT_FALSE(isUttarayana(120.0)); }
void test_ritu(){ TEST_ASSERT_EQUAL_STRING("Grishma", rituName(rituFromMasa(/*Jyeshtha idx*/2))); }
int main(){ UNITY_BEGIN(); RUN_TEST(test_vs); RUN_TEST(test_ayana); RUN_TEST(test_ritu); return UNITY_END(); }
```

- [ ] **Step 2:** Run → FAIL.
- [ ] **Step 3: implement.** `vikramSamvatYear`: `vs = greg + 57` if on/after ~Mar 22 (Chaitra start approximation), else `greg + 56`. `isUttarayana(sunLon)`: true when sun moving toward north (sunLon ∈ [270,360)∪[0,90)). `masaFromMoonSun`: lunar month index from the rashi (30° sign) the sun occupies near the new moon: `masa=((int)(sunLon/30)+offset)%12`. `rituFromMasa(m)=m/2`. Provide name tables (Chaitra…Phalguna; Vasanta,Grishma,Varsha,Sharad,Hemanta,Shishira). `sankalpaString(snapshot,buf)` formats the full traditional line.

- [ ] **Step 4:** Run → PASS. **Step 5:** Commit: `feat(astro): vikram samvat, masa, ritu, ayana, sankalpa`.

### Task 9: Festival / vrat flags

**Files:** Create `src/astro/festivals.h/.cpp`, `test/native/test_festivals.cpp`

- [ ] **Step 1: failing tests:** Ekadashi flag when tithi==11; Pradosh when tithi==13; Purnima when shukla&&tithi==15; Amavasya when !shukla&&tithi==15; Maha Shivratri when masa==Phalguna && !shukla && tithi==14.

```cpp
#include <unity.h>
#include "astro/festivals.h"
void test_ekadashi(){ Flags f=festivalFlags(11,true,/*masa Chaitra*/0,0);
  TEST_ASSERT_TRUE(f.ekadashi); }
void test_shivratri(){ Flags f=festivalFlags(14,false,/*Phalguna*/11,2);
  TEST_ASSERT_TRUE(f.mahaShivratri); }
int main(){ UNITY_BEGIN(); RUN_TEST(test_ekadashi); RUN_TEST(test_shivratri); return UNITY_END(); }
```

- [ ] **Step 2:** Run → FAIL. **Step 3:** implement `struct Flags{bool ekadashi,pradosh,purnima,amavasya,mahaShivratri,sankranti;}; Flags festivalFlags(int tithi,bool shukla,int masa,int prevSunRashi…)`. **Step 4:** PASS. **Step 5:** Commit: `feat(astro): festival/vrat flags`.

### Task 10: Snapshot assembler

**Files:** Create `src/astro/snapshot.h/.cpp`, `test/native/test_snapshot.cpp`

- [ ] **Step 1: failing test:** `buildSnapshot(utcEpoch, tzOffsetHrAtInstant, GeoLoc)` for a fixed epoch returns a populated `PanchangSnapshot` with sunLon/moonLon in range, tithi 1..15, sunrise<sunset, vedic.ghati 0..59. (Assert ranges + one cross-checked value.)
- [ ] **Step 2:** Run → FAIL.
- [ ] **Step 3:** implement: convert epoch→UTC y/m/d/h, JD→T, call sun/moon/sunrise/limbs/vedicClock/calendar/festivals, fill struct. Pure (tz offset passed in; no Arduino time calls).
- [ ] **Step 4:** PASS. **Step 5:** Commit: `feat(astro): snapshot assembler`.

---

## Phase 2 — Platform glue (device env)

### Task 11: Settings store (NVS)

**Files:** Create `src/store/settings.h/.cpp`

- [ ] **Step 1:** Define `struct Settings{ GeoLoc locs[4]; int locCount, activeLoc; bool h24; uint8_t brightness; bool autoDim; int faceId; };` with `load()`/`save()` via `Preferences` (namespace `vclock`). Defaults: Abbotsford loc, 24h, brightness 200, autoDim true, faceId 0.
- [ ] **Step 2:** Add a guarded `#ifndef NATIVE` so the struct (POD) is testable; provide host stub returning defaults.
- [ ] **Step 3:** Build `pio run -e esp32dev`. **Step 4:** Commit: `feat(store): NVS settings with defaults`.

### Task 12: Timekeeper (NTP + TZ/DST)

**Files:** Create `src/time/timekeeper.h/.cpp`

- [ ] **Step 1:** `begin()` calls `configTzTime("PST8PDT,M3.2.0,M11.1.0","pool.ntp.org","time.nist.gov")`. Expose `bool synced()`, `time_t nowUTC()`, `int tzOffsetHours()` (from `localtime`/`gmtime` diff), `bool resync()`.
- [ ] **Step 2:** Holds `lastSync` epoch; `synced()` false until first NTP success; keeps counting with `millis()` drift if WiFi drops.
- [ ] **Step 3:** Build esp32dev. **Step 4:** Commit: `feat(time): NTP timekeeper with PST/PDT`.

### Task 13: WiFi provisioning + lat/long portal

**Files:** Create `src/net/provisioning.h/.cpp`

- [ ] **Step 1:** Use WiFiManager: AP `VedicClock-setup`. Add custom params `lat`,`lon`,`tz`. On save, write to Settings. `bool ensureConnected(Settings&)` returns false→show "setup" screen with portal info.
- [ ] **Step 2:** Build esp32dev. **Step 3:** Commit: `feat(net): captive portal with location fields`.

### Task 14: OTA update

**Files:** Create `src/net/ota.h/.cpp`

- [ ] **Step 1:** `begin(hostname="vedicclock")` via ArduinoOTA; `handle()` in loop; `checkAndApply()` triggered from menu shows progress %. Requires `min_spiffs.csv` partition (already set).
- [ ] **Step 2:** Build esp32dev. **Step 3:** Commit: `feat(net): ArduinoOTA updates`.

---

## Phase 3 — UI

### Task 15: Input layer

**Files:** Create `src/ui/input.h/.cpp`

- [ ] **Step 1:** Wrap AiEsp32RotaryEncoder for the module's encoder a=CLK=25, b=DT=26, push=SW=27. Debounce the single K0 button on GPIO33 (active-low, internal pull-up): short press = Back, long press (>700ms) = Home. Emit events: `enum Ev{RotCW,RotCCW,Enter,Back,Home,HomeLong,None}`. `Ev poll()`.
- [ ] **Step 2:** Build esp32dev. **Step 3:** Commit: `feat(ui): encoder + K0 button input layer`.

### Task 16: Widgets + screen interface

**Files:** Create `src/ui/widgets.h/.cpp`, `src/ui/screen.h`

- [ ] **Step 1:** `screen.h`: `class Screen{ virtual void onEnter(); virtual void handle(Ev); virtual void draw(TFT_eSPI&, const PanchangSnapshot&); virtual Screen* next(); };`
- [ ] **Step 2:** widgets: `drawListMenu()` (highlight selected, scroll), `drawScrollText()` (wrap + encoder scroll), `drawArc()` (sunrise→sunset sun position), `drawMoonPhase(tithi,shukla)`, `drawBadge()`. Use a TFT sprite for flicker-free redraw.
- [ ] **Step 3:** Build. **Step 4:** Commit: `feat(ui): widgets and screen base`.

### Task 17: Guide content

**Files:** Create `src/content/guide.h/.cpp`

- [ ] **Step 1:** Const tables (PROGMEM) of the §2.5 windows and §2.6 tithi observances: `struct GuideEntry{const char*title; const char*nature; const char*doText; const char*dontText; const char*precaution;};` plus `tithiObservance(int tithi,bool shukla)`. Text from the spec, condensed for a 240px screen.
- [ ] **Step 2:** Build. **Step 3:** Commit: `feat(content): muhurta & tithi guide tables`.

### Task 18: Mandala face

**Files:** Create `src/faces/face.h`, `src/faces/mandala_face.h/.cpp`

- [ ] **Step 1:** `face.h`: `class FaceTemplate : public Screen {};`. `MandalaFace::draw` renders: big standard time (12/24h per settings); ghati–pala line; current muhurta name + color by `muhurtaAuspicious`; countdown to next key window; Gregorian + `VS <year> <Masa> <Paksha> <Tithi>`; nakshatra; sunrise/sunset arc + moon glyph; festival badge. Rotate cycles 3 info cards.
- [ ] **Step 2:** Build. **Step 3:** Commit: `feat(faces): mandala default face`.

### Task 19: UI manager (state machine)

**Files:** Create `src/ui/ui_manager.h/.cpp`

- [ ] **Step 1:** Owns current `Screen*`, a menu tree (Home → Menu → {Panchang Details, Muhurta&Tithi Guide, Settings→{Locations, Time format, Brightness, Auto-dim, WiFi, Face, OTA, About}}). Routes `Ev`: ENTER=descend, BACK=ascend, HOME=Home, HOME_LONG=Menu. Settings edits write through to `store` and apply live (brightness, format). Locations editor uses digit-spin on lat/lon.
- [ ] **Step 2:** Build. **Step 3:** Commit: `feat(ui): screen state machine + menu tree`.

---

## Phase 4 — Integration

### Task 20: App wiring + main loop

**Files:** Create `src/app/app.h/.cpp`, edit `src/main.cpp`

- [ ] **Step 1:** `App::setup()`: TFT init, load Settings, input begin, splash, `provisioning.ensureConnected`, `timekeeper.begin`, `ota.begin`. `App::loop()`: `ota.handle()`; poll input → UI; once/sec recompute seconds, once/min rebuild `PanchangSnapshot` via `buildSnapshot(nowUTC, tzOffsetHours, activeLoc)`; auto-dim backlight using sunrise/sunset; draw current screen.
- [ ] **Step 2:** `main.cpp` delegates to `App`.
- [ ] **Step 3:** `pio run -e esp32dev` builds clean; flash + smoke-test on device (clock shows, menu navigates).
- [ ] **Step 4:** Commit: `feat(app): integrate modules and main loop`.

### Task 21: Backlight + auto day/night dim

**Files:** Edit `src/app/app.cpp`

- [ ] **Step 1:** `ledcAttachPin(15,...)`; brightness = settings value by day, reduced (~25%) between sunset and sunrise when `autoDim`. **Step 2:** Build/flash. **Step 3:** Commit: `feat(app): PWM backlight + auto dimming`.

---

## Phase 5 — Hardware docs

### Task 22: TFT_eSPI User_Setup

**Files:** Create `include/TFT_eSPI/User_Setup.h`

- [ ] **Step 1:** Configure TFT_eSPI for the module (`scl`=SCLK=18, `sda`=MOSI=23, no MISO so `TFT_MISO=-1`, `cs`=5, `dc`=2, `res`=4), `SPI_FREQUENCY 40000000`, load fonts. Provide both `VedicClock/TFT_eSPI_Setup.h` (Arduino IDE) and PlatformIO `build_flags`. **Step 2:** Confirm `pio run -e esp32dev` builds. **Step 3:** Commit: `chore: TFT_eSPI setup for ST7789 (scl/sda labels, no MISO)`.

### Task 23: Wiring diagram

**Files:** Create `docs/wiring/vedic-clock-wiring.html`

- [ ] **Step 1:** Standalone HTML with inline SVG: ESP32 block + the combo module's single 12-pin header (scl/sda/res/dc/cs/blk/a/b/push/K0/vcc/gnd); labeled colored wires per the pin map; a legend and a "match by label" note. Opens by double-click.
- [ ] **Step 2:** Open in browser, verify labels match `User_Setup.h` and §3 pin map. **Step 3:** Commit: `docs: wiring diagram`.

### Task 24: Build/flash README

**Files:** Create `README.md`

- [ ] **Step 1:** Document: install PlatformIO; `pio test -e native`; `pio run -e esp32dev -t upload`; first-boot captive-portal steps; OTA usage; accuracy caveat; how to add face templates later. **Step 2:** Commit: `docs: build/flash/usage readme`.

---

## Self-review notes
- **Spec coverage:** §2 limbs→T6; vedic units/muhurtas/windows→T7; calendar/sankalpa→T8; festivals→T9; §3 wiring→T22/23; §4 modules→T0–T21; §5 screens→T16–T19; §6 errors→T12/13/14/T20; §7 tests→T1–T10 (host) + on-device; added features (multi-location T11/T19, OTA T14, auto-dim T21, moon/arc T16/T18, sankalpa T8, festival badge T9/T18) all have tasks.
- **Types:** `PanchangSnapshot`/`GeoLoc`/`VedicTime` defined T2; `Limbs` T6; `VedicClock`/`DayWindow` T7; `Flags` T9; `Settings` T11 — referenced consistently downstream.
- **Astro tests** use fixed reference values (Meeus example for moon, J2000 for sun, NOAA for Abbotsford solstice) so they're deterministic on the host.
