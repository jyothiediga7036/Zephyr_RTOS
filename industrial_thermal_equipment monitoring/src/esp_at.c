#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/sys/ring_buffer.h>
#include <zephyr/sys/printk.h>

#include <errno.h>
#include <string.h>

#include "esp_at.h"

static const struct device *const esp_uart = DEVICE_DT_GET(DT_ALIAS(esp_uart));



RING_BUF_DECLARE(rx_rb, 512);

static void uart_isr(const struct device *dev, void *user)
{
	uint8_t b[32];

	(void)user;

	while (uart_irq_update(dev) && uart_irq_is_pending(dev)) 
	{
		if (uart_irq_rx_ready(dev)) 
		{
			int n = uart_fifo_read(dev, b, sizeof(b));

			if (n > 0) {
				ring_buf_put(&rx_rb, b, n);
			}
		}
	}
}

int esp_at_init(void)
{
	if (!device_is_ready(esp_uart)) 
	{
		return -ENODEV;
	}

	uart_irq_callback_user_data_set(esp_uart, uart_isr, NULL);
	uart_irq_rx_enable(esp_uart);
	return 0;
}

#define RESP_SIZE 1024

static char resp[RESP_SIZE];
static size_t resp_len;

// Move bytes from the ring buffer into resp, keeping the newest data. 
static void pump(void)
{
	uint8_t b;

	while (ring_buf_get(&rx_rb, &b, 1) == 1) 
	{
		if (resp_len >= RESP_SIZE - 1) 
		{
			memmove(resp, resp + RESP_SIZE / 2, RESP_SIZE / 2);
			resp_len = RESP_SIZE / 2;
		}
		resp[resp_len++] = (char)b;
	}
	resp[resp_len] = '\0';
}

static void resp_clear(void)
{
	uint8_t b;

	while (ring_buf_get(&rx_rb, &b, 1) == 1) 
	{
	}
	resp_len = 0;
	resp[0] = '\0';
}

// Index of needle in the reply, or -1. 

static int find(const char *needle)
{
	size_t n = strlen(needle);

	for (size_t i = 0; i + n <= resp_len; i++) 
	{
		if (memcmp(resp + i, needle, n) == 0) 
		{
			return (int)i;
		}
	}
	return -1;
}

static int wait_for(const char *ok, const char *bad, int timeout_ms)
{
	int64_t end = k_uptime_get() + timeout_ms;

	do {
		pump();
		if (ok && find(ok) >= 0) 
		{
			return 1;
		}
		if (bad && find(bad) >= 0) 
		{
			return -1;
		}
		k_msleep(5);
	} while (k_uptime_get() < end);

	return 0;
}


int esp_at_cmd(const char *cmd, const char *ok, const char *bad, int timeout_ms)
{
	resp_clear();

	for (const char *p = cmd; *p != '\0'; p++) 
	{
		uart_poll_out(esp_uart, (unsigned char)*p);
	}
	uart_poll_out(esp_uart, '\r');
	uart_poll_out(esp_uart, '\n');

	return wait_for(ok, bad, timeout_ms);
}

bool esp_at_send_data(const char *data, size_t len)
{
	resp_clear();

	for (size_t i = 0; i < len; i++) 
	{
		uart_poll_out(esp_uart, (unsigned char)data[i]);
	}

	return wait_for("SEND OK", "ERROR", 5000) == 1;
}

bool esp_at_contains(const char *text)
{
	pump();
	return find(text) >= 0;
}

void esp_at_dump(void)
{
	pump();

	printk("ESP reply: ");
	for (size_t i = 0; i < resp_len; i++) 
	{
		char c = resp[i];

		if (c == '\r') 
		{
			continue;
		}
		if (c == '\n') {
			printk("|");
		}
		else if (c >= 32 && c < 127) 
		{
			printk("%c", c);
		}
		else 
		{
			printk(".");
		}
	}
	printk("\n");
}
