#include "gpio_stm32.h"

#define RCC_BASE       0x40023800U

#define GPIOA_BASE     0x40020000U
#define GPIOB_BASE     0x40020400U
#define GPIOC_BASE     0x40020800U
#define GPIOD_BASE     0x40020C00U

#define RCC_AHB1ENR (*(volatile uint32_t *)(RCC_BASE + 0x30U)) // enable the clock


#define GPIO_MODER_OFFSET   0x00U
#define GPIO_OTYPER_OFFSET  0x04U
#define GPIO_OSPEEDR_OFFSET 0x08U
#define GPIO_PUPDR_OFFSET   0x0CU
#define GPIO_IDR_OFFSET     0x10U
#define GPIO_ODR_OFFSET     0x14U
#define GPIO_BSRR_OFFSET    0x18U


static uint32_t get_gpio_base(GPIO_Port port)
{
    switch(port)
    {
        case GPIOA:
            return GPIOA_BASE;

        case GPIOB:
            return GPIOB_BASE;

        case GPIOC:
            return GPIOC_BASE;

        case GPIOD:
            return GPIOD_BASE;

        default:
            return 0;
    }
}


static void gpio_clock_enable(GPIO_Port port)
{
    RCC_AHB1ENR |= (1U << port);
}


void my_gpio_init(gpio_stm32_t *gpio)
{
    uint32_t base;

    if(gpio == 0 || gpio->pin > 15)
        return;

    base = get_gpio_base(gpio->port);

    if(base == 0)
        return;

    gpio_clock_enable(gpio->port);

    volatile uint32_t *MODER =
        (volatile uint32_t *)(base + GPIO_MODER_OFFSET);

    *MODER &= ~(3U << (gpio->pin * 2));
    *MODER |= ((uint32_t)gpio->mode << (gpio->pin * 2));
}

void my_gpio_output(gpio_stm32_t *gpio, uint8_t state)
{
    uint32_t base;

    if(gpio == 0 || gpio->pin > 15)
        return;

    base = get_gpio_base(gpio->port);

    if(base == 0)
        return;

    volatile uint32_t *BSRR =
        (volatile uint32_t *)(base + GPIO_BSRR_OFFSET);

    if(state)
    {

        *BSRR = (1U << gpio->pin);
    }
    else
    {

        *BSRR = (1U << (gpio->pin + 16));
    }
}


void my_gpio_toggle(gpio_stm32_t *gpio)
{
    uint32_t base;

    if(gpio == 0 || gpio->pin > 15)
        return;

    base = get_gpio_base(gpio->port);

    if(base == 0)
        return;

    volatile uint32_t *ODR =
        (volatile uint32_t *)(base + GPIO_ODR_OFFSET);

    *ODR ^= (1U << gpio->pin);
}
