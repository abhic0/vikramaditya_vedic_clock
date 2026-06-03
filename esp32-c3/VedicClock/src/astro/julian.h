#pragma once

// Convert a UTC calendar date/time to Julian Day (Meeus, Gregorian calendar).
double julianDay(int y, int m, int d, int hh, int mm, int ss);

// Julian centuries since J2000.0.
double jdCenturiesT(double jd);
