#include <unity.h>
#include "src/astro/panchang.h"

void test_tithi_shukla_pratipada() {     // elongation 6 deg -> tithi 1, waxing
    Limbs L = limbsFromLongitudes(280.0, 286.0);
    TEST_ASSERT_EQUAL(1, L.tithi);
    TEST_ASSERT_TRUE(L.shukla);
}
void test_tithi_krishna() {              // elongation 192 deg -> Krishna Dwitiya
    Limbs L = limbsFromLongitudes(0.0, 192.0);
    TEST_ASSERT_FALSE(L.shukla);
    TEST_ASSERT_EQUAL(2, L.tithi);
}
void test_nakshatra_bharani() {          // just past 13 deg 20' -> Bharani (2)
    Limbs L = limbsFromLongitudes(0.0, 13.4);
    TEST_ASSERT_EQUAL(2, L.nakshatra);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_tithi_shukla_pratipada);
    RUN_TEST(test_tithi_krishna);
    RUN_TEST(test_nakshatra_bharani);
    return UNITY_END();
}
