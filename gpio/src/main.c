#include "gpio_stm32.h"


int main(void)
{
    gpio_stm32_t led;

    led.port = GPIOD;
    led.pin  = 13;
    led.mode = GPIO_MODE_OUTPUT;


    my_gpio_init(&led);

    while(1)
    {

        my_gpio_output(&led, 1);

        for(volatile int i = 0; i < 1000000; i++);

        my_gpio_output(&led, 0);

        for(volatile int i = 0; i < 1000000; i++);
    }
}
