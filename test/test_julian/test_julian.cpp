#include <unity.h>
#include "src/astro/julian.h"

void test_j2000() {
    TEST_ASSERT_DOUBLE_WITHIN(1e-5, 2451545.0, julianDay(2000, 1, 1, 12, 0, 0));
}
void test_known_2021() {
    TEST_ASSERT_DOUBLE_WITHIN(1e-5, 2459566.5, julianDay(2021, 12, 4, 0, 0, 0));
}
void test_centuries() {
    TEST_ASSERT_DOUBLE_WITHIN(1e-9, 0.0, jdCenturiesT(2451545.0));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_j2000);
    RUN_TEST(test_known_2021);
    RUN_TEST(test_centuries);
    return UNITY_END();
}
