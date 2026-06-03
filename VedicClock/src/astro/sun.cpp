#include "src/astro/sun.h"
#include "src/astro/angles.h"

double sunApparentLongitude(double T) {
    double L0 = norm360(280.46646 + 36000.76983 * T + 0.0003032 * T * T);
    double M  = norm360(357.52911 + 35999.05029 * T - 0.0001537 * T * T);
    double Mr = deg2rad(M);
    double C  = (1.914602 - 0.004817 * T - 0.000014 * T * T) * sin(Mr)
              + (0.019993 - 0.000101 * T) * sin(2 * Mr)
              + 0.000289 * sin(3 * Mr);
    double trueLon = L0 + C;
    double omega = 125.04 - 1934.136 * T;
    return norm360(trueLon - 0.00569 - 0.00478 * sin(deg2rad(omega)));
}
