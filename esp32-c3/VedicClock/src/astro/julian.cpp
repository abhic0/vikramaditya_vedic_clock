#include "src/astro/julian.h"

double julianDay(int y, int m, int d, int hh, int mm, int ss) {
    double day = d + (hh + mm / 60.0 + ss / 3600.0) / 24.0;
    if (m <= 2) { y -= 1; m += 12; }
    int A = y / 100;
    int B = 2 - A + A / 4;
    return (long)(365.25 * (y + 4716)) + (long)(30.6001 * (m + 1)) + day + B - 1524.5;
}

double jdCenturiesT(double jd) {
    return (jd - 2451545.0) / 36525.0;
}
