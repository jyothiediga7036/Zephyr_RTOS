#include <zephyr/kernel.h>

#include "gpio_stm32f407_custom.h"
#include "usart_stm32f407.h"

int main(void)
{
    /* Configure onboard green LED: PD12 */
    gpio_stm32_t led = {
        .port = MY_GPIOD,
        .pin = 12,
        .mode = MY_GPIO_MODE_OUTPUT
    };

    /* Initialize GPIO */
    my_gpio_init(&led);

    /* Initialize USART2 */
     my_usart_init(MY_USART2, 42000000U, 115200U);

    while (1)
    {
        /* Transmit string */
        my_usart_transmit_string(
            MY_USART2,
            "Hello from STM32F407 USART2\r\n"
        );

        /* Blink LED after transmission */
        my_gpio_toggle(&led);

        k_msleep(500);
    }

    return 0;
}
