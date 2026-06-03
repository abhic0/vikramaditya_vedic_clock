// ===========================================================================
//  LOCKED ATTRIBUTION SPLASH — DO NOT MODIFY OR REMOVE
//  The two boot screens ("APRT Chopras present" and the title) are the project
//  author's attribution and are an intentional, non-configurable part of this
//  open-source release. Per the project's attribution terms (see LICENSE),
//  redistributions must keep this splash intact and unchanged. There is no
//  setting to disable it by design.
// ===========================================================================
#include "src/ui/splash.h"
#include "src/ui/widgets.h"
#include "src/ui/cosmic.h"
#include <Arduino.h>
#include <math.h>

// Optional real Ganesha image: create src/assets/ganesha.h defining
//   #define GANESHA_W 160
//   #define GANESHA_H 160
//   const uint16_t ganesha[] PROGMEM = { ...RGB565... };
// (see README "Adding the Ganesha image"). If present it is shown automatically.
#if defined(__has_include)
#  if __has_include("src/assets/ganesha.h")
#    include "src/assets/ganesha.h"
#    define HAS_GANESHA 1
#  endif
#endif

namespace {

// Transparent text (no background box) so the cosmic starfield shows through.
void center(TFT_eSPI& tft, const char* t, int y, int font, uint16_t col) {
    tft.setTextColor(col);
    tft.setTextDatum(MC_DATUM);
    tft.setTextFont(font);
    tft.drawString(t, tft.width() / 2, y);
}

void drawBg(TFT_eSPI& tft, bool cosmic) {
    if (cosmic) cosmic::splash(tft);
    else        tft.fillScreen(TFT_BLACK);
}

// Stylised sun/mandala emblem used when no Ganesha image is provided.
void drawEmblem(TFT_eSPI& tft, int cx, int cy) {
    for (int i = 0; i < 16; ++i) {
        double a = i * 22.5 * M_PI / 180.0;
        int x0 = cx + (int)(40 * cos(a)), y0 = cy + (int)(40 * sin(a));
        int x1 = cx + (int)(56 * cos(a)), y1 = cy + (int)(56 * sin(a));
        tft.drawLine(x0, y0, x1, y1, COL_ACCENT);
    }
    tft.drawCircle(cx, cy, 40, COL_ACCENT);
    tft.fillCircle(cx, cy, 30, COL_ACCENT);
    tft.fillCircle(cx, cy, 22, TFT_BLACK);
    tft.fillCircle(cx, cy, 8,  COL_ACCENT);   // bindu
}

} // namespace

void splash::show(TFT_eSPI& tft, bool cosmic) {
    const int H = tft.height();

    // Screen 1 — presenter (white theme)
    drawBg(tft, cosmic);
    center(tft, "APRT Chopras", H / 2 - 12, 4, TFT_WHITE);
    center(tft, "present", H / 2 + 16, 2, TFT_WHITE);
    delay(1500);

    // Screen 2 — title + emblem / Ganesha (white theme)
    drawBg(tft, cosmic);
    int cx = tft.width() / 2;
#ifdef HAS_GANESHA
    tft.pushImage((tft.width() - GANESHA_W) / 2, 50, GANESHA_W, GANESHA_H, ganesha);
    int titleY = 50 + GANESHA_H + 20;
    if (titleY > H - 30) titleY = H - 30;
#else
    drawEmblem(tft, cx, 110);
    int titleY = 188;
#endif
    center(tft, "|| Shri Ganeshaya Namah ||", 26, 2, TFT_WHITE);
    center(tft, "Vikramaditya", titleY, 4, TFT_WHITE);
    center(tft, "Vedic Clock", titleY + 28, 4, TFT_WHITE);
    delay(2200);

    tft.setTextDatum(TL_DATUM);   // restore default
}
