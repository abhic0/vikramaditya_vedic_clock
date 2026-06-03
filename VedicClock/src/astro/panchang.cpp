#include "src/astro/panchang.h"
#include "src/astro/angles.h"

Limbs limbsFromLongitudes(double sunLon, double moonLon) {
    double elong = norm360(moonLon - sunLon);   // Moon's lead over Sun

    int t = (int)(elong / 12.0);                 // 0..29
    Limbs L;
    L.shukla = (t < 15);
    L.tithi  = (t % 15) + 1;                     // 1..15 within paksha
    L.nakshatra = (int)(norm360(moonLon) / (360.0 / 27.0)) + 1;        // 1..27
    L.yoga      = (int)(norm360(sunLon + moonLon) / (360.0 / 27.0)) + 1; // 1..27
    L.karana    = (int)(elong / 6.0) % 11;       // approximate rotation 0..10
    return L;
}

int varaFromWeekday(int gregWeekday) {
    return gregWeekday;
}
