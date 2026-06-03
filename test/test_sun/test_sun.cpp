#include <unity.h>
#include "src/astro/sun.h"
#include "src/astro/julian.h"

// Sun's apparent longitude at J2000.0 is ~280.4 deg.
void test_sun_j2000() {
    double T = jdCenturiesT(julianDay(2000, 1, 1, 12, 0, 0));
    TEST_ASSERT_DOUBLE_WITHIN(0.15, 280.4, sunApparentLongitude(T));
}

// Around the northward (vernal) equinox the Sun longitude is near 0/360.
void test_sun_equinox() {
    double T = jdCenturiesT(julianDay(2026, 3, 20, 14, 46, 0));
    double lon = sunApparentLongitude(T);
    bool nearZero = (lon < 1.0) || (lon > 359.0);
    TEST_ASSERT_TRUE(nearZero);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_sun_j2000);
    RUN_TEST(test_sun_equinox);
    return UNITY_END();
}
