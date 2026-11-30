/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#if !DT_NODE_HAS_STATUS_OKAY(DT_ALIAS(sw0))
#error "Define an enabled sw0 GPIO button alias"
#endif
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios);
static struct gpio_callback cb;
K_SEM_DEFINE(pressed, 0, 1);
static void button_cb(const struct device *port, struct gpio_callback *callback,
                      gpio_port_pins_t pins)
{
    ARG_UNUSED(port); ARG_UNUSED(callback); ARG_UNUSED(pins);
    k_sem_give(&pressed); /* Keep the hardware callback brief. */
}
int main(void)
{
    if (!gpio_is_ready_dt(&button)) { return -ENODEV; }
    int ret = gpio_pin_configure_dt(&button, GPIO_INPUT);
    if (ret < 0) { return ret; }
    gpio_init_callback(&cb, button_cb, BIT(button.pin));
    ret = gpio_add_callback(button.port, &cb);
    if (ret < 0) { return ret; }
    ret = gpio_pin_interrupt_configure_dt(&button, GPIO_INT_EDGE_TO_ACTIVE);
    if (ret < 0) { (void)gpio_remove_callback(button.port, &cb); return ret; }
    while (1) {
        ret = k_sem_take(&pressed, K_FOREVER);
        if (ret == 0) { printk("Worker observed active edge\n"); }
    }
}
