#pragma once
#include "src/faces/face.h"

// Default face: large standard clock + Vedic time + panchang panel + sun arc,
// moon glyph and festival badge.
class MandalaFace : public Face {
public:
    const char* name() const override { return "Mandala"; }
    void draw(TFT_eSPI& tft, const PanchangSnapshot& s,
              const Settings& cfg, int infoCard, bool full) override;
};
