#include "src/faces/mandala_face.h"
#include "src/ui/widgets.h"
#include "src/ui/cosmic.h"
#include "src/astro/names.h"
#include "src/astro/calendar.h"
#include "src/astro/muhurta.h"
#include <stdio.h>
#include <string.h>

// Find the next notable window today and how long until/within it.
struct NextInfo { const char* label; int minutes; bool inside; };

static NextInfo nextWindow(const PanchangSnapshot& s) {
    double now = s.hour + s.minute / 60.0 + s.second / 3600.0;
    struct W { const char* name; DayWindow w; };
    W ws[] = {
        { "Brahma",   brahmaMuhurta(s.sunriseHr) },
        { "Abhijit",  abhijit(s.solarNoonHr) },
        { "RahuKaal", rahuKaal(s.weekday, s.sunriseHr, s.sunsetHr) },
    };
    for (auto& e : ws) {
        if (now >= e.w.startHr && now < e.w.endHr)
            return { e.name, (int)((e.w.endHr - now) * 60), true };
    }
    NextInfo best = { "-", 100000, false };
    for (auto& e : ws) {
        if (e.w.startHr > now) {
            int m = (int)((e.w.startHr - now) * 60);
            if (m < best.minutes) best = { e.name, m, false };
        }
    }
    if (best.minutes == 100000) return { "-", 0, false };
    return best;
}

// Live time region (redrawn every second). Landscape 320x240.
static void drawTime(TFT_eSPI& tft, const PanchangSnapshot& s, const Settings& cfg, int W, bool cosmic) {
    char buf[48];
    int hh = s.hour;
    const char* ampm = "";
    if (!cfg.h24) { ampm = (hh >= 12) ? "PM" : "AM"; hh %= 12; if (hh == 0) hh = 12; }

    cosmic::clear(tft, 0, 26, W, 56, cosmic);
    snprintf(buf, sizeof(buf), "%02d:%02d", hh, s.minute);
    tft.setTextColor(COL_FG);                 // transparent (cosmic shows through)
    tft.setTextDatum(TL_DATUM);
    tft.setTextFont(7);
    tft.drawString(buf, 8, 28);
    tft.setTextFont(4);
    snprintf(buf, sizeof(buf), ":%02d %s", s.second, ampm);
    tft.drawString(buf, 150, 50);

    cosmic::clear(tft, 0, 86, 230, 18, cosmic);
    snprintf(buf, sizeof(buf), "Ghati %02d:%02d:%02d", s.vedic.ghati, s.vedic.pala, s.vedic.vipala);
    tft.setTextColor(COL_ACCENT);
    tft.setTextFont(2);
    tft.drawString(buf, 8, 88);
}

void MandalaFace::draw(TFT_eSPI& tft, const PanchangSnapshot& s,
                       const Settings& cfg, int infoCard, bool full) {
    const int W = tft.width();   // 320 landscape
    const int H = tft.height();  // 240
    const bool cosmic = (cfg.cosmicBg & 2) != 0;

    if (!full) { drawTime(tft, s, cfg, W, cosmic); return; }

    if (cosmic) cosmic::background(tft); else tft.fillScreen(COL_BG);
    char buf[96];
    tft.setTextDatum(TL_DATUM);

    // top: date (left) + Vikram Samvat (right)
    snprintf(buf, sizeof(buf), "%04d-%02d-%02d %s", s.year, s.month, s.day, varaName(s.vara));
    tft.setTextColor(COL_DIM);
    tft.setTextFont(2);
    tft.drawString(buf, 6, 6);
    snprintf(buf, sizeof(buf), "VS %d", s.vsYear);
    tft.setTextColor(COL_ACCENT);
    tft.setTextDatum(TR_DATUM);
    tft.drawString(buf, W - 6, 6);
    tft.setTextDatum(TL_DATUM);

    drawTime(tft, s, cfg, W, cosmic);

    // current muhurta (colored) + next window
    int rating = muhurtaRating(s.vedic.muhurtaIndex);
    uint16_t mc = (rating > 0) ? COL_GOOD : (rating < 0 ? COL_BAD : COL_NEUTRAL);
    tft.setTextFont(2);
    snprintf(buf, sizeof(buf), "Muhurta: %s", muhurtaName(s.vedic.muhurtaIndex));
    tft.setTextColor(mc);
    tft.drawString(buf, 8, 110);

    NextInfo ni = nextWindow(s);
    if (ni.inside) snprintf(buf, sizeof(buf), "In %s, %dm left", ni.label, ni.minutes);
    else           snprintf(buf, sizeof(buf), "Next: %s in %dm", ni.label, ni.minutes);
    tft.setTextColor(COL_DIM);
    tft.drawString(buf, 8, 128);

    // paksha + tithi (emphasis)
    snprintf(buf, sizeof(buf), "%s %s", pakshaName(s.shukla), tithiName(s.tithi, s.shukla));
    tft.setTextColor(COL_FG);
    tft.setTextFont(4);
    tft.drawString(buf, 8, 150);

    // nakshatra
    tft.setTextFont(2);
    snprintf(buf, sizeof(buf), "Nak: %s", nakshatraName(s.nakshatra));
    tft.setTextColor(COL_FG);
    tft.drawString(buf, 8, 178);

    // rotating info card
    switch (infoCard % 3) {
        case 0:  snprintf(buf, sizeof(buf), "Yoga: %s   Karana: %s", yogaName(s.yoga), karanaName(s.karana)); break;
        case 1:  snprintf(buf, sizeof(buf), "Masa: %s  Ritu: %s", masaName(s.masa), rituName(s.ritu)); break;
        default: snprintf(buf, sizeof(buf), "Ayana: %s", s.uttarayana ? "Uttarayana" : "Dakshinayana"); break;
    }
    tft.setTextColor(COL_DIM);
    tft.drawString(buf, 8, 198);

    // sunrise / sunset
    int srH = (int)s.sunriseHr, srM = (int)((s.sunriseHr - srH) * 60);
    int ssH = (int)s.sunsetHr,  ssM = (int)((s.sunsetHr - ssH) * 60);
    snprintf(buf, sizeof(buf), "Rise %02d:%02d   Set %02d:%02d", srH, srM, ssH, ssM);
    tft.setTextColor(COL_NEUTRAL);
    tft.drawString(buf, 8, 218);

    // right column: moon glyph, sun arc, festival badge
    widgets::moonPhase(tft, W - 38, 44, 16, s.tithi, s.shukla);

    double now = s.hour + s.minute / 60.0;
    widgets::sunArc(tft, W - 60, 150, 42, s.sunriseHr, s.sunsetHr, now);

    const char* fest = nullptr;
    if (s.flags.mahaShivratri) fest = "Shivratri";
    else if (s.flags.ekadashi) fest = "Ekadashi";
    else if (s.flags.purnima)  fest = "Purnima";
    else if (s.flags.amavasya) fest = "Amavasya";
    else if (s.flags.pradosh)  fest = "Pradosh";
    else if (s.flags.sankranti) fest = "Sankranti";
    if (fest) widgets::badge(tft, W - 130, 214, fest, COL_ACCENT);
    (void)H;
}
