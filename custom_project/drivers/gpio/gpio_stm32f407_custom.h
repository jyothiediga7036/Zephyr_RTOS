#ifndef GPIO_STM32F407_CUSTOM_H
#define GPIO_STM32F407_CUSTOM_H

#include <stdint.h>

typedef enum
{
    MY_GPIOA = 0,
    MY_GPIOB,
    MY_GPIOC,
    MY_GPIOD
} GPIO_Port;

typedef enum
{
    MY_GPIO_MODE_INPUT  = 0,
    MY_GPIO_MODE_OUTPUT = 1,
    MY_GPIO_MODE_AF     = 2,
    MY_GPIO_MODE_ANALOG = 3
} GPIO_Mode;

typedef struct
{
    GPIO_Port port;
    uint8_t pin;
    GPIO_Mode mode;
} gpio_stm32_t;

void my_gpio_init(gpio_stm32_t *gpio);
void my_gpio_output(gpio_stm32_t *gpio, uint8_t state);
uint8_t my_gpio_input(gpio_stm32_t *gpio);
void my_gpio_toggle(gpio_stm32_t *gpio);

void my_gpio_set_alternate_function(GPIO_Port port,
                                    uint8_t pin,
                                    uint8_t alternate_function);

#endif
