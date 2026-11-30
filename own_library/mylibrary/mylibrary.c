#include <zephyr/sys/printk.h>
#include "mylibrary.h"

void mylibrary_printf(const char *message)
{
    printk("%s\n", message);
}

int mylibrary_add(int a, int b)
{
    return a + b;
}

int mylibrary_sub(int a, int b)
{
    return a - b;
}

int mylibrary_multiply(int a, int b)
{
    return a * b;
}

int mylibrary_divide(int a, int b)
{
    if (b == 0)
    {
        mylibrary_printf("Division by zero");
        return 0;
    }

    return a / b;
}
