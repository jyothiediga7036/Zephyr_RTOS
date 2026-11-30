/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
enum source_id { SOURCE_TIMER, SOURCE_BUTTON };
struct event { uint32_t source; uint32_t sequence; uint32_t ms; };
K_MSGQ_DEFINE(events, sizeof(struct event), 16, 4);
static atomic_t timer_seq, button_seq, dropped;
static void send_event(enum source_id source, atomic_t *counter)
{
    struct event e = { .source = source,
        .sequence = (uint32_t)atomic_inc(counter) + 1U,
        .ms = k_uptime_get_32() };
    if (k_msgq_put(&events, &e, K_NO_WAIT) != 0) { atomic_inc(&dropped); }
}
static void timer_expired(struct k_timer *timer)
{
    ARG_UNUSED(timer); send_event(SOURCE_TIMER, &timer_seq);
}
K_TIMER_DEFINE(timer, timer_expired, NULL);
#if DT_NODE_HAS_STATUS_OKAY(DT_ALIAS(sw0))
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios);
static struct gpio_callback cb;
static void button_cb(const struct device *port, struct gpio_callback *callback,
                      gpio_port_pins_t pins)
{
    ARG_UNUSED(port); ARG_UNUSED(callback); ARG_UNUSED(pins);
    send_event(SOURCE_BUTTON, &button_seq);
}
static int setup_button(void)
{
    if (!gpio_is_ready_dt(&button)) { return -ENODEV; }
    int ret = gpio_pin_configure_dt(&button, GPIO_INPUT);
    if (ret < 0) { return ret; }
    gpio_init_callback(&cb, button_cb, BIT(button.pin));
    ret = gpio_add_callback(button.port, &cb);
    if (ret < 0) { return ret; }
    return gpio_pin_interrupt_configure_dt(&button, GPIO_INT_EDGE_TO_ACTIVE);
}
#else
static int setup_button(void) { return 0; } /* Timer-only mode is useful too. */
#endif
int main(void)
{
    int ret = setup_button();
    if (ret < 0) { return ret; }
    k_timer_start(&timer, K_SECONDS(1), K_SECONDS(1));
    while (1) {
        struct event e;
        ret = k_msgq_get(&events, &e, K_FOREVER);
        if (ret == 0) {
            printk("source=%u sequence=%u delay_ms=%u dropped=%ld\n",
                   e.source, e.sequence, k_uptime_get_32() - e.ms,
                   (long)atomic_get(&dropped));
        }
    }
}
