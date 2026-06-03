# The Ujjain Face — what it shows and what it means

The **Ujjain** face (Settings → Face → *Ujjain*) is a circular dial inspired by the Ujjain
Vikramaditya Vedic Clock. It packs the full Panchang and the Vedic clock into one 320×240 screen.
Text is transliterated Latin (the display can't render Devanagari).

## Layout diagram

```
 +----------------------------------------------------------------+
 | 20:32:21                  • (Sun marker)            31 May 2026 |   <- corners
 |                            S I M H A   (Sun rashi)              |
 |               .  '  `   Purva Ashadha  '  .   (Nakshatra)       |
 |            .              ( moon-phase glyph )            .      |
 |          .                    Pratipada                   .     |   <- centre stack
 |         '                      (96 deg)                    `    |
 |   ( ring + ticks )             G i r i s h a   (muhurta)        |
 |        +------+                                   +------+      |
 |        | (moon|   Vrischika                Bava   |karana|      |   <- side discs
 |        | disc)|   Chandra                 Karana  | emblm|      |
 |        +------+                                   +------+      |
 |                      15 : 14 : 13   (big Vedic time)            |
 |                   Muhurt    Kala    Kashta                      |   <- units labels
 |          Ashadha  |  Shukla Paksha  |  Pratipada                |   <- masa|paksha|tithi
 |                          VS 2083                                |   <- samvat
 | Ravivara                                          Abbotsford    |   <- corners
 +----------------------------------------------------------------+
```

## Element-by-element

| Position | Field | What it is | What it can show |
|---|---|---|---|
| Top centre | **Sun rashi** | The zodiac sign the **Sun** occupies (its longitude ÷ 30°). | Mesha, Vrishabha, Mithuna, Karka, **Simha**, Kanya, Tula, Vrischika, Dhanu, Makara, Kumbha, Meena |
| Under it | **Nakshatra** | The lunar mansion the **Moon** occupies (1 of 27, 13°20′ each). | Ashwini … Revati (e.g. *Purva Ashadha*) |
| Centre glyph | **Moon phase** | A disc filled to match the illuminated fraction for the current tithi/paksha. | New → crescent → half → gibbous → full |
| Centre | **Tithi** | The lunar day (Moon's lead over the Sun in 12° steps). | Pratipada … Chaturdashi, **Purnima/Amavasya** |
| Under tithi | **(NN deg)** | The Sun–Moon **elongation** in degrees that defines the phase/tithi. | 0° (new) … 180° (full) … 360° |
| Below | **Muhurta** (name) | The currently running named muhurta of the day (1 of 30). Colour = quality: **green** auspicious, **red** inauspicious, **amber** neutral. | Rudra, Ahi, Mitra … Brahma, Samudra (e.g. *Girisha*) |
| Left disc | **Moon rashi** + "Chandra" | The zodiac sign the **Moon** occupies. | Mesha … Meena (e.g. *Vrischika*) |
| Right disc | **Karana** + "Karana" | The half-tithi (1 of 11 in rotation). | Bava, Balava, Kaulava … Kimstughna |
| Big centre | **Muhurta : Kala : Kashta** | **Vedic time** since local sunrise, split 30 : 30 : 30. 1 muhurta = 48 min, 1 kala = 1.6 min, 1 kashta = 3.2 s. | `00:00:00` at sunrise → `29:29:29` just before next sunrise |
| Bottom strip | **Masa \| Paksha \| Tithi** | Lunar month, fortnight, and tithi together. | e.g. *Ashadha \| Shukla Paksha \| Pratipada* |
| Lowest | **VS NNNN** | **Vikram Samvat** year (≈ Gregorian + 57). | e.g. *VS 2083* |
| Top-left | **Standard clock** | Local civil time `HH:MM:SS` (12/24h per settings). | e.g. *20:32:21* |
| Top-right | **Date** | Gregorian date. | e.g. *31 May 2026* |
| Bottom-left | **Vara** | Weekday at sunrise. | Ravivara … Shanivara |
| Bottom-right | **Location** | The active location's name. | e.g. *Abbotsford*, *Ujjain* |
| Ring + ticks | Decorative | Concentric circles + 24 tick marks evoking the Ujjain dial. | — |

## Worked example

Reading the sample above:
- **Simha** — the Sun is in Leo.
- **Purva Ashadha** — the Moon is in that nakshatra right now.
- **Pratipada (96°)** — 1st tithi; Sun–Moon elongation ~96°.
- **Girisha** — the running muhurta (colour shows if it's a good time to start things).
- **Vrischika / Chandra** — the Moon is in Scorpio.
- **Bava / Karana** — the current karana.
- **15:14:13** — 15 muhurtas, 14 kalas, 13 kashtas have elapsed since sunrise
  (≈ 15×48 min + 14×1.6 min ≈ 12 h 22 min after sunrise).
- **Ashadha | Shukla Paksha | Pratipada** — lunar month, bright fortnight, 1st tithi.
- **VS 2083** — Vikram Samvat year.
- Corners — civil time 20:32:21, date 31 May 2026, Sunday (*Ravivara*), at *Abbotsford*.

## How it updates
- The **standard clock** and the **Muhurta:Kala:Kashta** refresh every second.
- The rest (rashis, nakshatra, tithi, muhurta name, masa/paksha, samvat, moon phase) recompute each
  minute.
- With **Settings → Cosmic BG → Faces/Both**, the dial floats over a starfield; otherwise it sits on
  deep blue.

## Notes & accuracy
- All values are computed **offline** for your configured latitude/longitude (Sun & Moon positions,
  sunrise). Accuracy ≈ ±1–2 minutes.
- **Karana** and **Masa** naming use simplifications — treat them as indicative.
- Computed Panchang is **guidance**; confirm important muhurtas with a qualified almanac/astrologer.
- Switch the active location (and therefore sunrise, Vedic time, and all timings) from
  **Settings → Location** or the web UI.
