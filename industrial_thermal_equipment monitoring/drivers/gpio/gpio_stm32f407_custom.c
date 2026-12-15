#include "gpio_stm32f407_custom.h"

#include <stm32f4xx.h>

// Output speed values (OSPEEDR) 
#define SPEED_LOW     0U
#define SPEED_MEDIUM  1U
#define SPEED_FAST    2U


static GPIO_TypeDef *gpio_regs(GPIO_Port port)
{
    switch (port)
    {
    case MY_GPIOA: return GPIOA;
    case MY_GPIOB: return GPIOB;
    case MY_GPIOC: return GPIOC;
    case MY_GPIOD: return GPIOD;
    case MY_GPIOE: return GPIOE;
    default:       return 0;
    }
}

static void gpio_clock_enable(GPIO_Port port)
{
    RCC->AHB1ENR |= (1U << (uint32_t)port);  // enable the pheripheral clock
    (void)RCC->AHB1ENR;                 //read back: clock is running 
}

static void gpio_set_mode(GPIO_TypeDef *g, uint8_t pin, GPIO_Mode mode)
{
    uint32_t shift = (uint32_t)pin * 2U;

    g->MODER &= ~(3U << shift);   // clear the bits 
    g->MODER |=  ((uint32_t)mode << shift);  // set the mode 
}

static void gpio_set_electrical(GPIO_TypeDef *g, uint8_t pin,uint8_t output_type, uint8_t speed,uint8_t pull)
{
    uint32_t shift = (uint32_t)pin * 2U;

    g->OTYPER  &= ~(1U << pin);  
    g->OTYPER  |=  ((uint32_t)(output_type & 1U) << pin);  // set type 0- push pull,  1- open drain 

    g->OSPEEDR &= ~(3U << shift);
    g->OSPEEDR |=  ((uint32_t)speed << shift);  // set the speed 00- low, 01- medium 10- high , 11- very high

    g->PUPDR   &= ~(3U << shift);
    g->PUPDR   |=  ((uint32_t)pull << shift); // 00-no pull up /down , 01-pull up ,10- pull down
}

void my_gpio_init(gpio_stm32_t *gpio)
{
    GPIO_TypeDef *g;

    if ((gpio == 0) || (gpio->pin > 15U) || (gpio->mode > MY_GPIO_MODE_ANALOG)) {
        return;
    }

    g = gpio_regs(gpio->port);
    if (g == 0) {
        return;
    }

    gpio_clock_enable(gpio->port);

    if (gpio->mode == MY_GPIO_MODE_OUTPUT)
    {
        g->BSRR = (1U << (gpio->pin + 16U));  // BSRR  (0-15)-set, (16-31)-reset 
        gpio_set_electrical(g, gpio->pin, 0U, SPEED_MEDIUM, MY_GPIO_NOPULL);
    } else {
        gpio_set_electrical(g, gpio->pin, 0U, SPEED_LOW, MY_GPIO_NOPULL);
    }

    gpio_set_mode(g, gpio->pin, gpio->mode);
}

void my_gpio_output(gpio_stm32_t *gpio, uint8_t state)
{
    GPIO_TypeDef *g;

    if ((gpio == 0) || (gpio->pin > 15U) || (gpio->mode != MY_GPIO_MODE_OUTPUT)) {
        return;
    }

    g = gpio_regs(gpio->port); 
    if (g == 0) {
        return;
    }
    //BSRR: bits 0..15 set the pin, bits 16..31 reset it 
    if (state != 0U) {
        g->BSRR = (1U << gpio->pin);
    } else {
        g->BSRR = (1U << (gpio->pin + 16U));
    }
}

uint8_t my_gpio_input(gpio_stm32_t *gpio)
{
    GPIO_TypeDef *g;

    if ((gpio == 0) || (gpio->pin > 15U) || (gpio->mode != MY_GPIO_MODE_INPUT)) {
        return 0U;
    }

    g = gpio_regs(gpio->port);
    if (g == 0) {
        return 0U;
    }

    return (uint8_t)((g->IDR >> gpio->pin) & 1U);
}

void my_gpio_toggle(gpio_stm32_t *gpio)
{
    GPIO_TypeDef *g;

    if ((gpio == 0) || (gpio->pin > 15U) || (gpio->mode != MY_GPIO_MODE_OUTPUT)) {
        return;
    }

    g = gpio_regs(gpio->port);
    if (g == 0) {
        return;
    }

    if ((g->ODR & (1U << gpio->pin)) != 0U) {
        g->BSRR = (1U << (gpio->pin + 16U));
    } else {
        g->BSRR = (1U << gpio->pin);
    }
}

void my_gpio_set_alternate_function(GPIO_Port port, uint8_t pin,uint8_t alternate_function)
{
    GPIO_TypeDef *g;
    uint32_t idx;
    uint32_t shift;

    if ((pin > 15U) || (alternate_function > 15U)) {
        return;
    }

    g = gpio_regs(port);
    if (g == 0) {
        return;
    }

    gpio_clock_enable(port);

    // AFR[0] = pins 0..7, AFR[1] = pins 8..15 (4 bits per pin). 
    idx   = (uint32_t)(pin >> 3U);
    shift = (uint32_t)(pin & 7U) * 4U;

    g->AFR[idx] &= ~(0xFU << shift);
    g->AFR[idx] |=  ((uint32_t)alternate_function << shift);

    gpio_set_electrical(g, pin, 0U, SPEED_FAST, MY_GPIO_NOPULL);
    gpio_set_mode(g, pin, MY_GPIO_MODE_AF);
}

void my_gpio_set_output_type(GPIO_Port port, uint8_t pin, uint8_t open_drain)
{
    GPIO_TypeDef *g;

    if (pin > 15U) {
        return;
    }

    g = gpio_regs(port);
    if (g == 0) {
        return;
    }

    g->OTYPER &= ~(1U << pin);
    if (open_drain != 0U) {
        g->OTYPER |= (1U << pin);
    }
}

void my_gpio_set_pull(GPIO_Port port, uint8_t pin, uint8_t pull)
{
    GPIO_TypeDef *g;
    uint32_t shift = (uint32_t)pin * 2U;

    if ((pin > 15U) || (pull > MY_GPIO_PULLDOWN)) {
        return;
    }

    g = gpio_regs(port);
    if (g == 0) {
        return;
    }

    g->PUPDR &= ~(3U << shift);
    g->PUPDR |=  ((uint32_t)pull << shift);
}
