/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/sys/atomic.h>
#include <zephyr/sys/printk.h>
#include <errno.h>
#define UART_NODE DT_ALIAS(uartlab)
#if !DT_NODE_HAS_STATUS_OKAY(UART_NODE)
#error "Provide a real enabled uartlab alias in your board overlay"
#endif
static const struct device *const uart = DEVICE_DT_GET(UART_NODE);

K_MSGQ_DEFINE(rx_bytes, sizeof(uint8_t), 128, 1);
static atomic_t dropped;

static void uart_isr(const struct device *dev, void *user_data)
{
    ARG_UNUSED(user_data);
    if (!uart_irq_update(dev)) { return; }
    if (uart_irq_rx_ready(dev)) {
        uint8_t buffer[16];
        int n;
        do {
            n = uart_fifo_read(dev, buffer, sizeof(buffer));
            for (int i = 0; i < n; ++i) {
                if (k_msgq_put(&rx_bytes, &buffer[i], K_NO_WAIT) != 0) {
                    atomic_inc(&dropped);
                }
            }
        } while (n == sizeof(buffer)); /* Drain available RX data. */
    }
}

int main(void)
{
    if (!device_is_ready(uart)) { return -ENODEV; }
    int ret = uart_irq_callback_user_data_set(uart, uart_isr, NULL);
    if (ret != 0) {
        printk("IRQ callback setup failed: %d\n", ret);
        return ret;
    }
    uart_irq_rx_enable(uart);
    printk("Lab 5: IRQ RX, thread TX echo\n");
    while (1) {
        uint8_t byte;
        ret = k_msgq_get(&rx_bytes, &byte, K_SECONDS(1));
        if (ret == 0) {
            uart_poll_out(uart, byte);
        } else {
            printk("RX queue drops=%ld\n", (long)atomic_get(&dropped));
        }
    }
}
