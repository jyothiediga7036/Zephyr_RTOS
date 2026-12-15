#ifndef GPIO_STM32F407_CUSTOM_H
#define GPIO_STM32F407_CUSTOM_H

#include <stdint.h>

// The enum value is also the RCC->AHB1ENR clock-enable bit of the port.
typedef enum
{
    MY_GPIOA = 0,
    MY_GPIOB,
    MY_GPIOC,
    MY_GPIOD,
    MY_GPIOE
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
    uint8_t   pin;
    GPIO_Mode mode;
} gpio_stm32_t;


void    my_gpio_init(gpio_stm32_t *gpio);
void    my_gpio_output(gpio_stm32_t *gpio, uint8_t state);
uint8_t my_gpio_input(gpio_stm32_t *gpio);
void    my_gpio_toggle(gpio_stm32_t *gpio);

void my_gpio_set_alternate_function(GPIO_Port port, uint8_t pin,uint8_t alternate_function);

//open_drain: 1 = open-drain (I2C), 0 = push-pull 
void my_gpio_set_output_type(GPIO_Port port, uint8_t pin, uint8_t open_drain);

//Pull selection for my_gpio_set_pull() 
#define MY_GPIO_NOPULL    0U
#define MY_GPIO_PULLUP    1U
#define MY_GPIO_PULLDOWN  2U

//pull: MY_GPIO_NOPULL / MY_GPIO_PULLUP / MY_GPIO_PULLDOWN 
void my_gpio_set_pull(GPIO_Port port, uint8_t pin, uint8_t pull);

#endif 
