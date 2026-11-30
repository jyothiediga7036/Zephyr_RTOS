/* SPDX-License-Identifier: Apache-2.0 */
#ifndef TECHDHABA_RX_POOL_H_
#define TECHDHABA_RX_POOL_H_
#include <stdbool.h>
#include <stdint.h>
/* Caller serializes all access. One bit means one driver-owned RX buffer. */
struct td_rx_pool { uint32_t busy; };
static inline int td_rx_claim(struct td_rx_pool *pool)
{
    for (int i = 0; i < 2; ++i) {
        uint32_t bit = UINT32_C(1) << i;
        if ((pool->busy & bit) == 0U) { pool->busy |= bit; return i; }
    }
    return -1;
}
static inline bool td_rx_release(struct td_rx_pool *pool, int i)
{
    if (i < 0 || i >= 2) { return false; }
    uint32_t bit = UINT32_C(1) << i;
    if ((pool->busy & bit) == 0U) { return false; }
    pool->busy &= ~bit;
    return true;
}
#endif
