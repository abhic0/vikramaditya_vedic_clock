#pragma once
#include "src/astro/types.h"

// A clock window expressed in LOCAL decimal hours.
struct DayWindow {
    double startHr;
    double endHr;
};

// Elapsed Vedic time since local sunrise (handles wrap past midnight).
VedicTime vedicClock(double nowHr, double sunriseHr);

// Ujjain-style Vedic time: the day (sunrise->sunrise) split 30:30:30 into
// muhurta : kala : kashtha (each 0..29). 1 muhurta = 48 min, 1 kala = 1.6 min,
// 1 kashtha = 3.2 s.
struct VedicHMS { int muhurta; int kala; int kashtha; };
VedicHMS muhurtaKalaKashtha(double nowHr, double sunriseHr);

// Auspicious window ~48 min centered on solar noon.
DayWindow abhijit(double solarNoonHr);

// Best spiritual window: sunrise-1.6h .. sunrise-0.8h.
DayWindow brahmaMuhurta(double sunriseHr);

// Inauspicious daytime eighths, indexed by weekday (0=Sunday).
DayWindow rahuKaal(int weekday, double sunriseHr, double sunsetHr);
DayWindow yamaganda(int weekday, double sunriseHr, double sunsetHr);
DayWindow gulika(int weekday, double sunriseHr, double sunsetHr);

const char* muhurtaName(int index);   // 0..29
int  muhurtaRating(int index);         // -1 inauspicious, 0 neutral, +1 auspicious
bool muhurtaAuspicious(int index);     // rating > 0
