#include "src/faces/ujjain_face.h"
#include "src/ui/widgets.h"
#include "src/ui/cosmic.h"
#include "src/astro/names.h"
#include "src/astro/calendar.h"
#include "src/astro/muhurta.h"
#include "src/astro/angles.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

static const char* kMon[12] = {"Jan","Feb","Mar","Apr","May","Jun",
                               "Jul","Aug","Sep","Oct","Nov","Dec"};

// Transparent text so a cosmic starfield shows through.
static void centerStr(TFT_eSPI& tft, const char* t, int x, int y, int font, uint16_t col) {
    tft.setTextColor(col);
    tft.setTextDatum(MC_DATUM);
    tft.setTextFont(font);
    tft.drawString(t, x, y);
}

// Vedic time (muhurta:kala:kashtha) — redrawn every second. Centre x = cx.
static void drawVedicTime(TFT_eSPI& tft, const PanchangSnapshot& s, int cx, bool cosmic) {
    double nowHr = s.hour + s.minute / 60.0 + s.second / 3600.0;
    VedicHMS v = muhurtaKalaKashtha(nowHr, s.sunriseHr);
    char buf[16];
    snprintf(buf, sizeof(buf), "%02d:%02d:%02d", v.muhurta, v.kala, v.kashtha);
    cosmic::clear(tft, cx - 70, 150, 140, 26, cosmic);
    centerStr(tft, buf, cx, 162, 4, COL_FG);   // font 4 (compact)
}

// Standard clock, top-left corner — redrawn every second.
static void drawCornerClock(TFT_eSPI& tft, const PanchangSnapshot& s, const Settings& cfg, bool cosmic) {
    int hh = s.hour; const char* ap = "";
    if (!cfg.h24) { ap = (hh >= 12) ? "p" : "a"; hh %= 12; if (hh == 0) hh = 12; }
    char buf[16];
    snprintf(buf, sizeof(buf), "%02d:%02d:%02d%s", hh, s.minute, s.second, ap);
    cosmic::clear(tft, 0, 0, 96, 16, cosmic);
    tft.setTextColor(COL_FG);
    tft.setTextDatum(TL_DATUM);
    tft.setTextFont(2);
    tft.drawString(buf, 4, 2);
}

void UjjainFace::draw(TFT_eSPI& tft, const PanchangSnapshot& s,
                      const Settings& cfg, int /*infoCard*/, bool full) {
    const int W = tft.width();    // 320
    const int H = tft.height();   // 240
    const int cx = W / 2, cy = 116;
    const bool cosmic = (cfg.cosmicBg & 2) != 0;

    if (!full) { drawCornerClock(tft, s, cfg, cosmic); drawVedicTime(tft, s, cx, cosmic); return; }

    if (cosmic) cosmic::background(tft); else tft.fillScreen(COL_BG);
    char buf[48];

    // decorative concentric rings + outer ticks
    tft.drawCircle(cx, cy, 108, COL_DIM);
    tft.drawCircle(cx, cy, 94,  0x18C3);
    tft.drawCircle(cx, cy, 62,  COL_DIM);
    for (int i = 0; i < 24; ++i) {
        double a = deg2rad(i * 15.0);
        int x0 = cx + (int)(100 * cos(a)), y0 = cy + (int)(100 * sin(a));
        int x1 = cx + (int)(108 * cos(a)), y1 = cy + (int)(108 * sin(a));
        tft.drawLine(x0, y0, x1, y1, COL_ACCENT);
    }

    // Sun rashi (top)
    tft.fillCircle(cx, 14, 6, COL_ACCENT);
    centerStr(tft, rashiName(rashiOf(s.sunLon)), cx, 30, 2, COL_ACCENT);

    // Moon nakshatra
    centerStr(tft, nakshatraName(s.nakshatra), cx, 48, 2, COL_FG);

    // Moon phase + tithi + elongation (centre)
    widgets::moonPhase(tft, cx, 72, 12, s.tithi, s.shukla);
    centerStr(tft, tithiName(s.tithi, s.shukla), cx, 96, 4, COL_FG);
    int elong = (int)norm360(s.moonLon - s.sunLon);
    snprintf(buf, sizeof(buf), "(%d deg)", elong);
    centerStr(tft, buf, cx, 114, 2, COL_DIM);

    // running muhurta name
    int rating = muhurtaRating(s.vedic.muhurtaIndex);
    uint16_t mc = (rating > 0) ? COL_GOOD : (rating < 0 ? COL_BAD : COL_ACCENT);
    centerStr(tft, muhurtaName(s.vedic.muhurtaIndex), cx, 130, 4, mc);

    // side discs: Moon rashi (left), Karana (right)
    tft.fillCircle(54, cy, 28, 0x10A2);
    tft.drawCircle(54, cy, 28, COL_DIM);
    widgets::moonPhase(tft, 54, cy - 4, 9, s.tithi, s.shukla);
    centerStr(tft, rashiName(rashiOf(s.moonLon)), 54, cy + 36, 2, COL_FG);
    centerStr(tft, "Chandra", 54, cy + 52, 1, COL_DIM);

    tft.fillCircle(W - 54, cy, 28, 0x10A2);
    tft.drawCircle(W - 54, cy, 28, COL_DIM);
    tft.drawCircle(W - 54, cy, 12, COL_ACCENT);
    centerStr(tft, karanaName(s.karana), W - 54, cy + 36, 2, COL_FG);
    centerStr(tft, "Karana", W - 54, cy + 52, 1, COL_DIM);

    // big Vedic time + labels
    drawVedicTime(tft, s, cx, cosmic);
    centerStr(tft, "Muhurt    Kala    Kashta", cx, 186, 2, COL_DIM);

    // masa | paksha | tithi + samvat
    snprintf(buf, sizeof(buf), "%s | %s Paksha | %s",
             masaName(s.masa), pakshaName(s.shukla), tithiName(s.tithi, s.shukla));
    centerStr(tft, buf, cx, 206, 2, COL_FG);
    snprintf(buf, sizeof(buf), "VS %d", s.vsYear);
    centerStr(tft, buf, cx, 224, 2, COL_ACCENT);

    // corners: date (TR), weekday (BL), location (BR)
    snprintf(buf, sizeof(buf), "%d %s %d", s.day, kMon[(s.month - 1) % 12], s.year);
    tft.setTextColor(COL_FG); tft.setTextFont(2);
    tft.setTextDatum(TR_DATUM); tft.drawString(buf, W - 4, 2);
    tft.setTextColor(COL_DIM);
    tft.setTextDatum(BL_DATUM); tft.drawString(varaName(s.vara), 4, H - 2);
    tft.setTextDatum(BR_DATUM); tft.drawString(cfg.active().name, W - 4, H - 2);

    drawCornerClock(tft, s, cfg, cosmic);
}
