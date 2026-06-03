#pragma once
#include "src/faces/face.h"

// Ujjain-style circular dial: zodiac (Sun rashi) at top, Moon nakshatra + phase
// and tithi in the centre, the running muhurta, big Muhurta:Kala:Kashtha Vedic
// time, Moon-rashi and Karana to the sides, Masa/Paksha/Tithi and Vikram Samvat
// below, with standard time/date/weekday/location in the corners.
// Text is transliterated Latin (the display library cannot shape Devanagari).
class UjjainFace : public Face {
public:
    const char* name() const override { return "Ujjain"; }
    void draw(TFT_eSPI& tft, const PanchangSnapshot& s,
              const Settings& cfg, int infoCard, bool full) override;
};
