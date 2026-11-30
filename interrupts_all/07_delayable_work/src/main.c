/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

K_SEM_DEFINE(done, 0, 1);
static void handler(struct k_work *work)
{
    ARG_UNUSED(work);
    printk("Delayed handler runs at %lld ms\n", (long long)k_uptime_get());
    k_sem_give(&done);
}
K_WORK_DELAYABLE_DEFINE(delayed, handler);
int main(void)
{
    int ret = k_work_schedule(&delayed, K_SECONDS(1));
    if (ret < 0) { return ret; }
    k_msleep(100);
    ret = k_work_reschedule(&delayed, K_MSEC(250));
    if (ret < 0) { return ret; }
    /* Work becomes eligible about 250 ms after the reschedule. */
    return k_sem_take(&done, K_SECONDS(2));
}
