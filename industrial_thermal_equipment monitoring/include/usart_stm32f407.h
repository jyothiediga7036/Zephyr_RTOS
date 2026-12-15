#ifndef USART_STM32F407_H
#define USART_STM32F407_H

#include <stdint.h>
#include <stm32f4xx.h>      /* CMSIS: USART_TypeDef, USART1, USART2 */

/*
 USART1: PA9 (TX), PA10 (RX), AF7, clock = APB2
 USART2: PA2 (TX), PA3  (RX), AF7, clock = APB1
*/
void my_usart_init(USART_TypeDef *USARTx, uint32_t peripheral_clock,uint32_t baudrate);

void    my_usart_transmit(USART_TypeDef *USARTx, uint8_t data);
uint8_t my_usart_receive(USART_TypeDef *USARTx);

void     my_usart_transmit_string(USART_TypeDef *USARTx, const char *str);
uint32_t my_usart_receive_string(USART_TypeDef *USARTx, char *buffer,uint32_t max_length);

#endif
