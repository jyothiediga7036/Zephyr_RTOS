#include "usart_stm32f407.h"
#include "gpio_stm32f407_custom.h"

/* USART Clock Enable */

static void USART_Clock_Enable(USART_RegDef_t *USARTx)
{
    if (USARTx == MY_USART1)
    {
        /* Enable USART1 clock - APB2 bit 4 */
        RCC_APB2ENR |= (1U << 4);
    }
    else if (USARTx == MY_USART2)
    {
        /* Enable USART2 clock - APB1 bit 17 */
        RCC_APB1ENR |= (1U << 17);
    }
}

/* USART GPIO Configuration */

static void USART_GPIO_Init(USART_RegDef_t *USARTx)
{
    if (USARTx == MY_USART1)
    {
        /* USART1: PA9 = TX, PA10 = RX */

        my_gpio_set_alternate_function(MY_GPIOA, 9, 7);
        my_gpio_set_alternate_function(MY_GPIOA, 10, 7);
    }
    else if (USARTx == MY_USART2)
    {
        /* USART2: PA2 = TX, PA3 = RX */

        my_gpio_set_alternate_function(MY_GPIOA, 2, 7);
        my_gpio_set_alternate_function(MY_GPIOA, 3, 7);
    }
}

/* USART Initialization */

void my_usart_init(USART_RegDef_t *USARTx,
                   uint32_t peripheral_clock,
                   uint32_t baudrate)
{
    if ((USARTx != MY_USART1 && USARTx != MY_USART2) ||
        peripheral_clock == 0U || baudrate == 0U)
    {
        return;
    }

    /* Enable peripheral clock */

    USART_Clock_Enable(USARTx);

    /* Configure GPIO pins */

    USART_GPIO_Init(USARTx);

    /* Disable USART before configuration */

    USARTx->CR1 &= ~(1U << 13);

    /* 8-bit word length */

    USARTx->CR1 &= ~(1U << 12);

    /* Disable parity */

    USARTx->CR1 &= ~(1U << 10);

    /* One stop bit */

    USARTx->CR2 &= ~(3U << 12);

    /* Disable hardware flow control */

    USARTx->CR3 &= ~(3U << 8);

    /* Oversampling by 16 */

    USARTx->CR1 &= ~(1U << 15);

    /* Configure baud rate */

    USARTx->BRR = (peripheral_clock + (baudrate / 2U)) / baudrate;

    /* Enable transmitter */

    USARTx->CR1 |= (1U << 3);

    /* Enable receiver */

    USARTx->CR1 |= (1U << 2);

    /* Enable USART */

    USARTx->CR1 |= (1U << 13);
}

/* Transmit Single Character */

void my_usart_transmit(USART_RegDef_t *USARTx, uint8_t data)
{
    if (USARTx == 0)
    {
        return;
    }

    /* Wait until transmit data register is empty */

    while (!(USARTx->SR & (1U << 7)))
    {
    }

    /* Write data */

    USARTx->DR = data;
}

/* Receive Single Character */

uint8_t my_usart_receive(USART_RegDef_t *USARTx)
{
    if (USARTx == 0)
    {
        return 0U;
    }

    /* Wait until receive data register is not empty */

    while (!(USARTx->SR & (1U << 5)))
    {
    }

    return (uint8_t)(USARTx->DR & 0xFFU);
}

/* Transmit String */

void my_usart_transmit_string(USART_RegDef_t *USARTx,
                              const char *str)
{
    if (USARTx == 0 || str == 0)
    {
        return;
    }

    while (*str != '\0')
    {
        my_usart_transmit(USARTx, (uint8_t)*str);
        str++;
    }

    /* Wait until transmission is complete */

    while (!(USARTx->SR & (1U << 6)))
    {
    }
}

/* Receive String */

uint32_t my_usart_receive_string(USART_RegDef_t *USARTx,
                                 char *buffer,
                                 uint32_t max_length)
{
    uint32_t index = 0U;
    uint8_t received_data;

    if (USARTx == 0 || buffer == 0 || max_length == 0U)
    {
        return 0U;
    }

    while (index < (max_length - 1U))
    {
        received_data = my_usart_receive(USARTx);

        /* Stop receiving when Enter is pressed */

        if (received_data == '\r' || received_data == '\n')
        {
            break;
        }

        buffer[index++] = (char)received_data;
    }

    buffer[index] = '\0';

    return index;
}
