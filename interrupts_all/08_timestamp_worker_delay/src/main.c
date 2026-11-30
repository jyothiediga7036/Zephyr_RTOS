/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

K_SEM_DEFINE(ready, 0, 1);
static uint32_t produced_cycles;
static void expired(struct k_timer *timer)
{
    ARG_UNUSED(timer);
    produced_cycles = k_cycle_get_32();
    k_sem_give(&ready); /* Orders the timestamp before the reader. */
}
K_TIMER_DEFINE(source, expired, NULL);
int main(void)
{
    k_timer_start(&source, K_MSEC(100), K_NO_WAIT);
    int ret = k_sem_take(&ready, K_SECONDS(2));
    if (ret != 0) { return ret; }
    uint32_t received_cycles = k_cycle_get_32();
    uint32_t delta = received_cycles - produced_cycles;
    printk("Handoff cycles=%u approximate_us=%u\n", delta,
           k_cyc_to_us_floor32(delta));
    return 0;
}
