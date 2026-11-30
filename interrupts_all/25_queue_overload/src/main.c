/* SPDX-License-Identifier: Apache-2.0 */
/* Synthetic timer events. No external interrupt or GPIO is required. */
#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>
#include <zephyr/sys/printk.h>

#define TIMER_MS 10
#define WORKER_MS 100

struct event {
    uint32_t sequence;
    uint32_t time_ms;
};
K_MSGQ_DEFINE(events, sizeof(struct event), 8, 4);
static atomic_t dropped;
static uint32_t next_sequence; /* Only the timer expiry handler writes this. */

static void expired(struct k_timer *timer)
{
    ARG_UNUSED(timer);
    struct event e = {
        .sequence = ++next_sequence,
        .time_ms = k_uptime_get_32(),
    };
    /* This callback runs in system clock interrupt context. Never wait here. */
    if (k_msgq_put(&events, &e, K_NO_WAIT) != 0) {
        atomic_inc(&dropped);
    }
}
K_TIMER_DEFINE(tick, expired, NULL);

int main(void)
{
    printk("Lab 1: timer events, period=%d ms\n", TIMER_MS);
    k_timer_start(&tick, K_MSEC(TIMER_MS), K_MSEC(TIMER_MS));
    for (int i = 0; i < 20; ++i) {
        struct event e;
        int ret = k_msgq_get(&events, &e, K_SECONDS(5));
        if (ret != 0) {
            printk("No event within timeout: %d\n", ret);
            break;
        }
        uint32_t delay = k_uptime_get_32() - e.time_ms;
        printk("seq=%u time_ms=%u worker_delay_ms=%u dropped=%ld\n",
               e.sequence, e.time_ms, delay, (long)atomic_get(&dropped));
        if (WORKER_MS > 0) {
            k_msleep(WORKER_MS);
        }
    }
    k_timer_stop(&tick);
    printk("Lab finished. dropped=%ld\n", (long)atomic_get(&dropped));
    return 0;
}
