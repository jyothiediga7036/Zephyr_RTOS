#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#include "mylibrary.h"

int main(void)
{
    int result;

    mylibrary_printf("Welcome to my own library!");

    result = mylibrary_add(10, 20);
    printk("Addition = %d\n", result);

    result = mylibrary_sub(20, 10);
    printk("Subtraction = %d\n", result);

    result = mylibrary_multiply(10, 20);
    printk("Multiplication = %d\n", result);

    result = mylibrary_divide(20, 10);
    printk("Division = %d\n", result);

    return 0;
}
