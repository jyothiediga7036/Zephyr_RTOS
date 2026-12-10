#ifndef USART_STM32F407_H
#define USART_STM32F407_H

#include <stdint.h>

/* USART Base Addresses */

#define USART1_BASE_ADDR    0x40011000U
#define USART2_BASE_ADDR    0x40004400U

/* RCC Base Address */

#define RCC_BASE_ADDR       0x40023800U

#define RCC_APB1ENR         (*(volatile uint32_t *)(RCC_BASE_ADDR + 0x40U))
#define RCC_APB2ENR         (*(volatile uint32_t *)(RCC_BASE_ADDR + 0x44U))

/* USART Register Structure */

typedef struct
{
    volatile uint32_t SR;       // 0x00
    volatile uint32_t DR;       // 0x04
    volatile uint32_t BRR;      // 0x08
    volatile uint32_t CR1;      // 0x0C
    volatile uint32_t CR2;      // 0x10
    volatile uint32_t CR3;      // 0x14
    volatile uint32_t GTPR;     // 0x18

} USART_RegDef_t;

/* USART Peripheral Definitions */

#define MY_USART1  ((USART_RegDef_t *)USART1_BASE_ADDR)
#define MY_USART2  ((USART_RegDef_t *)USART2_BASE_ADDR)

/* USART APIs */

void my_usart_init(USART_RegDef_t *USARTx,
                   uint32_t peripheral_clock,
                   uint32_t baudrate);

void my_usart_transmit(USART_RegDef_t *USARTx, uint8_t data);

uint8_t my_usart_receive(USART_RegDef_t *USARTx);

void my_usart_transmit_string(USART_RegDef_t *USARTx,
                              const char *str);

uint32_t my_usart_receive_string(USART_RegDef_t *USARTx,
                                 char *buffer,
                                 uint32_t max_length);

#endif
