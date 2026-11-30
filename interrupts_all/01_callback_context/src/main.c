/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

/* The callback records context. Only main prints the result. */
K_SEM_DEFINE(expired, 0, 1);
static bool callback_was_isr;
static bool work_was_isr;
static void work_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    work_was_isr = k_is_in_isr();
    k_sem_give(&expired); /* Publishes the stored result to main. */
}
K_WORK_DEFINE(job, work_handler);
static void timer_handler(struct k_timer *timer)
{
    ARG_UNUSED(timer);
    callback_was_isr = k_is_in_isr();
    (void)k_work_submit(&job);
}
K_TIMER_DEFINE(timer, timer_handler, NULL);
int main(void)
{
    printk("main ISR context: %d\n", k_is_in_isr());
    k_timer_start(&timer, K_MSEC(100), K_NO_WAIT);
    int ret = k_sem_take(&expired, K_SECONDS(2));
    if (ret != 0) { return ret; }
    printk("timer ISR context: %d, work ISR context: %d\n",
           callback_was_isr, work_was_isr);
    return 0;
}
