#include <unity.h>
#include "src/astro/festivals.h"

void test_ekadashi() {
    Flags f = festivalFlags(11, true, 0);
    TEST_ASSERT_TRUE(f.ekadashi);
}
void test_pradosh() {
    Flags f = festivalFlags(13, false, 5);
    TEST_ASSERT_TRUE(f.pradosh);
}
void test_purnima() {
    Flags f = festivalFlags(15, true, 7);
    TEST_ASSERT_TRUE(f.purnima);
    TEST_ASSERT_FALSE(f.amavasya);
}
void test_shivratri() {
    Flags f = festivalFlags(14, false, 11);
    TEST_ASSERT_TRUE(f.mahaShivratri);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_ekadashi);
    RUN_TEST(test_pradosh);
    RUN_TEST(test_purnima);
    RUN_TEST(test_shivratri);
    return UNITY_END();
}
