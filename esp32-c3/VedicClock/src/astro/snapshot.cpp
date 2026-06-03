#include "src/astro/snapshot.h"
#include "src/astro/julian.h"
#include "src/astro/sun.h"
#include "src/astro/moon.h"
#include "src/astro/sunrise.h"
#include "src/astro/panchang.h"
#include "src/astro/muhurta.h"
#include "src/astro/calendar.h"
#include "src/astro/festivals.h"
#include "src/astro/names.h"
#include "src/astro/angles.h"
#include <cstdio>

// Portable civil-time-from-epoch (Howard Hinnant's algorithm) so this compiles
// identically on the host and the ESP32 without relying on gmtime_r/gmtime_s.
static void civilFromEpoch(long long t, int& Y, int& Mo, int& D,
                           int& h, int& mi, int& s, int& wday) {
    long long days = t / 86400;
    long long secs = t % 86400;
    if (secs < 0) { secs += 86400; days -= 1; }
    h  = (int)(secs / 3600);
    mi = (int)((secs % 3600) / 60);
    s  = (int)(secs % 60);
    wday = (int)(((days % 7) + 4 + 7) % 7); // 1970-01-01 was Thursday (=4)

    long long z = days + 719468;
    long long era = (z >= 0 ? z : z - 146096) / 146097;
    unsigned doe = (unsigned)(z - era * 146097);
    unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    long long y = (long long)yoe + era * 400;
    unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    unsigned mp = (5 * doy + 2) / 153;
    unsigned d = doy - (153 * mp + 2) / 5 + 1;
    unsigned m = mp < 10 ? mp + 3 : mp - 9;
    Y = (int)(y + (m <= 2));
    Mo = (int)m;
    D = (int)d;
}

PanchangSnapshot buildSnapshot(long long utcEpoch, double tzOffsetHr, GeoLoc loc) {
    PanchangSnapshot s{};

    // Celestial positions at the UTC instant.
    int uy, umo, ud, uh, umi, us, uwd;
    civilFromEpoch(utcEpoch, uy, umo, ud, uh, umi, us, uwd);
    double T = jdCenturiesT(julianDay(uy, umo, ud, uh, umi, us));
    s.sunLon  = sunApparentLongitude(T);
    s.moonLon = moonLongitude(T);

    Limbs L = limbsFromLongitudes(s.sunLon, s.moonLon);
    s.tithi = L.tithi; s.shukla = L.shukla;
    s.nakshatra = L.nakshatra; s.yoga = L.yoga; s.karana = L.karana;

    // Local civil time for the date, weekday and Vedic clock.
    long long localEpoch = utcEpoch + (long long)(tzOffsetHr * 3600.0);
    int ly, lmo, ld, lh, lmi, ls, lwd;
    civilFromEpoch(localEpoch, ly, lmo, ld, lh, lmi, ls, lwd);
    s.year = ly; s.month = lmo; s.day = ld;
    s.hour = lh; s.minute = lmi; s.second = ls;
    s.weekday = lwd; s.vara = lwd;

    // Solar event times converted to local hours.
    SunTimes st = sunTimesUTC(ly, lmo, ld, loc.latDeg, loc.lonDeg);
    auto wrap = [](double hr) { while (hr < 0) hr += 24.0; while (hr >= 24.0) hr -= 24.0; return hr; };
    s.sunriseHr   = wrap(st.riseHrUTC + tzOffsetHr);
    s.sunsetHr    = wrap(st.setHrUTC  + tzOffsetHr);
    s.solarNoonHr = wrap(st.noonHrUTC + tzOffsetHr);
    s.polar = st.polar;

    double nowHr = lh + lmi / 60.0 + ls / 3600.0;
    s.vedic = vedicClock(nowHr, s.sunriseHr);

    // Calendar.
    s.vsYear = vikramSamvatYear(ly, lmo, ld);
    s.masa = masaFromSun(s.sunLon);
    s.ritu = rituFromMasa(s.masa);
    s.uttarayana = isUttarayana(s.sunLon);

    // Festival flags; sankranti = solar sign changed since 24h earlier.
    s.flags = festivalFlags(s.tithi, s.shukla, s.masa);
    double prevSunLon = sunApparentLongitude(jdCenturiesT(julianDay(uy, umo, ud, uh, umi, us) - 1.0));
    s.flags.sankranti = ((int)(norm360(s.sunLon) / 30.0) != (int)(norm360(prevSunLon) / 30.0));

    return s;
}

void sankalpaString(const PanchangSnapshot& s, char* buf, int len) {
    snprintf(buf, len, "VS %d %s %s %s %s %s %s %s",
             s.vsYear,
             s.uttarayana ? "Uttarayana" : "Dakshinayana",
             rituName(s.ritu),
             masaName(s.masa),
             pakshaName(s.shukla),
             tithiName(s.tithi, s.shukla),
             varaName(s.vara),
             nakshatraName(s.nakshatra));
}
