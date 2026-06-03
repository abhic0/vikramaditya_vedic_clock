#include "src/astro/muhurta.h"

// Day measured sunrise->next sunrise (24h) divided into 60 ghati of 0.4h each;
// 1 ghati = 60 pala, 1 pala = 60 vipala; 1 muhurta = 2 ghati = 0.8h.
VedicTime vedicClock(double nowHr, double sunriseHr) {
    double elapsed = nowHr - sunriseHr;
    if (elapsed < 0) elapsed += 24.0;

    double ghatiF = elapsed / 0.4;
    int gh = (int)ghatiF;
    double palaF = (ghatiF - gh) * 60.0;
    int pa = (int)palaF;
    int vi = (int)((palaF - pa) * 60.0);

    VedicTime v;
    v.ghati = gh;
    v.pala = pa;
    v.vipala = vi;
    v.muhurtaIndex = (int)(elapsed / 0.8);
    if (v.muhurtaIndex > 29) v.muhurtaIndex = 29;
    return v;
}

VedicHMS muhurtaKalaKashtha(double nowHr, double sunriseHr) {
    double elapsed = nowHr - sunriseHr;
    if (elapsed < 0) elapsed += 24.0;

    const double muLen = 24.0 / 30.0;     // 0.8 h
    const double kalaLen = muLen / 30.0;  // 1.6 min
    const double kashLen = kalaLen / 30.0;// 3.2 s

    int mu = (int)(elapsed / muLen);
    double rem = elapsed - mu * muLen;
    int kala = (int)(rem / kalaLen);
    double rem2 = rem - kala * kalaLen;
    int kash = (int)(rem2 / kashLen);

    if (mu > 29) mu = 29;
    if (kala > 29) kala = 29;
    if (kash > 29) kash = 29;
    return { mu, kala, kash };
}

DayWindow abhijit(double solarNoonHr) {
    return { solarNoonHr - 0.4, solarNoonHr + 0.4 };
}

DayWindow brahmaMuhurta(double sunriseHr) {
    return { sunriseHr - 1.6, sunriseHr - 0.8 };
}

// Daytime split into 8 equal parts; tables give the 1-based slot per weekday.
static DayWindow slotWindow(int slot1based, double sr, double ss) {
    double part = (ss - sr) / 8.0;
    double start = sr + (slot1based - 1) * part;
    return { start, start + part };
}

DayWindow rahuKaal(int weekday, double sr, double ss) {
    static const int slot[7] = {8, 2, 7, 5, 6, 4, 3}; // Sun..Sat
    return slotWindow(slot[weekday % 7], sr, ss);
}

DayWindow yamaganda(int weekday, double sr, double ss) {
    static const int slot[7] = {5, 4, 3, 2, 1, 7, 6};
    return slotWindow(slot[weekday % 7], sr, ss);
}

DayWindow gulika(int weekday, double sr, double ss) {
    static const int slot[7] = {7, 6, 5, 4, 3, 2, 1};
    return slotWindow(slot[weekday % 7], sr, ss);
}

static const char* kMuhurta[30] = {
    "Rudra", "Ahi", "Mitra", "Pitri", "Vasu", "Vara", "Vishvedeva", "Vidhi",
    "Satamukhi", "Puruhuta", "Vahini", "Naktanakara", "Varuna", "Aryaman", "Bhaga",
    "Girisha", "Ajapada", "Ahirbudhnya", "Pushya", "Ashvini", "Yama", "Agni",
    "Vidhatri", "Kanda", "Aditi", "Jiva", "Vishnu", "Dyumadgadyuti", "Brahma", "Samudra"
};

const char* muhurtaName(int index) {
    if (index < 0 || index > 29) return "-";
    return kMuhurta[index];
}

// +1 auspicious, -1 inauspicious, 0 neutral (common day-muhurta classification).
int muhurtaRating(int index) {
    switch (index) {
        case 2: case 4: case 5: case 6: case 7: case 13: case 14:
        case 28:  // Brahma (night) — spiritually auspicious
            return 1;
        case 0: case 1: case 3:
            return -1;
        default:
            return 0;
    }
}

bool muhurtaAuspicious(int index) {
    return muhurtaRating(index) > 0;
}
