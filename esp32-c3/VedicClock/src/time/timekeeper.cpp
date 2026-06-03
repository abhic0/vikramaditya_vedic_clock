#include "src/time/timekeeper.h"
#include <Arduino.h>
#include <time.h>
#include <string.h>

void TimeKeeper::begin(const char* tz) {
    strncpy(tz_, tz, sizeof(tz_) - 1);
    tz_[sizeof(tz_) - 1] = '\0';
    // Two NTP pools for resilience; TZ applied so localtime() honours DST.
    configTzTime(tz_, "pool.ntp.org", "time.nist.gov", "time.google.com");
}

void TimeKeeper::setTz(const char* tz) {
    begin(tz);
}

bool TimeKeeper::synced() const {
    return time(nullptr) > 1609459200LL; // 2021-01-01
}

long long TimeKeeper::nowUTC() const {
    return (long long)time(nullptr);
}

double TimeKeeper::tzOffsetHours() const {
    // Portable UTC-offset (incl. DST) without relying on struct tm::tm_gmtoff,
    // which some ESP32 toolchains don't expose. Take the UTC calendar fields,
    // reinterpret them as LOCAL time via mktime, and compare to the real epoch.
    time_t now = time(nullptr);
    struct tm gm;
    gmtime_r(&now, &gm);
    gm.tm_isdst = -1;                 // let mktime resolve DST for this date
    time_t utcAsLocal = mktime(&gm);
    return difftime(now, utcAsLocal) / 3600.0; // e.g. PDT -> -7, IST -> +5.5
}

void TimeKeeper::resync() {
    configTzTime(tz_, "pool.ntp.org", "time.nist.gov", "time.google.com");
}
