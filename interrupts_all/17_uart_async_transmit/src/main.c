/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#if !DT_NODE_HAS_STATUS_OKAY(DT_ALIAS(uartlab))
#error "Provide a real, enabled uartlab alias in app.overlay"
#endif
static const struct device *const uart = DEVICE_DT_GET(DT_ALIAS(uartlab));

/* Keep this persistent RAM buffer unchanged until the driver completes. */
static uint8_t message[] __aligned(4) = "TechDhaba async TX\r\n";
K_SEM_DEFINE(completed, 0, 1);
static atomic_t result;
static atomic_t sent;
static void uart_event(const struct device *dev, struct uart_event *evt, void *user)
{
    ARG_UNUSED(dev); ARG_UNUSED(user);
    if (evt->type == UART_TX_DONE || evt->type == UART_TX_ABORTED) {
        atomic_set(&sent, (atomic_val_t)evt->data.tx.len);
        atomic_set(&result, evt->type == UART_TX_DONE ? 0 : -EIO);
        k_sem_give(&completed);
    }
}
int main(void)
{
    if (!device_is_ready(uart)) { return -ENODEV; }
    int ret = uart_callback_set(uart, uart_event, NULL);
    if (ret != 0) { printk("Async callback setup: %d\n", ret); return ret; }
    ret = uart_tx(uart, message, sizeof(message) - 1U, SYS_FOREVER_US);
    if (ret != 0) { return ret; }
    ret = k_sem_take(&completed, K_SECONDS(3));
    if (ret != 0) {
        int abort_ret = uart_tx_abort(uart);
        printk("TX wait timed out, abort result=%d\n", abort_ret);
        ret = k_sem_take(&completed, K_SECONDS(1));
        if (ret != 0) { return -ETIMEDOUT; }
    }
    printk("Async TX result=%ld bytes=%ld\n",
           (long)atomic_get(&result), (long)atomic_get(&sent));
    return (int)atomic_get(&result);
}
