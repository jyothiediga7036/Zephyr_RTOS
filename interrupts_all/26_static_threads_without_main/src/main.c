/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

/* Zephyr supplies a fallback main. These declarations register the workers. */
static void worker(void *name, void *unused2, void *unused3)
{
    ARG_UNUSED(unused2); ARG_UNUSED(unused3);
    for (int i = 0; i < 4; ++i) {
        printk("Worker %s iteration %d\n", (const char *)name, i);
        k_msleep(100);
    }
}
K_THREAD_DEFINE(worker_a, 2048, worker, "A", NULL, NULL, 5, 0, 0);
K_THREAD_DEFINE(worker_b, 2048, worker, "B", NULL, NULL, 5, 0, 0);
/* No application main() is required for these registered threads. */
