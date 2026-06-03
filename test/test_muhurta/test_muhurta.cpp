#include <unity.h>
#include "src/astro/muhurta.h"

void test_ghati() {                      // 0.5h after sunrise -> ghati index 1
    VedicTime v = vedicClock(6.5, 6.0);
    TEST_ASSERT_EQUAL(1, v.ghati);
    TEST_ASSERT_EQUAL(0, v.muhurtaIndex);
}
void test_abhijit() {                    // 48 min centered on solar noon
    DayWindow a = abhijit(12.0);
    TEST_ASSERT_DOUBLE_WITHIN(0.01, 11.6, a.startHr);
    TEST_ASSERT_DOUBLE_WITHIN(0.01, 12.4, a.endHr);
}
void test_rahu_monday() {                // Monday rahu kaal = 2nd eighth of daytime
    DayWindow r = rahuKaal(1, 6.0, 18.0);
    TEST_ASSERT_DOUBLE_WITHIN(0.01, 7.5, r.startHr);
    TEST_ASSERT_DOUBLE_WITHIN(0.01, 9.0, r.endHr);
}
void test_brahma() {
    DayWindow b = brahmaMuhurta(6.0);
    TEST_ASSERT_DOUBLE_WITHIN(0.01, 4.4, b.startHr);
    TEST_ASSERT_DOUBLE_WITHIN(0.01, 5.2, b.endHr);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_ghati);
    RUN_TEST(test_abhijit);
    RUN_TEST(test_rahu_monday);
    RUN_TEST(test_brahma);
    return UNITY_END();
}
