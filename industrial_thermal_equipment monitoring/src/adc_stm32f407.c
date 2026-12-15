#include "adc_stm32f407.h"
#include <stm32f4xx.h>

#define MY_ADC_COMMON_CCR (*(volatile uint32_t *)(0x40012304U))

// PA1 = ADC1_IN1  (Coal potentiometer)
// PC0 = ADC1_IN10 (Temperature potentiometer)

void my_adc_init(void)
{
    RCC->AHB1ENR |= (1U << 0) | (1U << 2);    // Enable GPIOA and GPIOC clocks
    (void)RCC->AHB1ENR;

    // PA1 = Analog mode
    GPIOA->MODER &= ~(3U << 2);
    GPIOA->MODER |=  (3U << 2);

    // PC0 = Analog mode
    GPIOC->MODER &= ~(3U << 0);
    GPIOC->MODER |=  (3U << 0);

    // No pull-up or pull-down
    GPIOA->PUPDR &= ~(3U << 2);
    GPIOC->PUPDR &= ~(3U << 0);

    // Enable ADC1 clock
    RCC->APB2ENR |= (1U << 8);   
    (void)RCC->APB2ENR;

    // ADC clock = PCLK2 / 4
    MY_ADC_COMMON_CCR &= ~(3U << 16);
    MY_ADC_COMMON_CCR |=  (1U << 16);

    ADC1->CR1 = 0;       // 12-bit resolution, scan disabled
    ADC1->CR2 = 0;       // Single conversion, software trigger

    ADC1->SQR1 = 0;      // One conversion

    // Channel 1 sampling time = 84 cycles
    ADC1->SMPR2 &= ~(7U << 3);
    ADC1->SMPR2 |=  (4U << 3);

    // Channel 10 sampling time = 84 cycles
    ADC1->SMPR1 &= ~(7U << 0);
    ADC1->SMPR1 |=  (4U << 0);

    // Enable ADC1
    ADC1->CR2 |= (1U << 0);   /* ADON */
}


uint16_t my_adc_read_channel(uint8_t channel)
{
    // Select ADC channel as Rank 1
    ADC1->SQR3 = channel;

    // Clear previous EOC flag
    ADC1->SR &= ~(1U << 1);  

    // Start conversion
    ADC1->CR2 |= (1U << 30);  

    // Wait until conversion completes
    while ((ADC1->SR & (1U << 1)) == 0U);

    // Read ADC result
    return (uint16_t)ADC1->DR;
}
