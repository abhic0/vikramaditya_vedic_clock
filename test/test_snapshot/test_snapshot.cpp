#include <unity.h>
#include "src/astro/snapshot.h"
#include <cstring>

// Ranges that must hold for any valid instant; one fixed epoch in 2026.
void test_snapshot_ranges() {
    GeoLoc abb{49.0504, -122.3045, "Abbotsford", "PST8PDT,M3.2.0,M11.1.0"};
    PanchangSnapshot s = buildSnapshot(1780228800LL, -7.0, abb); // 2026-05-31 ~12:00Z

    TEST_ASSERT_TRUE(s.sunLon >= 0.0 && s.sunLon < 360.0);
    TEST_ASSERT_TRUE(s.moonLon >= 0.0 && s.moonLon < 360.0);
    TEST_ASSERT_TRUE(s.tithi >= 1 && s.tithi <= 15);
    TEST_ASSERT_TRUE(s.nakshatra >= 1 && s.nakshatra <= 27);
    TEST_ASSERT_TRUE(s.yoga >= 1 && s.yoga <= 27);
    TEST_ASSERT_TRUE(s.vedic.ghati >= 0 && s.vedic.ghati <= 59);
    TEST_ASSERT_TRUE(s.vedic.muhurtaIndex >= 0 && s.vedic.muhurtaIndex <= 29);
    TEST_ASSERT_TRUE(s.sunriseHr >= 0.0 && s.sunriseHr < 24.0);
    TEST_ASSERT_EQUAL(2026, s.year);
}

void test_sankalpa_nonempty() {
    GeoLoc abb{49.0504, -122.3045, "Abbotsford", "PST8PDT,M3.2.0,M11.1.0"};
    PanchangSnapshot s = buildSnapshot(1780228800LL, -7.0, abb);
    char buf[160];
    sankalpaString(s, buf, sizeof(buf));
    TEST_ASSERT_TRUE(strlen(buf) > 10);
    TEST_ASSERT_EQUAL('V', buf[0]); // starts with "VS "
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_snapshot_ranges);
    RUN_TEST(test_sankalpa_nonempty);
    return UNITY_END();
}
