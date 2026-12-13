/*
 * Register-level I2C1 master driver for STM32F407 (CMSIS register names only).
 * Used for the DS1307 RTC on PB6 (SCL) / PB7 (SDA).
 */
#include "i2c_stm32f407.h"
#include "gpio_stm32f407_custom.h"
#include "clock_stm32f407.h"

#include <zephyr/kernel.h>
#include <errno.h>
#include <stddef.h>

/* SR1 error bits: BERR(8) ARLO(9) AF(10) OVR(11) TIMEOUT(14) */
static const uint32_t i2c_error_flags =
    (1U << 8) | (1U << 9) | (1U << 10) | (1U << 11) | (1U << 14);

/* Wait until one of the SR1 bits in 'mask' is set, an error occurs,
 * or the timeout expires. */
static int wait_sr1(uint32_t mask)
{
    int64_t deadline = k_uptime_get() + MY_I2C_TIMEOUT_MS;

    while ((I2C1->SR1 & mask) == 0U) {
        uint32_t sr1 = I2C1->SR1;

        if ((sr1 & i2c_error_flags) != 0U) {
            if ((sr1 & (1U << 10)) != 0U) {
                return -ENXIO;          /* slave did not ACK */
            }
            if ((sr1 & (1U << 9)) != 0U) {
                return -EAGAIN;         /* arbitration lost  */
            }
            return -EIO;
        }

        if (k_uptime_get() >= deadline) {
            return -ETIMEDOUT;
        }
    }

    return 0;
}

/* ADDR is cleared by reading SR1 and then SR2. */
static void clear_addr_flag(void)
{
    volatile uint32_t tmp;

    tmp = I2C1->SR1;
    tmp = I2C1->SR2;
    (void)tmp;
}

/* Release the bus and clear error flags after a failed transfer. */
static void recover_after_error(void)
{
    I2C1->CR1 |= (1U << 9);   /* STOP */
    I2C1->CR1 &= ~(1U << 11);   /* POS */
    I2C1->CR1 |= (1U << 10);   /* ACK */
    I2C1->SR1 &= ~i2c_error_flags;
}

int my_i2c_init(void)
{
    uint32_t pclk_hz  = my_clock_pclk1();      /* real APB1 clock */
    uint32_t pclk_mhz = pclk_hz / 1000000U;
    uint32_t ccr;

    if ((pclk_mhz < 2U) || (pclk_mhz > 50U)) {
        return -EINVAL;
    }

    /* PB6 / PB7 = AF4 (I2C1). The GPIO driver enables the GPIOB clock. */
    my_gpio_set_alternate_function(MY_GPIOB, 6U, 4U);
    my_gpio_set_alternate_function(MY_GPIOB, 7U, 4U);

    /* I2C needs open-drain outputs with external pull-ups. */
    my_gpio_set_output_type(MY_GPIOB, 6U, 1U);
    my_gpio_set_output_type(MY_GPIOB, 7U, 1U);

    /* Enable the I2C1 clock and reset the peripheral to a known state. */
    RCC->APB1ENR |= (1U << 21);   /* I2C1EN */
    (void)RCC->APB1ENR;
    RCC->APB1RSTR |= (1U << 21);   /* I2C1RST */
    RCC->APB1RSTR &= ~(1U << 21);   /* I2C1RST */

    I2C1->CR1 = 0U;
    I2C1->CR2 = pclk_mhz;                   /* FREQ = APB1 clock in MHz */

    /* Standard mode 100 kHz: CCR = PCLK1 / (2 * 100 kHz). */
    ccr = pclk_hz / (2U * 100000U);
    if (ccr < 4U) {
        ccr = 4U;
    }
    I2C1->CCR   = ccr;
    I2C1->TRISE = pclk_mhz + 1U;            /* max rise time 1000 ns */

    I2C1->CR1 = (1U << 0);   /* PE */
    I2C1->CR1 |= (1U << 10);   /* ACK */

    return 0;
}

int my_i2c_start(void)
{
    int ret;

    I2C1->CR1 &= ~(1U << 11);   /* POS */
    I2C1->CR1 |= (1U << 10);   /* ACK */
    I2C1->CR1 |= (1U << 8);   /* START */

    ret = wait_sr1((1U << 0));   /* SB */
    if (ret != 0) {
        recover_after_error();
    }
    return ret;
}

