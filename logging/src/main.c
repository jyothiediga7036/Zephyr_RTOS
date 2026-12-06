#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(motor, LOG_LEVEL_DBG);

void main(void)
{
    int temperature = 65;
    int voltage = 12;
    int current = 3;
    int speed = 1500;

    LOG_INF("Motor monitoring started");

    LOG_INF("Temperature: %d C", temperature);
    LOG_INF("Voltage: %d V", voltage);
    LOG_INF("Current: %d A", current);
    LOG_INF("Motor speed: %d RPM", speed);

    if (temperature > 60) {
        LOG_ERR("High temperature detected: %d C", temperature);
    }

    if (current > 5) {
        LOG_ERR("Overcurrent detected: %d A", current);
    }

    LOG_DBG("Motor monitoring initialization completed");

    while (1) {
        k_sleep(K_SECONDS(1));
    }
}
