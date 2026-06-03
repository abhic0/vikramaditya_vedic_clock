#pragma once
#include "src/store/settings.h"

// WiFi onboarding via captive portal. On first boot (or when saved credentials
// fail), it raises an AP named "VedicClock-setup" whose page also lets the user
// enter latitude / longitude / TZ, which are written into the active location.
class Provisioning {
public:
    // Try saved creds; if none/fail, open the blocking captive portal.
    // Returns true if the device is connected to WiFi afterwards.
    bool ensureConnected(Settings& s, void (*statusCb)(const char* ssid) = nullptr);

    // Explicitly (re)open the configuration portal from the menu.
    bool openPortal(Settings& s);

    bool isConnected() const;

    // Erase stored WiFi credentials (factory reset). Caller should reboot after.
    void factoryReset();
};
