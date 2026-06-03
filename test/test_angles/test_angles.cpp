#include <unity.h>
#include "src/astro/angles.h"

void test_norm_over() { TEST_ASSERT_DOUBLE_WITHIN(1e-9, 10.0, norm360(370.0)); }
void test_norm_under() { TEST_ASSERT_DOUBLE_WITHIN(1e-9, 350.0, norm360(-10.0)); }
void test_norm_big() { TEST_ASSERT_DOUBLE_WITHIN(1e-9, 0.0, norm360(720.0)); }

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_norm_over);
    RUN_TEST(test_norm_under);
    RUN_TEST(test_norm_big);
    return UNITY_END();
}
