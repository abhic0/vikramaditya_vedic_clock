#pragma once
#include <TFT_eSPI.h>

// Shared colors.
#define COL_BG      TFT_BLACK
#define COL_FG      TFT_WHITE
#define COL_ACCENT  0xFD20   // saffron/orange
#define COL_GOOD    0x07E0   // green
#define COL_BAD     0xF800   // red
#define COL_NEUTRAL 0xFFE0   // yellow
#define COL_DIM     0x7BEF   // grey

namespace widgets {

// Title bar with saffron underline.
void header(TFT_eSPI& tft, const char* title);

// Vertical list menu; draws up to `visible` rows starting at `top`.
void listMenu(TFT_eSPI& tft, const char* const* items, int count,
              int selected, int top, int visible);

// Word-wrapped scrollable text body starting at pixel y; firstLine scrolls.
void scrollText(TFT_eSPI& tft, const char* text, int x, int y, int w, int firstLine);

// Sun position along a sunrise->sunset arc.
void sunArc(TFT_eSPI& tft, int cx, int cy, int r,
            double sunriseHr, double sunsetHr, double nowHr);

// Simple moon-phase disc from tithi (1..15) and paksha.
void moonPhase(TFT_eSPI& tft, int cx, int cy, int r, int tithi, bool shukla);

// Rounded badge with text in the given color.
void badge(TFT_eSPI& tft, int x, int y, const char* text, uint16_t color);

} // namespace widgets
