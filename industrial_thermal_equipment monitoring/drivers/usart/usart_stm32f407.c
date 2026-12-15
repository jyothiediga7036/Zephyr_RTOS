#include "usart_stm32f407.h"
#include "gpio_stm32f407_custom.h"

static void usart_clock_enable(USART_TypeDef *USARTx)
{
    if (USARTx == USART1) 
    {
        RCC->APB2ENR |= (1U << 4);   // USART1
    } else if (USARTx == USART2) {
        RCC->APB1ENR |= (1U << 17);   // USART2
    }
    (void)RCC->APB1ENR;
    (void)RCC->APB2ENR;
}

static void usart_gpio_init(USART_TypeDef *USARTx)
{
    if (USARTx == USART1)
     {
        my_gpio_set_alternate_function(MY_GPIOA, 9U, 7U); // PA9 = TX, PA10 = RX, AF7 
        my_gpio_set_alternate_function(MY_GPIOA, 10U, 7U);
        my_gpio_set_pull(MY_GPIOA, 10U, MY_GPIO_PULLUP);   // idle line = high 
    } else if (USARTx == USART2)
     {
        my_gpio_set_alternate_function(MY_GPIOA, 2U, 7U); // PA2 = TX, PA3 = RX, AF7 
        my_gpio_set_alternate_function(MY_GPIOA, 3U, 7U);
        my_gpio_set_pull(MY_GPIOA, 3U, MY_GPIO_PULLUP);    /* idle line = high */
    }
}

void my_usart_init(USART_TypeDef *USARTx, uint32_t peripheral_clock, uint32_t baudrate)
{
    if (((USARTx != USART1) && (USARTx != USART2)) ||
        (peripheral_clock == 0U) || (baudrate == 0U)) {
        return;
    }

    usart_clock_enable(USARTx);
    usart_gpio_init(USARTx);

    // Disable the USART while configuring. 
    USARTx->CR1 &= ~(1U << 13);

    USARTx->CR1 &= ~(1U << 12);  // 8 data bits            
    USARTx->CR1 &= ~(1U << 10);      // no parity              
    USARTx->CR1 &= ~(1U << 15);    // oversampling by 16     
    USARTx->CR2 &= ~(3U << 12);        // STOP bits 13:12 = 00 -> 1 stop bit 
    //USARTx->CR3 &= ~(3U << 8);         // RTSE, CTSE = 0 -> no flow control  

    // BRR = fck / baud (mantissa.fraction) for oversampling by 16, rounded. 
    USARTx->BRR = (peripheral_clock + (baudrate / 2U)) / baudrate;

    USARTx->CR1 |= (1U << 3) | (1U << 2);   //enable  TE, RE 
    USARTx->CR1 |= (1U << 13);  //enable usart 
}

void my_usart_transmit(USART_TypeDef *USARTx, uint8_t data)
{
    if (USARTx == 0) {
        return;
    }

    while ((USARTx->SR & (1U << 7)) == 0U);   //wait TXE  
  

    USARTx->DR = data;
}

uint8_t my_usart_receive(USART_TypeDef *USARTx)
{
    if (USARTx == 0) {
        return 0U;
    }

    while ((USARTx->SR & (1U << 5)) == 0U); // wait RXNE 
    

    return (uint8_t)(USARTx->DR & 0xFFU);
}

void my_usart_transmit_string(USART_TypeDef *USARTx, const char *str)
{
    if ((USARTx == 0) || (str == 0))
    {
        return;
    }

    while (*str != '\0') {
        my_usart_transmit(USARTx, (uint8_t)*str);
        str++;
    } 
    while ((USARTx->SR & (1U << 6)) == 0U); //wait until transmission completes 
}

uint32_t my_usart_receive_string(USART_TypeDef *USARTx, char *buffer,uint32_t max_length)
{
    uint32_t index = 0U;
    uint8_t  c;

    if ((USARTx == 0) || (buffer == 0) || (max_length == 0U)) {
        return 0U;
    }

    while (index < (max_length - 1U)) {
        c = my_usart_receive(USARTx);

        if ((c == '\r') || (c == '\n')) {
            break;
        }

        buffer[index++] = (char)c;
    }

    buffer[index] = '\0';
    return index;
}
