#pragma once

// The five-limb values derived purely from Sun and Moon longitudes.
struct Limbs {
    int  tithi;       // 1..15 within the paksha
    bool shukla;      // true = waxing half
    int  nakshatra;   // 1..27
    int  yoga;        // 1..27
    int  karana;      // 0..10 (approximate rotation index)
};

Limbs limbsFromLongitudes(double sunLon, double moonLon);

// Vara is simply the weekday at sunrise (0=Sunday). Provided for symmetry.
int varaFromWeekday(int gregWeekday);
