#include <zephyr/ztest.h>

/* Function to test */
int add_numbers(int a, int b)
{
    return a + b;
}

/* Test case 1 */
ZTEST(math_test, test_addition)
{
    int result = add_numbers(10, 20);

    zassert_equal(result, 30, "Addition failed");
}

/* Test case 2 */
ZTEST(math_test, test_subtraction)
{
    int result = 20 - 10;

    zassert_equal(result, 10, "Subtraction failed");
}

/* Register test suite */
ZTEST_SUITE(math_test, NULL, NULL, NULL, NULL, NULL);
