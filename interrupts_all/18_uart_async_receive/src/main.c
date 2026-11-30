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

#include <string.h>
#include "rx_pool.h"
#define DMA_BUFFER_SIZE 128
#define CHUNK_SIZE 32
/* DMA support, accessible RAM and cache coherency remain target contracts. */
static uint8_t rx_buffer[2][DMA_BUFFER_SIZE] __aligned(4);
struct chunk { uint8_t len; uint8_t bytes[CHUNK_SIZE]; };
K_MSGQ_DEFINE(chunks, sizeof(struct chunk), 8, 4);
static struct td_rx_pool pool;
static struct k_spinlock pool_lock;
static atomic_t disabled;
static atomic_t dropped;
static atomic_t errors;

static int claim_buffer(void)
{
    k_spinlock_key_t key = k_spin_lock(&pool_lock);
    int i = td_rx_claim(&pool);
    k_spin_unlock(&pool_lock, key);
    return i;
}
static void release_buffer(int i)
{
    k_spinlock_key_t key = k_spin_lock(&pool_lock);
    bool ok = td_rx_release(&pool, i);
    k_spin_unlock(&pool_lock, key);
    if (!ok) { atomic_inc(&errors); }
}
static void copy_ready_range(const uint8_t *src, size_t length)
{
    while (length > 0U) {
        struct chunk c = {0};
        size_t n = MIN(length, sizeof(c.bytes));
        c.len = (uint8_t)n;
        memcpy(c.bytes, src, n);
        /* The queue owns its copy. It never retains the driver buffer. */
        if (k_msgq_put(&chunks, &c, K_NO_WAIT) != 0) {
            atomic_add(&dropped, (atomic_val_t)n);
        }
        src += n; length -= n;
    }
}
static void uart_event(const struct device *dev, struct uart_event *evt, void *user)
{
    ARG_UNUSED(user);
    switch (evt->type) {
    case UART_RX_RDY:
        copy_ready_range(evt->data.rx.buf + evt->data.rx.offset,
                         evt->data.rx.len);
        break;
    case UART_RX_BUF_REQUEST: {
        int i = claim_buffer();
        if (i >= 0) {
            /* No spinlock is held while calling back into the driver. */
            int ret = uart_rx_buf_rsp(dev, rx_buffer[i], sizeof(rx_buffer[i]));
            if (ret != 0) { release_buffer(i); atomic_inc(&errors); }
        } else { atomic_inc(&errors); }
        break;
    }
    case UART_RX_BUF_RELEASED:
        if (evt->data.rx_buf.buf == rx_buffer[0]) { release_buffer(0); }
        else if (evt->data.rx_buf.buf == rx_buffer[1]) { release_buffer(1); }
        else { atomic_inc(&errors); }
        break;
    case UART_RX_STOPPED:
        atomic_inc(&errors); /* The normal release/disabled sequence follows. */
        break;
    case UART_RX_DISABLED:
        atomic_set(&disabled, 1); /* A thread will attempt to restart RX. */
        break;
    default:
        break;
    }
}
static int start_rx(void)
{
    int i = claim_buffer();
    if (i < 0) { return -ENOMEM; }
    int ret = uart_rx_enable(uart, rx_buffer[i], sizeof(rx_buffer[i]), 50000);
    /* The timeout argument is microseconds, not a K_MSEC timeout object. */
    if (ret != 0) { release_buffer(i); }
    return ret;
}
int main(void)
{
    if (!device_is_ready(uart)) { return -ENODEV; }
    int ret = uart_callback_set(uart, uart_event, NULL);
    if (ret != 0) { return ret; }
    ret = start_rx();
    if (ret != 0) { printk("RX enable failed: %d\n", ret); return ret; }
    while (1) {
        struct chunk c;
        ret = k_msgq_get(&chunks, &c, K_MSEC(100));
        if (ret == 0) {
            printk("RX copied %u bytes:", c.len);
            for (unsigned int i = 0; i < c.len; ++i) { printk(" %02x", c.bytes[i]); }
            printk("\n");
        }
        if (atomic_set(&disabled, 0) != 0) {
            ret = start_rx();
            if (ret != 0) { printk("RX restart failed: %d\n", ret); return ret; }
        }
        if (ret != 0) {
            printk("dropped_bytes=%ld errors=%ld\n",
                   (long)atomic_get(&dropped), (long)atomic_get(&errors));
        }
    }
}
