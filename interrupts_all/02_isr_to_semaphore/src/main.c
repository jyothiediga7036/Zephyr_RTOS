/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

K_SEM_DEFINE(ready, 0, 1);
static void expired(struct k_timer *timer)
{
    ARG_UNUSED(timer);
    k_sem_give(&ready); /* ISR-safe signal. No blocking operation. */
}
K_TIMER_DEFINE(source, expired, NULL);
int main(void)
{
    k_timer_start(&source, K_MSEC(250), K_MSEC(250));
    for (int i = 0; i < 6; ++i) {
        int ret = k_sem_take(&ready, K_SECONDS(2));
        if (ret != 0) { k_timer_stop(&source); return ret; }
        printk("Worker handles notification %d\n", i + 1);
    }
    k_timer_stop(&source);
    return 0;
}
