/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

static atomic_t pending;
static atomic_t submit_errors;
static void report(struct k_work *work)
{
    ARG_UNUSED(work);
    /* Exchange takes one snapshot and resets the pending count atomically. */
    long batch = (long)atomic_set(&pending, 0);
    if (batch > 0) { printk("Work handler processes %ld events\n", batch); }
}
K_WORK_DEFINE(report_work, report);
static void expired(struct k_timer *timer)
{
    ARG_UNUSED(timer);
    atomic_inc(&pending);
    if (k_work_submit(&report_work) < 0) { atomic_inc(&submit_errors); }
}
K_TIMER_DEFINE(source, expired, NULL);
int main(void)
{
    k_timer_start(&source, K_MSEC(100), K_MSEC(100));
    k_msleep(1500);
    k_timer_stop(&source);
    /* This teaching example uses one CPU. The source is now stopped. */
    static struct k_work_sync sync;
    (void)k_work_flush(&report_work, &sync);
    printk("Unprocessed=%ld submit_errors=%ld\n",
           (long)atomic_get(&pending), (long)atomic_get(&submit_errors));
    return 0;
}
