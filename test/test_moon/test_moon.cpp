#include <unity.h>
#include "src/astro/moon.h"
#include "src/astro/julian.h"

// Meeus, Astronomical Algorithms, example 47.a: 1992 April 12, 0h TD.
// Full-series answer is 133.162655 deg; truncated series stays within ~0.08.
void test_moon_meeus_47a() {
    double T = jdCenturiesT(julianDay(1992, 4, 12, 0, 0, 0));
    TEST_ASSERT_DOUBLE_WITHIN(0.08, 133.162655, moonLongitude(T));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_moon_meeus_47a);
    return UNITY_END();
}
