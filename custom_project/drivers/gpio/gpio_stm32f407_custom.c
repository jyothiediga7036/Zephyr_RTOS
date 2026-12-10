#include "gpio_stm32f407_custom.h"

/* RCC */

#define RCC_BASE_ADDR       0x40023800U
#define RCC_AHB1ENR         (*(volatile uint32_t *)(RCC_BASE_ADDR + 0x30U))

/* GPIO Base Addresses */

#define GPIOA_BASE_ADDR     0x40020000U
#define GPIOB_BASE_ADDR     0x40020400U
#define GPIOC_BASE_ADDR     0x40020800U
#define GPIOD_BASE_ADDR     0x40020C00U

/* Register Offsets */

#define MODER_OFFSET        0x00U
#define OTYPER_OFFSET       0x04U
#define OSPEEDR_OFFSET      0x08U
#define PUPDR_OFFSET        0x0CU
#define IDR_OFFSET          0x10U
#define ODR_OFFSET          0x14U
#define BSRR_OFFSET         0x18U
#define AFRL_OFFSET         0x20U
#define AFRH_OFFSET         0x24U


/* Get GPIO Base Address */

static uint32_t GPIO_Get_Base_Address(GPIO_Port port)
{
    switch (port)
    {
        case MY_GPIOA: return GPIOA_BASE_ADDR;
        case MY_GPIOB: return GPIOB_BASE_ADDR;
        case MY_GPIOC: return GPIOC_BASE_ADDR;
        case MY_GPIOD: return GPIOD_BASE_ADDR;

        default: return 0U;
    }
}


/* Enable GPIO Clock */

static void GPIO_Clock_Enable(GPIO_Port port)
{
    RCC_AHB1ENR |= (1U << port);

    (void)RCC_AHB1ENR;
}


/* Common Pin Mode Configuration */

static void GPIO_Set_Mode(GPIO_Port port,
                          uint8_t pin,
                          GPIO_Mode mode)
{
    uint32_t base_addr;
    uint32_t shift;

    volatile uint32_t *MODER;

    base_addr = GPIO_Get_Base_Address(port);

    if (base_addr == 0U || pin > 15U)
        return;

    GPIO_Clock_Enable(port);

    MODER = (volatile uint32_t *)(base_addr + MODER_OFFSET);

    shift = pin * 2U;

    *MODER &= ~(3U << shift);
    *MODER |= ((uint32_t)mode << shift);
}


/* Common Pin Electrical Configuration */

static void GPIO_Set_Electrical_Config(GPIO_Port port,
                                       uint8_t pin,
                                       uint8_t output_type,
                                       uint8_t speed,
                                       uint8_t pull)
{
    uint32_t base_addr;
    uint32_t shift;

    volatile uint32_t *OTYPER;
    volatile uint32_t *OSPEEDR;
    volatile uint32_t *PUPDR;

    base_addr = GPIO_Get_Base_Address(port);

    if (base_addr == 0U || pin > 15U)
        return;

    OTYPER = (volatile uint32_t *)(base_addr + OTYPER_OFFSET);
    OSPEEDR = (volatile uint32_t *)(base_addr + OSPEEDR_OFFSET);
    PUPDR = (volatile uint32_t *)(base_addr + PUPDR_OFFSET);

    shift = pin * 2U;

    /* Output Type */

    *OTYPER &= ~(1U << pin);
    *OTYPER |= ((uint32_t)output_type << pin);

    /* Output Speed */

    *OSPEEDR &= ~(3U << shift);
    *OSPEEDR |= ((uint32_t)speed << shift);

    /* Pull-up / Pull-down */

    *PUPDR &= ~(3U << shift);
    *PUPDR |= ((uint32_t)pull << shift);
}


/* GPIO Initialization */

