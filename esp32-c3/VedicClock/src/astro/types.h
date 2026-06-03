#pragma once

// East-positive longitude (Abbotsford lon = -122.3045). tz is a POSIX TZ string.
struct GeoLoc {
    double latDeg;
    double lonDeg;
    const char* name;   // short label e.g. "Abbotsford"
    const char* tz;     // POSIX TZ e.g. "PST8PDT,M3.2.0,M11.1.0"
};

// Elapsed Vedic time since local sunrise.
struct VedicTime {
    int ghati;          // 0..59
    int pala;           // 0..59
    int vipala;         // 0..59
    int muhurtaIndex;   // 0..29
};

// Festival / vrat flags for the current day.
struct Flags {
    bool ekadashi;
    bool pradosh;
    bool purnima;
    bool amavasya;
    bool mahaShivratri;
    bool sankranti;
};

// Everything the UI needs for one moment, computed offline.
struct PanchangSnapshot {
    // raw celestial longitudes (degrees)
    double sunLon;
    double moonLon;

    // five limbs
    int  tithi;        // 1..15 within the paksha
    bool shukla;       // true = waxing (Shukla), false = waning (Krishna)
    int  nakshatra;    // 1..27
    int  yoga;         // 1..27
    int  karana;       // 0..10 (approximate rotation index)
    int  vara;         // 0=Sunday .. 6=Saturday (at sunrise)

    // solar event times, LOCAL decimal hours
    double sunriseHr;
    double sunsetHr;
    double solarNoonHr;
    bool   polar;      // true if sun does not rise/set on this date

    // calendar
    int  vsYear;       // Vikram Samvat year
    int  masa;         // 0..11 lunar month (approximate)
    int  ritu;         // 0..5 season
    bool uttarayana;   // sun's ayana

    // vedic clock
    VedicTime vedic;

    // civil local time
    int year, month, day, hour, minute, second;
    int weekday;       // 0=Sunday

    // festival flags
    Flags flags;
};
