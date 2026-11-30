/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

/* No expiry function is required when a thread reads timer status. */
K_TIMER_DEFINE(deadline, NULL, NULL);
int main(void)
{
    printk("Start one-shot deadline\n");
    k_timer_start(&deadline, K_MSEC(500), K_NO_WAIT);
    uint32_t expirations = k_timer_status_sync(&deadline);
    printk("One-shot expirations=%u\n", expirations);
    k_msleep(700);
    printk("New expirations=%u\n", k_timer_status_get(&deadline));
    return 0;
}