void my_gpio_init(gpio_stm32_t *gpio)
{
    if (gpio == 0 || gpio->pin > 15U ||
        gpio->mode >MY_GPIO_MODE_ANALOG)
        return;

    GPIO_Set_Mode(gpio->port, gpio->pin, gpio->mode);

    if (gpio->mode ==MY_GPIO_MODE_OUTPUT)
    {
        GPIO_Set_Electrical_Config(
            gpio->port, gpio->pin,
            0U, 1U, 0U
        );
    }
    else if (gpio->mode ==MY_GPIO_MODE_INPUT)
    {
        GPIO_Set_Electrical_Config(
            gpio->port, gpio->pin,
            0U, 0U, 0U
        );
    }
    else if (gpio->mode ==MY_GPIO_MODE_ANALOG)
    {
        GPIO_Set_Electrical_Config(
            gpio->port, gpio->pin,
            0U, 0U, 0U
        );
    }
}


/* GPIO Output */

void my_gpio_output(gpio_stm32_t *gpio, uint8_t state)
{
    uint32_t base_addr;

    volatile uint32_t *BSRR;

    if (gpio == 0 || gpio->pin > 15U ||
        gpio->mode != MY_GPIO_MODE_OUTPUT)
        return;

    base_addr = GPIO_Get_Base_Address(gpio->port);

    if (base_addr == 0U)
        return;

    BSRR = (volatile uint32_t *)(base_addr + BSRR_OFFSET);

    if (state)
        *BSRR = (1U << gpio->pin);
    else
        *BSRR = (1U << (gpio->pin + 16U));
}


/* GPIO Input */

uint8_t my_gpio_input(gpio_stm32_t *gpio)
{
    uint32_t base_addr;

    volatile uint32_t *IDR;

    if (gpio == 0 || gpio->pin > 15U ||
        gpio->mode !=MY_GPIO_MODE_INPUT)
        return 0U;

    base_addr = GPIO_Get_Base_Address(gpio->port);

    if (base_addr == 0U)
        return 0U;

    IDR = (volatile uint32_t *)(base_addr + IDR_OFFSET);

    return (uint8_t)((*IDR >> gpio->pin) & 1U);
}


/* GPIO Toggle */

void my_gpio_toggle(gpio_stm32_t *gpio)
{
    uint32_t base_addr;

    volatile uint32_t *ODR;

    if (gpio == 0 || gpio->pin > 15U ||
        gpio->mode != MY_GPIO_MODE_OUTPUT)
        return;

    base_addr = GPIO_Get_Base_Address(gpio->port);

    if (base_addr == 0U)
        return;

    ODR = (volatile uint32_t *)(base_addr + ODR_OFFSET);

    if (*ODR & (1U << gpio->pin))
        my_gpio_output(gpio, 0U);
    else
        my_gpio_output(gpio, 1U);
}


/* GPIO Alternate Function */

void my_gpio_set_alternate_function(GPIO_Port port,
                                    uint8_t pin,
                                    uint8_t alternate_function)
{
    uint32_t base_addr;
    uint32_t shift;

    volatile uint32_t *AFR;

    if (pin > 15U || alternate_function > 15U)
        return;

    base_addr = GPIO_Get_Base_Address(port);

    if (base_addr == 0U)
        return;

    /* Configure Alternate Function Mode */

    GPIO_Set_Mode(port, pin, MY_GPIO_MODE_AF);

    /* Configure Electrical Settings */

    GPIO_Set_Electrical_Config(
        port, pin,
        0U, 2U, 0U
    );

    /* Select AFRL or AFRH */

    if (pin <= 7U)
    {
        AFR = (volatile uint32_t *)(base_addr + AFRL_OFFSET);
        shift = pin * 4U;
    }
    else
    {
        AFR = (volatile uint32_t *)(base_addr + AFRH_OFFSET);
        shift = (pin - 8U) * 4U;
    }

    /* Configure AF Number */

    *AFR &= ~(0xFU << shift);
    *AFR |= ((uint32_t)alternate_function << shift);
}
