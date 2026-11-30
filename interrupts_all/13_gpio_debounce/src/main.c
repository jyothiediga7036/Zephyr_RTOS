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
#define QUIET_MS 30U
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios);
static struct gpio_callback cb;
static struct k_spinlock state_lock;
static uint32_t last_edge_ms, generation;
static int stable_state; /* Only setup and the workqueue worker update this. */

static void settled(struct k_work *work);
K_WORK_DELAYABLE_DEFINE(debounce, settled);
static void button_cb(const struct device *port, struct gpio_callback *callback,
                      gpio_port_pins_t pins)
{
    ARG_UNUSED(port); ARG_UNUSED(callback); ARG_UNUSED(pins);
    k_spinlock_key_t key = k_spin_lock(&state_lock);
    last_edge_ms = k_uptime_get_32();
    ++generation;
    k_spin_unlock(&state_lock, key);
    (void)k_work_reschedule(&debounce, K_MSEC(QUIET_MS));
}
static void settled(struct k_work *work)
{
    ARG_UNUSED(work);
    k_spinlock_key_t key = k_spin_lock(&state_lock);
    uint32_t stamp = last_edge_ms;
    uint32_t before = generation;
    k_spin_unlock(&state_lock, key);
    uint32_t elapsed = k_uptime_get_32() - stamp;
    if (elapsed < QUIET_MS) {
        (void)k_work_reschedule(&debounce, K_MSEC(QUIET_MS - elapsed));
        return;
    }
    int state = gpio_pin_get_dt(&button); /* Outside the spinlock. */
    if (state < 0) { printk("GPIO read failed: %d\n", state); return; }
    key = k_spin_lock(&state_lock);
    bool unchanged = generation == before;
    bool changed = unchanged && state != stable_state;
    if (changed) { stable_state = state; }
    k_spin_unlock(&state_lock, key);
    if (!unchanged) {
        (void)k_work_reschedule(&debounce, K_MSEC(QUIET_MS));
    } else if (changed) {
        printk("Accepted logical state=%d generation=%u\n", state, before);
    }
}
int main(void)
{
    if (!gpio_is_ready_dt(&button)) { return -ENODEV; }
    int ret = gpio_pin_configure_dt(&button, GPIO_INPUT);
    if (ret < 0) { return ret; }
    stable_state = gpio_pin_get_dt(&button);
    if (stable_state < 0) { return stable_state; }
    last_edge_ms = k_uptime_get_32();
    gpio_init_callback(&cb, button_cb, BIT(button.pin));
    ret = gpio_add_callback(button.port, &cb);
    if (ret < 0) { return ret; }
    ret = gpio_pin_interrupt_configure_dt(&button, GPIO_INT_EDGE_BOTH);
    if (ret < 0) { (void)gpio_remove_callback(button.port, &cb); return ret; }
    (void)k_work_reschedule(&debounce, K_MSEC(QUIET_MS));
    return 0; /* The persistent callback and work objects remain alive. */
}
