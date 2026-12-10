#ifndef MY_GPIO_H
#define MY_GPIO_H

#include <stdint.h>
typedef enum
{
    GPIOA = 0,
    GPIOB,
    GPIOC,
    GPIOD

} GPIO_Port;

typedef enum
{
    GPIO_MODE_INPUT  = 0,
    GPIO_MODE_OUTPUT = 1,
    GPIO_MODE_AF     = 2,
    GPIO_MODE_ANALOG = 3

} GPIO_Mode;


typedef struct gpio_stm32
{
    GPIO_Port port;
    uint8_t pin;
    GPIO_Mode mode;

} gpio_stm32_t;


void my_gpio_init(gpio_stm32_t *gpio);

void my_gpio_output(gpio_stm32_t *gpio, uint8_t state);

void my_gpio_toggle(gpio_stm32_t *gpio);
void my_gpio_set_alternate_function(GPIO_Port port,uint8_t pin,uint8_t alternate_function);
                                    

#endif
