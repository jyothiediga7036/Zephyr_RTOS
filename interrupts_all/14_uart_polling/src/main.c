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

int main(void)
{
    if (!device_is_ready(uart)) { return -ENODEV; }
    printk("Lab 4: polling echo uses the uartlab controller\n");
    while (1) {
        uint8_t byte;
        int ret = uart_poll_in(uart, &byte);
        if (ret == 0) {
            uart_poll_out(uart, byte); /* Blocking transmit of one byte. */
        } else if (ret == -1) {
            k_msleep(1); /* Avoid an empty busy polling loop. */
        } else {
            printk("uart_poll_in failed: %d\n", ret);
            return ret;
        }
    }
}
