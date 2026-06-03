#pragma once
#include <TFT_eSPI.h>

// Procedural "cosmic" starfield background. Star positions are deterministic
// (fixed-seed xorshift) so patch() reproduces exactly the same stars inside a
// sub-rectangle — letting the live clock erase its text without leaving holes.
namespace cosmic {
void background(TFT_eSPI& tft);                      // full-screen starfield
void patch(TFT_eSPI& tft, int x, int y, int w, int h); // redraw bg in a region
void splash(TFT_eSPI& tft);                          // richer static cosmic (stars + nebula)

// Clear helper: cosmic patch when enabled, else solid background fill.
void clear(TFT_eSPI& tft, int x, int y, int w, int h, bool cosmicOn);
}
