#include "src/ui/widgets.h"
#include <string.h>
#include <math.h>

namespace widgets {

void header(TFT_eSPI& tft, const char* title) {
    tft.fillRect(0, 0, tft.width(), 26, COL_BG);
    tft.setTextColor(COL_ACCENT, COL_BG);
    tft.setTextDatum(TL_DATUM);
    tft.setTextFont(2);
    tft.drawString(title, 6, 5);
    tft.drawFastHLine(0, 25, tft.width(), COL_ACCENT);
}

void listMenu(TFT_eSPI& tft, const char* const* items, int count,
              int selected, int top, int visible) {
    const int rowH = 26;
    int y = 32;
    for (int i = 0; i < visible && (top + i) < count; ++i) {
        int idx = top + i;
        bool sel = (idx == selected);
        tft.fillRect(0, y, tft.width(), rowH, sel ? COL_ACCENT : COL_BG);
        tft.setTextColor(sel ? COL_BG : COL_FG, sel ? COL_ACCENT : COL_BG);
        tft.setTextFont(2);
        tft.setTextDatum(TL_DATUM);
        tft.drawString(items[idx], 10, y + 5);
        y += rowH;
    }
}

void scrollText(TFT_eSPI& tft, const char* text, int x, int y, int w, int firstLine) {
    tft.setTextFont(2);
    tft.setTextColor(COL_FG, COL_BG);
    tft.setTextDatum(TL_DATUM);

    const int charW = 8;           // approx for font 2
    const int maxChars = (w / charW) > 4 ? (w / charW) : 4;
    const int lineH = 18;

    char line[64];
    int li = 0;          // index within current line
    int lineNo = 0;
    int drawY = y;
    int n = (int)strlen(text);
    int wordStart = 0;

    auto flush = [&](int upto) {
        int len = upto - wordStart;
        if (len <= 0) return;
        if (li + len >= maxChars) {       // wrap
            line[li] = '\0';
            if (lineNo >= firstLine) { tft.drawString(line, x, drawY); drawY += lineH; }
            lineNo++; li = 0;
        }
        for (int k = wordStart; k < upto && li < (int)sizeof(line) - 1; ++k) line[li++] = text[k];
        wordStart = upto;
    };

    for (int i = 0; i <= n; ++i) {
        if (i == n || text[i] == ' ' || text[i] == '\n') {
            flush(i);
            if (i < n && text[i] == ' ' && li < (int)sizeof(line) - 1) line[li++] = ' ';
            wordStart = i + 1;
            if (i < n && text[i] == '\n') {
                line[li] = '\0';
                if (lineNo >= firstLine) { tft.drawString(line, x, drawY); drawY += lineH; }
                lineNo++; li = 0;
            }
        }
        if (drawY > tft.height() - lineH) break;
    }
    if (li > 0 && lineNo >= firstLine) { line[li] = '\0'; tft.drawString(line, x, drawY); }
}

void sunArc(TFT_eSPI& tft, int cx, int cy, int r,
            double sunriseHr, double sunsetHr, double nowHr) {
    // Half-circle arc from sunrise (left) to sunset (right).
    for (int a = 180; a <= 360; a += 6) {
        double rad = a * 3.14159265 / 180.0;
        int x = cx + (int)(r * cos(rad));
        int y = cy + (int)(r * sin(rad));
        tft.drawPixel(x, y, COL_DIM);
    }
    double frac = 0.0;
    double daylen = sunsetHr - sunriseHr;
    if (daylen > 0) frac = (nowHr - sunriseHr) / daylen;
    if (frac < 0) frac = 0; if (frac > 1) frac = 1;
    double ang = 180.0 + frac * 180.0;
    double rad = ang * 3.14159265 / 180.0;
    int sx = cx + (int)(r * cos(rad));
    int sy = cy + (int)(r * sin(rad));
    tft.fillCircle(sx, sy, 4, COL_NEUTRAL);
}

void moonPhase(TFT_eSPI& tft, int cx, int cy, int r, int tithi, bool shukla) {
    // Illuminated fraction: ~tithi/15 within the paksha.
    double illum = (double)tithi / 15.0;
    tft.fillCircle(cx, cy, r, COL_DIM);        // dark disc
    int lit = (int)(illum * r);
    uint16_t col = COL_FG;
    if (shukla) {
        // waxing: light grows from one side
        tft.fillRect(cx, cy - r, lit, 2 * r, col);
    } else {
        tft.fillRect(cx - lit, cy - r, lit, 2 * r, col);
    }
    tft.drawCircle(cx, cy, r, COL_FG);
}

void badge(TFT_eSPI& tft, int x, int y, const char* text, uint16_t color) {
    int w = (int)strlen(text) * 8 + 12;
    tft.fillRoundRect(x, y, w, 18, 4, color);
    tft.setTextColor(COL_BG, color);
    tft.setTextFont(2);
    tft.setTextDatum(TL_DATUM);
    tft.drawString(text, x + 6, y + 1);
}

} // namespace widgets
