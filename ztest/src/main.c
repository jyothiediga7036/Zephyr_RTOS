#include <zephyr/ztest.h>

/*
//Function to test 
int add_numbers(int a, int b)
{
    return a + b;
}

// Test case 1 
ZTEST(calculator, test_addition)
{
    int result = add_numbers(10, 20);

    zassert_equal(result, 20, "Addition failed");
}
// Test case 2 
ZTEST(calculator, test_addition_zero)
{
    int result = add_numbers(10, 0);

    zassert_equal(result, 10, "Addition with zero failed");
}

// Register test suite 
ZTEST_SUITE(calculator, NULL, NULL, NULL, NULL, NULL);
*/

#include <zephyr/kernel.h>
#include <zephyr/ztest.h>

/* Function containing invalid memory access */
void test_function(void)
{
    int *ptr = NULL;

    *ptr = 100;  // Intentional invalid memory access
}

/* Test Case 1: Memory access test */
ZTEST(memory_test, test_case_1)
{
    printk("\nExecuting Test Case 1\n");

    test_function();

    printk("Test Case 1 completed\n");
}
ZTEST(memory_test, test_case_2)
{
    printk("\nExecuting Test Case 2\n");

    int result = 10 + 20;

    zassert_equal(result, 30, "Addition failed");

    printk("Test Case 2 completed\n");
}

ZTEST(memory_test, test_case_3)
{
    printk("\nExecuting Test Case 3\n");

    int result = 5 * 5;

    zassert_equal(result, 25, "Multiplication failed");

    printk("Test Case 3 completed\n");
}
ZTEST(memory_test, test_motor_speed)
{
    int speed = 1500;

    zassert_between_inclusive(speed, 1000, 2000,"Motor speed is outside the allowed range");
}

ZTEST_SUITE(memory_test, NULL, NULL, NULL, NULL, NULL);