void my_i2c_stop(void)
{
    I2C1->CR1 |= (1U << 9);   /* STOP */
}

int my_i2c_write_address(uint8_t seven_bit_address, uint8_t read)
{
    int ret;

    /* Reading SR1 (done in wait_sr1 / start) then writing DR clears SB. */
    I2C1->DR = (uint32_t)(((uint32_t)seven_bit_address << 1U) | (read ? 1U : 0U));

    ret = wait_sr1((1U << 1));   /* ADDR */
    if (ret != 0) {
        recover_after_error();
        return ret;
    }

    /* For a receive transfer, ADDR must stay set: my_i2c_read_bytes() has to
     * program ACK/POS first and only then clear ADDR (RM0090 I2C master
     * receiver sequence for 1 and 2 byte reads). */
    if (read == 0U) {
        clear_addr_flag();
    }

    return 0;
}

int my_i2c_write_data(uint8_t data)
{
    int ret = wait_sr1((1U << 7));   /* TXE */

    if (ret != 0) {
        recover_after_error();
        return ret;
    }

    I2C1->DR = data;

    ret = wait_sr1((1U << 2));   /* BTF */
    if (ret != 0) {
        recover_after_error();
    }

    return ret;
}

int my_i2c_write_register_address(uint8_t reg)
{
    return my_i2c_write_data(reg);
}

/*
 * Master receive with the exact ACK/NACK/STOP sequence required by the
 * STM32F4 I2C peripheral (RM0090). ADDR is still set when this is called.
 */
int my_i2c_read_bytes(uint8_t *data, uint32_t length)
{
    int ret;

    if ((data == NULL) || (length == 0U)) {
        return -EINVAL;
    }

    if (length == 1U) {
        I2C1->CR1 &= ~(1U << 10);   /* ACK */
        clear_addr_flag();
        I2C1->CR1 |= (1U << 9);   /* STOP */

        ret = wait_sr1((1U << 6));   /* RXNE */
        if (ret != 0) {
            recover_after_error();
            return ret;
        }
        data[0] = (uint8_t)I2C1->DR;

    } else if (length == 2U) {
        I2C1->CR1 |= (1U << 11);   /* POS */
        I2C1->CR1 &= ~(1U << 10);   /* ACK */
        clear_addr_flag();

        ret = wait_sr1((1U << 2));   /* BTF */
        if (ret != 0) {
            recover_after_error();
            return ret;
        }
        I2C1->CR1 |= (1U << 9);   /* STOP */
        data[0] = (uint8_t)I2C1->DR;
        data[1] = (uint8_t)I2C1->DR;

    } else {
        uint32_t index = 0U;
        uint32_t remaining = length;

        I2C1->CR1 &= ~(1U << 11);   /* POS */
        I2C1->CR1 |= (1U << 10);   /* ACK */
        clear_addr_flag();

        /* Receive normally until exactly three bytes remain. */
        while (remaining > 3U) {
            ret = wait_sr1((1U << 6));   /* RXNE */
            if (ret != 0) {
                recover_after_error();
                return ret;
            }
            data[index++] = (uint8_t)I2C1->DR;
            remaining--;
        }

        /* N-2 in DR, N-1 in shift register: wait BTF, NACK the last byte. */
        ret = wait_sr1((1U << 2));   /* BTF */
        if (ret != 0) {
            recover_after_error();
            return ret;
        }
        I2C1->CR1 &= ~(1U << 10);   /* ACK */
        data[index++] = (uint8_t)I2C1->DR;

        /* Wait BTF again, then STOP and read the last two bytes. */
        ret = wait_sr1((1U << 2));   /* BTF */
        if (ret != 0) {
            recover_after_error();
            return ret;
        }
        I2C1->CR1 |= (1U << 9);   /* STOP */
        data[index++] = (uint8_t)I2C1->DR;
        data[index]   = (uint8_t)I2C1->DR;
    }

    /* Default state for the next transfer. */
    I2C1->CR1 &= ~(1U << 11);   /* POS */
    I2C1->CR1 |= (1U << 10);   /* ACK */

    return 0;
}
