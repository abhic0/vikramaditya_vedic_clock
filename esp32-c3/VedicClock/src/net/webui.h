#pragma once
#include "src/store/settings.h"
#include "src/time/timekeeper.h"
#include "src/astro/types.h"

// Lightweight on-device web UI (port 80) that mirrors the display's panchang and
// lets settings be viewed/edited over WiFi. Uses the ESP32 built-in WebServer.
//   GET  /       -> styled HTML page (auto-refreshes via /api)
//   GET  /api    -> JSON snapshot of all panchang + settings
//   POST /save   -> update settings (time format, brightness, auto-dim, face,
//                   active location lat/lon/tz), persist, apply timezone
class WebUI {
public:
    // snap must point to the app's latest snapshot (updated each second).
    void begin(Settings* cfg, TimeKeeper* tk, const PanchangSnapshot* snap);
    void handle();   // call every loop
};
