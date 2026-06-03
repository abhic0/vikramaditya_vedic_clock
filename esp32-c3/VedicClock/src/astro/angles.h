#pragma once
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Normalize an angle in degrees to [0, 360).
inline double norm360(double x) {
    x = fmod(x, 360.0);
    return (x < 0) ? x + 360.0 : x;
}

inline double deg2rad(double d) { return d * M_PI / 180.0; }
inline double rad2deg(double r) { return r * 180.0 / M_PI; }
