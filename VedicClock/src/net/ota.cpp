#include "src/net/ota.h"
#include <ArduinoOTA.h>

// ArduinoOTA uses C-style callbacks; route them to a single instance.
static Ota* g_ota = nullptr;

void Ota::begin(const char* hostname) {
    g_ota = this;
    ArduinoOTA.setHostname(hostname);
    ArduinoOTA.onStart([]() { if (g_ota) { g_ota->inProgress_ = true; g_ota->percent_ = 0; } });
    ArduinoOTA.onEnd([]()   { if (g_ota) { g_ota->inProgress_ = false; g_ota->percent_ = 100; } });
    ArduinoOTA.onProgress([](unsigned int p, unsigned int t) {
        if (g_ota && t) g_ota->percent_ = (int)(p * 100 / t);
    });
    ArduinoOTA.onError([](ota_error_t) { if (g_ota) g_ota->inProgress_ = false; });
    ArduinoOTA.begin();
}

void Ota::handle() { ArduinoOTA.handle(); }
bool Ota::inProgress() const { return inProgress_; }
int  Ota::progressPercent() const { return percent_; }
