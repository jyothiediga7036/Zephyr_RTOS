/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

K_TIMER_DEFINE(heartbeat, NULL, NULL);
int main(void)
{
    for (int round = 0; round < 2; ++round) {
        k_timer_start(&heartbeat, K_MSEC(100), K_MSEC(300));
        for (int i = 0; i < 3; ++i) {
            uint32_t n = k_timer_status_sync(&heartbeat);
            printk("round=%d expiry_count=%u uptime=%lld\n", round, n,
                   (long long)k_uptime_get());
        }
        k_timer_stop(&heartbeat);
        printk("Stopped for 500 ms\n");
        k_msleep(500);
    }
    return 0;
}
