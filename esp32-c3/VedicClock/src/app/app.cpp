#include "src/app/app.h"
#include <Arduino.h>
#include <WiFi.h>
#include <TFT_eSPI.h>

#include "src/store/settings.h"
#include "src/time/timekeeper.h"
#include "src/net/provisioning.h"
#include "src/net/ota.h"
#include "src/net/webui.h"
#include "src/ui/input.h"
#include "src/ui/ui_manager.h"
#include "src/ui/splash.h"
#include "src/faces/mandala_face.h"
#include "src/faces/ujjain_face.h"
#include "src/astro/snapshot.h"

#define PIN_TFT_BL 3   // ESP32-C3 Super Mini backlight pin (module 'blk')

// Backlight PWM is portable across Arduino-ESP32 core 2.x and 3.x.
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  static inline void blBegin() { ledcAttach(PIN_TFT_BL, 5000, 8); }
  static inline void blWrite(uint8_t v) { ledcWrite(PIN_TFT_BL, v); }
#else
  static inline void blBegin() { ledcSetup(0, 5000, 8); ledcAttachPin(PIN_TFT_BL, 0); }
  static inline void blWrite(uint8_t v) { ledcWrite(0, v); }
#endif

static TFT_eSPI     tft;
static Settings     cfg;
static TimeKeeper   timekeeper;
static Provisioning provisioning;
static Ota          ota;
static Input        input;
static UiManager    ui;
static MandalaFace  mandala;
static UjjainFace   ujjain;
static WebUI        webui;

// Latest snapshot, shared with the web UI (updated once per second).
static PanchangSnapshot gSnap;

static uint32_t lastTick = 0;
static uint32_t lastMsg = 0;

static void portalStatus(const char* ap) {
    tft.fillScreen(TFT_BLACK);
    tft.setTextDatum(MC_DATUM);
    tft.setTextColor(TFT_ORANGE, TFT_BLACK);
    tft.setTextFont(4);
    tft.drawString("WiFi Setup", tft.width() / 2, tft.height() / 2 - 24);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setTextFont(2);
    tft.drawString("Join WiFi AP:", tft.width() / 2, tft.height() / 2 + 6);
    tft.drawString(ap, tft.width() / 2, tft.height() / 2 + 26);
    tft.setTextDatum(TL_DATUM);
}

void App::setup() {
    Serial.begin(115200);

    tft.init();
    tft.setRotation(1);          // landscape 320x240 on a native 240x320 ST7789
                                 // (TFT_WIDTH 240 / TFT_HEIGHT 320). Upside-down? use 3.
    tft.fillScreen(TFT_BLACK);
    blBegin();
    blWrite(200);

    settingsLoad(cfg);

    // Boot splash: "APRT Chopras present" -> title + emblem/Ganesha.
    // Cosmic background on the splash when enabled (bit 0 of cosmicBg).
    splash::show(tft, (cfg.cosmicBg & 1) != 0);

    input.begin();

    ui.begin(&tft, &cfg, &timekeeper, &provisioning, &ota);
    ui.addFace(&mandala);   // faceId 0
    ui.addFace(&ujjain);    // faceId 1 (Ujjain-style dial)

    // WiFi onboarding (captive portal if needed).
    provisioning.ensureConnected(cfg, portalStatus);

    // NTP + timezone.
    timekeeper.begin(cfg.active().tz);
    ui.showMessage("Syncing time", "via NTP...");
    uint32_t t0 = millis();
    while (!timekeeper.synced() && millis() - t0 < 15000) {
        ota.handle();
        delay(200);
    }

    ota.begin("vedicclock");

    // Web UI (view panchang + edit settings over WiFi).
    if (WiFi.status() == WL_CONNECTED) {
        webui.begin(&cfg, &timekeeper, &gSnap);
        String ip = WiFi.localIP().toString();
        ui.showMessage("Web UI ready", ip.c_str());
        Serial.print("Web UI at http://"); Serial.println(ip);
        delay(2000);
    }

    // First draw.
    if (timekeeper.synced()) {
        gSnap = buildSnapshot(timekeeper.nowUTC(), timekeeper.tzOffsetHours(), cfg.active());
        ui.onSnapshot(gSnap);
    }
}

void App::loop() {
    ota.handle();
    webui.handle();

    Ev e = input.poll();
    if (e != Ev::None) ui.handle(e);

    uint32_t now = millis();
    if (now - lastTick >= 1000) {
        lastTick = now;

        if (timekeeper.synced()) {
            gSnap = buildSnapshot(timekeeper.nowUTC(),
                                  timekeeper.tzOffsetHours(),
                                  cfg.active());
            // Auto day/night dimming.
            double nowHr = gSnap.hour + gSnap.minute / 60.0;
            bool night = (nowHr < gSnap.sunriseHr) || (nowHr >= gSnap.sunsetHr);
            uint8_t target = cfg.brightness;
            if (cfg.autoDim && night) target = cfg.brightness / 4;
            blWrite(target);

            ui.onSnapshot(gSnap);
        } else if (now - lastMsg >= 3000) {
            lastMsg = now;
            ui.showMessage("Time not synced", "Check WiFi / menu");
        }
    }
}
