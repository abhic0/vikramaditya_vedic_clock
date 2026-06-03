#pragma once

// Wraps NTP sync + POSIX timezone/DST handling for the ESP32.
class TimeKeeper {
public:
    // Configure SNTP and the active POSIX TZ string (e.g. "PST8PDT,M3.2.0,M11.1.0").
    void begin(const char* tz);

    // Re-apply a (possibly changed) TZ string and restart sync.
    void setTz(const char* tz);

    // True once a real time has been obtained (year >= 2021).
    bool synced() const;

    // Current UTC epoch seconds.
    long long nowUTC() const;

    // Current local UTC offset in hours, including DST (from tm_gmtoff).
    double tzOffsetHours() const;

    // Force a fresh NTP query using the stored TZ.
    void resync();

private:
    char tz_[48] = "UTC0";
};
