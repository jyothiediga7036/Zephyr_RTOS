#ifndef BUS_CLOCKS_H
#define BUS_CLOCKS_H

/*
 * Bus clocks, read from the RCC registers at run time, so they match what
 * the chip is actually running at (HSI 16 MHz by default, or the PLL if
 * Zephyr set it up). They are used for the USART2 baud rate, the I2C1
 * timing and the start-up "HCLK= PCLK1= PCLK2=" line.
 *
 * This is the same calculation as the former clock driver, kept in this
 * header only: there is no separate clock source file in the project.
 */

#include <stdint.h>
#include <stm32f4xx.h>
#include <zephyr/devicetree.h>

#define BUS_HSI_HZ      16000000U

/* HSE crystal frequency: from the board devicetree, else 8 MHz. */
#if DT_NODE_HAS_PROP(DT_NODELABEL(clk_hse), clock_frequency)
#define BUS_HSE_HZ      DT_PROP(DT_NODELABEL(clk_hse), clock_frequency)
#else
#define BUS_HSE_HZ      8000000U
#endif

/* SYSCLK: SWS[3:2] 0 = HSI, 1 = HSE, 2 = PLL. */
static inline uint32_t bus_sysclk_hz(void)
{
    uint32_t sws = (RCC->CFGR >> 2) & 3U;

    if (sws == 0U) {
        return BUS_HSI_HZ;
    }
    if (sws == 1U) {
        return BUS_HSE_HZ;
    }
    {
        uint32_t cfg = RCC->PLLCFGR;
        uint32_t src = ((cfg >> 22) & 1U) ? BUS_HSE_HZ : BUS_HSI_HZ; /* PLLSRC */
        uint32_t m   = cfg & 0x3FU;                                   /* PLLM   */
        uint32_t n   = (cfg >> 6) & 0x1FFU;                           /* PLLN   */
        uint32_t p   = (((cfg >> 16) & 3U) + 1U) * 2U;                /* PLLP   */

        if (m == 0U) {
            return BUS_HSI_HZ;
        }
        return (src / m) * n / p;
    }
}

/* HCLK: HPRE[7:4] divides SYSCLK. */
static inline uint32_t bus_hclk_hz(void)
{
    uint32_t hpre = (RCC->CFGR >> 4) & 0xFU;
    static const uint8_t shift[8] = {1U, 2U, 3U, 4U, 6U, 7U, 8U, 9U};

    if (hpre < 8U) {
        return bus_sysclk_hz();
    }
    return bus_sysclk_hz() >> shift[hpre - 8U];
}

/* APB1 (USART2, I2C1): PPRE1[12:10]. */
static inline uint32_t bus_pclk1_hz(void)
{
    uint32_t ppre = (RCC->CFGR >> 10) & 7U;

    if (ppre < 4U) {
        return bus_hclk_hz();
    }
    return bus_hclk_hz() >> (ppre - 3U);
}

/* APB2 (SPI1, ADC1): PPRE2[15:13]. */
static inline uint32_t bus_pclk2_hz(void)
{
    uint32_t ppre = (RCC->CFGR >> 13) & 7U;

    if (ppre < 4U) {
        return bus_hclk_hz();
    }
    return bus_hclk_hz() >> (ppre - 3U);
}

#endif /* BUS_CLOCKS_H */
