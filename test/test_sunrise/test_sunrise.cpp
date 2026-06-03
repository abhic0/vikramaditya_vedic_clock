#include <unity.h>
#include "src/astro/sunrise.h"

// Abbotsford, BC on the June solstice. NOAA: sunrise ~05:08, sunset ~21:21 PDT.
// Function returns UTC hours; PDT = UTC-7. Tolerance ~12 min (low-precision).
void test_abbotsford_solstice() {
    SunTimes s = sunTimesUTC(2026, 6, 21, 49.0504, -122.3045);
    TEST_ASSERT_FALSE(s.polar);
    TEST_ASSERT_DOUBLE_WITHIN(0.2, 5.13, s.riseHrUTC - 7.0);
    TEST_ASSERT_DOUBLE_WITHIN(0.2, 21.35, s.setHrUTC - 7.0);
}

// Solar noon should sit between sunrise and sunset.
void test_noon_between() {
    SunTimes s = sunTimesUTC(2026, 6, 21, 49.0504, -122.3045);
    TEST_ASSERT_TRUE(s.noonHrUTC > s.riseHrUTC);
    TEST_ASSERT_TRUE(s.noonHrUTC < s.setHrUTC);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_abbotsford_solstice);
    RUN_TEST(test_noon_between);
    return UNITY_END();
}
