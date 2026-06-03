#include <unity.h>
#include "src/astro/calendar.h"
#include <cstring>

void test_vs_after_newyear() { TEST_ASSERT_EQUAL(2083, vikramSamvatYear(2026, 5, 31)); }
void test_vs_before_newyear() { TEST_ASSERT_EQUAL(2082, vikramSamvatYear(2026, 1, 10)); }
void test_ayana() {
    TEST_ASSERT_TRUE(isUttarayana(300.0));
    TEST_ASSERT_FALSE(isUttarayana(120.0));
}
void test_ritu() {
    TEST_ASSERT_EQUAL_STRING("Grishma", rituName(rituFromMasa(2)));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_vs_after_newyear);
    RUN_TEST(test_vs_before_newyear);
    RUN_TEST(test_ayana);
    RUN_TEST(test_ritu);
    return UNITY_END();
}
