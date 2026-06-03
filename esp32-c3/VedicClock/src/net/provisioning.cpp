#include "src/net/provisioning.h"
#include <WiFi.h>
#include <WiFiManager.h>
#include <stdlib.h>
#include <string.h>

static const char* kApName = "VedicClock-setup";

// Pull the custom lat/lon/tz fields out of the portal into the active location.
static void captureLocation(Settings& s, WiFiManagerParameter& lat,
                            WiFiManagerParameter& lon, WiFiManagerParameter& tz) {
    StoredLoc& L = s.locs[s.activeLoc];
    if (strlen(lat.getValue()) > 0) L.lat = atof(lat.getValue());
    if (strlen(lon.getValue()) > 0) L.lon = atof(lon.getValue());
    if (strlen(tz.getValue()) > 0) {
        strncpy(L.tz, tz.getValue(), sizeof(L.tz) - 1);
        L.tz[sizeof(L.tz) - 1] = '\0';
    }
}

bool Provisioning::ensureConnected(Settings& s, void (*statusCb)(const char*)) {
    WiFiManager wm;
    char latBuf[16], lonBuf[16];
    snprintf(latBuf, sizeof(latBuf), "%.4f", s.locs[s.activeLoc].lat);
    snprintf(lonBuf, sizeof(lonBuf), "%.4f", s.locs[s.activeLoc].lon);

    WiFiManagerParameter pLat("lat", "Latitude (deg)", latBuf, 15);
    WiFiManagerParameter pLon("lon", "Longitude (deg, east +)", lonBuf, 15);
    WiFiManagerParameter pTz("tz", "POSIX TZ", s.locs[s.activeLoc].tz, 39);
    wm.addParameter(&pLat);
    wm.addParameter(&pLon);
    wm.addParameter(&pTz);

    if (statusCb) statusCb(kApName);
    wm.setConfigPortalTimeout(300); // 5 min, then continue with whatever we have

    bool ok = wm.autoConnect(kApName);
    captureLocation(s, pLat, pLon, pTz);
    settingsSave(s);
    return ok && WiFi.status() == WL_CONNECTED;
}

bool Provisioning::openPortal(Settings& s) {
    WiFiManager wm;
    char latBuf[16], lonBuf[16];
    snprintf(latBuf, sizeof(latBuf), "%.4f", s.locs[s.activeLoc].lat);
    snprintf(lonBuf, sizeof(lonBuf), "%.4f", s.locs[s.activeLoc].lon);

    WiFiManagerParameter pLat("lat", "Latitude (deg)", latBuf, 15);
    WiFiManagerParameter pLon("lon", "Longitude (deg, east +)", lonBuf, 15);
    WiFiManagerParameter pTz("tz", "POSIX TZ", s.locs[s.activeLoc].tz, 39);
    wm.addParameter(&pLat);
    wm.addParameter(&pLon);
    wm.addParameter(&pTz);

    bool ok = wm.startConfigPortal(kApName);
    captureLocation(s, pLat, pLon, pTz);
    settingsSave(s);
    return ok && WiFi.status() == WL_CONNECTED;
}

bool Provisioning::isConnected() const {
    return WiFi.status() == WL_CONNECTED;
}

void Provisioning::factoryReset() {
    WiFiManager wm;
    wm.resetSettings();             // clear WiFiManager-stored credentials
    WiFi.disconnect(true, true);    // erase WiFi config from NVS
}
