/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

#include <zephyr/device.h>
#include "demo.h"
int main(void)
{
    const struct device *a = DEVICE_DT_GET(DT_NODELABEL(demo0));
    const struct device *b = DEVICE_DT_GET(DT_NODELABEL(demo1));
    if (!device_is_ready(a) || !device_is_ready(b)) { return -ENODEV; }
    uint32_t va, vb;
    int ret = demo_read(a, &va);
    if (ret != 0) { return ret; }
    ret = demo_read(b, &vb);
    if (ret != 0) { return ret; }
    printk("Initial: demo0=%u demo1=%u\n", va, vb);
    ret = demo_write(a, 42);
    if (ret != 0) { return ret; }
    ret = demo_read(a, &va);
    if (ret != 0) { return ret; }
    ret = demo_read(b, &vb);
    if (ret != 0) { return ret; }
    printk("Updated: demo0=%u demo1=%u\n", va, vb);
    return (va == 42 && vb == 100) ? 0 : -EIO;
}
