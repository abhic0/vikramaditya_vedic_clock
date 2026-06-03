#include "src/ui/cosmic.h"
#include "src/ui/widgets.h"   // COL_BG

#define SPACE_COL   0x0000    // deep space (black)
#define NEBULA_BG   0x0841    // very dark blue-grey
#define NSTARS      200

// Draw the deterministic star list, but only pixels inside [rx,rw)x[ry,rh).
static void stars(TFT_eSPI& tft, int rx, int ry, int rw, int rh) {
    const int W = tft.width(), H = tft.height();
    uint32_t s = 2463534242u;                 // fixed seed -> identical every call
    for (int i = 0; i < NSTARS; ++i) {
        s ^= s << 13; s ^= s >> 17; s ^= s << 5; int x = s % W;
        s ^= s << 13; s ^= s >> 17; s ^= s << 5; int y = s % H;
        s ^= s << 13; s ^= s >> 17; s ^= s << 5; int t = s % 12;
        if (x < rx || x >= rx + rw || y < ry || y >= ry + rh) continue;
        uint16_t c = (t < 7) ? 0x39C7 : (t < 10 ? 0xFFFF : 0xAEDC); // dim / white / pale-blue
        tft.drawPixel(x, y, c);
        if (t == 11) { // a few brighter stars with tiny cross
            tft.drawPixel(x + 1, y, c); tft.drawPixel(x - 1, y, c);
            tft.drawPixel(x, y + 1, c); tft.drawPixel(x, y - 1, c);
        }
    }
}

void cosmic::background(TFT_eSPI& tft) {
    tft.fillScreen(SPACE_COL);
    stars(tft, 0, 0, tft.width(), tft.height());
}

void cosmic::patch(TFT_eSPI& tft, int x, int y, int w, int h) {
    tft.fillRect(x, y, w, h, SPACE_COL);
    stars(tft, x, y, w, h);
}

void cosmic::clear(TFT_eSPI& tft, int x, int y, int w, int h, bool cosmicOn) {
    if (cosmicOn) patch(tft, x, y, w, h);
    else          tft.fillRect(x, y, w, h, COL_BG);
}

void cosmic::splash(TFT_eSPI& tft) {
    const int W = tft.width(), H = tft.height();
    tft.fillScreen(SPACE_COL);
    // faint nebula glow (concentric rings, dark red -> orange) off to one side
    int gx = (W * 62) / 100, gy = (H * 46) / 100;
    const uint16_t glow[6] = {0x1800, 0x2000, 0x3060, 0x48A0, 0x6100, 0x8200};
    for (int k = 5; k >= 0; --k) {
        tft.drawCircle(gx, gy, 18 + k * 10, glow[k]);
        tft.drawCircle(gx, gy, 18 + k * 10 + 1, glow[k]);
    }
    stars(tft, 0, 0, W, H);
}
