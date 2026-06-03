#pragma once

// Thin wrapper around ArduinoOTA so new firmware (and future face templates)
// can be pushed over WiFi without a cable. Requires an OTA-capable partition
// scheme (min_spiffs.csv, set in platformio.ini).
class Ota {
public:
    void begin(const char* hostname = "vedicclock");
    void handle();                 // call every loop
    bool inProgress() const;
    int  progressPercent() const;

    // Public so the C-style ArduinoOTA callbacks can update them.
    bool inProgress_ = false;
    int  percent_ = 0;
};
