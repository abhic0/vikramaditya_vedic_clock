#include "src/store/settings.h"
#include <Preferences.h>
#include <string.h>

static const uint32_t kMagic = 0x56434B31; // "VCK1"
static const char* kNs  = "vclock";
static const char* kKey = "settings";

void settingsDefaults(Settings& s) {
    memset(&s, 0, sizeof(s));
    s.magic = kMagic;
    strncpy(s.locs[0].name, "Abbotsford", sizeof(s.locs[0].name) - 1);
    strncpy(s.locs[0].tz, "PST8PDT,M3.2.0,M11.1.0", sizeof(s.locs[0].tz) - 1);
    s.locs[0].lat = 49.0504;
    s.locs[0].lon = -122.3045;
    s.locCount = 1;
    s.activeLoc = 0;
    s.h24 = true;
    s.brightness = 200;
    s.autoDim = true;
    s.faceId = 0;
    s.cosmicBg = 1;   // cosmic background on the splash by default
    s.lang = 0;       // English/transliteration (Hindi needs a Devanagari font)
}

bool settingsLoad(Settings& s) {
    Preferences p;
    p.begin(kNs, true); // read-only
    size_t got = p.getBytes(kKey, &s, sizeof(s));
    p.end();
    if (got != sizeof(s) || s.magic != kMagic ||
        s.locCount < 1 || s.locCount > VCLOCK_MAX_LOCS ||
        s.activeLoc < 0 || s.activeLoc >= s.locCount) {
        settingsDefaults(s);
        return false;
    }
    return true;
}

void settingsSave(const Settings& s) {
    Preferences p;
    p.begin(kNs, false); // read-write
    p.putBytes(kKey, &s, sizeof(s));
    p.end();
}

void settingsErase() {
    Preferences p;
    p.begin(kNs, false);
    p.clear();
    p.end();
}
