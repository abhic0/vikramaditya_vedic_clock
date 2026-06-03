#pragma once
#include <TFT_eSPI.h>
#include "src/astro/types.h"
#include "src/store/settings.h"

// A clock face template. New faces (added later) implement this interface and
// register with the UiManager, which the Settings > Face menu selects between.
class Face {
public:
    virtual ~Face() {}
    virtual const char* name() const = 0;

    // full=true redraws static panels; full=false updates only the live time
    // region (called once per second to avoid flicker).
    // infoCard cycles secondary info (0..2) via the encoder on the home screen.
    virtual void draw(TFT_eSPI& tft, const PanchangSnapshot& s,
                      const Settings& cfg, int infoCard, bool full) = 0;
};
