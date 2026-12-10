#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>

/* Get sensor pin (PA1) from zephyr,user node in app.overlay */
#define ZEPHYR_USER_NODE DT_PATH(zephyr_user)
static const struct gpio_dt_spec sensor = GPIO_DT_SPEC_GET(ZEPHYR_USER_NODE, sensor_gpios);

/* Get onboard LED (PD12 on stm32f4_disco) */
#define LED0_NODE DT_ALIAS(led0)
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);

int main(void)
{
    int ret;

    /* Check if GPIO ports are ready */
    if (!gpio_is_ready_dt(&sensor) || !gpio_is_ready_dt(&led)) {
        printk("Error: GPIO device not ready\n");
        return 0;
    }

    /* Configure PA1 as input and onboard LED as output */
    ret = gpio_pin_configure_dt(&sensor, GPIO_INPUT);
    if (ret < 0) {
        printk("Error: Failed to configure sensor pin\n");
        return 0;
    }

    ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
    if (ret < 0) {
        printk("Error: Failed to configure LED pin\n");
        return 0;
    }

    printk("Flying Fish sensor monitoring started on PA1...\n");

    while (1) {
        /* Returns 1 when triggered (PA1 is LOW), 0 when normal */
        int triggered = gpio_pin_get_dt(&sensor);

        if (triggered > 0) {
            gpio_pin_set_dt(&led, 1);
            printk("Alert: Temperature threshold exceeded!\n");
        } else if (triggered == 0) {
            gpio_pin_set_dt(&led, 0);
        }

        k_msleep(200);
    }

    return 0;
}

