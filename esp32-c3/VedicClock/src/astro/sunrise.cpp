#include "src/astro/sunrise.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static int dayOfYear(int y, int m, int d) {
    static const int cum[] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
    int doy = cum[m - 1] + d;
    bool leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    if (leap && m > 2) doy += 1;
    return doy;
}

SunTimes sunTimesUTC(int y, int m, int d, double latDeg, double lonDeg) {
    const double lat = latDeg * M_PI / 180.0;
    const int doy = dayOfYear(y, m, d);

    // Fractional year (radians), evaluated at local solar noon.
    double gamma = 2.0 * M_PI / 365.0 * (doy - 1);

    double eqtime = 229.18 * (0.000075
                    + 0.001868 * cos(gamma)
                    - 0.032077 * sin(gamma)
                    - 0.014615 * cos(2 * gamma)
                    - 0.040849 * sin(2 * gamma));

    double decl = 0.006918
                - 0.399912 * cos(gamma)
                + 0.070257 * sin(gamma)
                - 0.006758 * cos(2 * gamma)
                + 0.000907 * sin(2 * gamma)
                - 0.002697 * cos(3 * gamma)
                + 0.001480 * sin(3 * gamma);

    SunTimes st;
    st.polar = false;
    st.noonHrUTC = (720.0 - 4.0 * lonDeg - eqtime) / 60.0;

    double cosH = cos(90.833 * M_PI / 180.0) / (cos(lat) * cos(decl)) - tan(lat) * tan(decl);

    if (cosH > 1.0) {            // sun never rises (polar night)
        st.polar = true;
        st.riseHrUTC = st.noonHrUTC;
        st.setHrUTC  = st.noonHrUTC;
        return st;
    }
    if (cosH < -1.0) {           // sun never sets (polar day)
        st.polar = true;
        st.riseHrUTC = st.noonHrUTC - 12.0;
        st.setHrUTC  = st.noonHrUTC + 12.0;
        return st;
    }

    double ha = acos(cosH) * 180.0 / M_PI;   // degrees
    st.riseHrUTC = (720.0 - 4.0 * (lonDeg + ha) - eqtime) / 60.0;
    st.setHrUTC  = (720.0 - 4.0 * (lonDeg - ha) - eqtime) / 60.0;
    return st;
}
