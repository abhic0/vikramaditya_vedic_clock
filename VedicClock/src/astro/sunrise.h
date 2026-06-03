#pragma once

// Sunrise / sunset / solar-noon in UTC decimal hours, NOAA algorithm.
// lonDeg is east-positive. polar=true when the sun does not rise/set.
struct SunTimes {
    double riseHrUTC;
    double setHrUTC;
    double noonHrUTC;
    bool   polar;
};

SunTimes sunTimesUTC(int y, int m, int d, double latDeg, double lonDeg);
