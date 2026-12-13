/* test_clamp.c - unit tests for clamp(), using the Unity test framework.
 *
 * Use this file as the pattern for every test file in the project:
 *   1. include unity.h and the header of the code under test;
 *   2. write one small function per behaviour, named for what it checks;
 *   3. list each one in main() with RUN_TEST.
 * Each test follows "arrange, act, assert": set up inputs, call the
 * function, check the result.
 */

#include "unity.h"
#include "clamp.h"

/* Unity calls setUp() before every test and tearDown() after it.
 * Nothing to prepare here, but Unity requires both to exist. */
void setUp(void) {}
void tearDown(void) {}

/* "static" means these functions are only visible inside this file. */

static void test_value_inside_range_is_unchanged(void)
{
    /* TEST_ASSERT_EQUAL_DOUBLE(expected, actual): the test fails, with
     * this file and line number, if the two are not equal. */
    TEST_ASSERT_EQUAL_DOUBLE(4.0, clamp(4.0, -12.0, 12.0));
}

static void test_value_above_range_is_limited_to_hi(void)
{
    TEST_ASSERT_EQUAL_DOUBLE(12.0, clamp(20.0, -12.0, 12.0));
}

static void test_value_below_range_is_limited_to_lo(void)
{
    TEST_ASSERT_EQUAL_DOUBLE(-12.0, clamp(-20.0, -12.0, 12.0));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_value_inside_range_is_unchanged);
    RUN_TEST(test_value_above_range_is_limited_to_hi);
    RUN_TEST(test_value_below_range_is_limited_to_lo);
    /* Returns the number of failures, so 0 means "all passed";
     * ctest and GitHub Actions use that to mark the run pass or fail. */
    return UNITY_END();
}
