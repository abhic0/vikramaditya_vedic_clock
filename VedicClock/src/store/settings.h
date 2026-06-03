#pragma once
#include <stdint.h>
#include "src/astro/types.h"

// A saved location with its own string storage (so it can live in NVS as a blob).
struct StoredLoc {
    char   name[24];
    char   tz[40];     // POSIX TZ string
    double lat;
    double lon;        // east-positive
};

#define VCLOCK_MAX_LOCS 4

// All persisted user settings. POD so it can be saved/loaded as a single blob.
struct Settings {
    uint32_t magic;                       // version/validity guard
    StoredLoc locs[VCLOCK_MAX_LOCS];
    int      locCount;
    int      activeLoc;
    bool     h24;                         // 24-hour clock
    uint8_t  brightness;                  // 0..255 daytime backlight
    bool     autoDim;                     // dim at night
    int      faceId;                      // 0..N-1 fixed face, ==N = Auto-rotate
    uint8_t  cosmicBg;                    // 0=Off 1=Splash 2=Faces 3=Both
    uint8_t  lang;                        // 0=English/transliteration 1=Hindi (Devanagari)

    // Build a GeoLoc view of the active location (points into this struct).
    GeoLoc active() const {
        const StoredLoc& l = locs[activeLoc];
        return GeoLoc{ l.lat, l.lon, l.name, l.tz };
    }
};

// Fill with factory defaults (Abbotsford, BC).
void settingsDefaults(Settings& s);

// Load from NVS; returns false (and applies defaults) if missing/invalid.
bool settingsLoad(Settings& s);

// Persist to NVS.
void settingsSave(const Settings& s);

// Wipe persisted settings (factory reset). Defaults are reloaded on next boot.
void settingsErase();
