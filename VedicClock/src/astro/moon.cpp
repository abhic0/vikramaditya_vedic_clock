#include "src/astro/moon.h"
#include "src/astro/angles.h"

// Truncated lunar longitude: the largest periodic terms of Meeus table 47.A.
double moonLongitude(double T) {
    double Lp = norm360(218.3164477 + 481267.88123421 * T - 0.0015786 * T * T);
    double D  = norm360(297.8501921 + 445267.1114034 * T - 0.0018819 * T * T);
    double M  = norm360(357.5291092 + 35999.0502909 * T);
    double Mp = norm360(134.9633964 + 477198.8675055 * T + 0.0087414 * T * T);
    double F  = norm360(93.2720950  + 483202.0175233 * T);

    auto S = [](double aDeg) { return sin(deg2rad(aDeg)); };

    double dL = 6.288774 * S(Mp)
              + 1.274027 * S(2 * D - Mp)
              + 0.658314 * S(2 * D)
              + 0.213618 * S(2 * Mp)
              - 0.185116 * S(M)
              - 0.114332 * S(2 * F)
              + 0.058793 * S(2 * D - 2 * Mp)
              + 0.057066 * S(2 * D - M - Mp)
              + 0.053322 * S(2 * D + Mp)
              + 0.045758 * S(2 * D - M)
              - 0.040923 * S(M - Mp)
              - 0.034720 * S(D)
              - 0.030383 * S(M + Mp)
              + 0.015327 * S(2 * D - 2 * F)
              - 0.012528 * S(Mp + 2 * F)
              + 0.010980 * S(Mp - 2 * F)
              + 0.010675 * S(4 * D - Mp)
              + 0.010034 * S(3 * Mp);

    return norm360(Lp + dL);
}
