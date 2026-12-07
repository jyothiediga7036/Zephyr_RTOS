#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/rtc.h>
#include <zephyr/sys/printk.h>

/* Set to 1 only when you want to initialize the RTC.
 * Change to 0 after the first successful initialization.
 */
#define SET_RTC_TIME 1

int main(void)
{
    const struct device *rtc_dev =
        DEVICE_DT_GET(DT_NODELABEL(rtc));

    struct rtc_time time;

    int ret;

    printk("\nSTM32F407 Internal RTC Test\n");

    /* Check RTC device */
    if (!device_is_ready(rtc_dev)) {
        printk("RTC device is not ready!\n");
        return 0;
    }

    printk("RTC device is ready!\n");

    /* Initialize RTC */
#if SET_RTC_TIME

    struct rtc_time initial_time = {
        .tm_sec   = 0,
        .tm_min   = 17,
        .tm_hour  = 17,

        .tm_mday  = 7,
        .tm_mon   = 11,
        .tm_year  = 126,

        .tm_wday  = 1,
        .tm_yday  = -1,
        .tm_isdst = -1,
        .tm_nsec  = 0
    };

    ret = rtc_set_time(rtc_dev, &initial_time);

    if (ret != 0) {
        printk("RTC initialization failed: %d\n", ret);
        return 0;
    }

    printk("RTC time initialized successfully!\n");

#endif

    /* Continuously read RTC */
    while (1)
    {
        ret = rtc_get_time(rtc_dev, &time);

        if (ret == 0)
        {
            printk("\nDate: %04d-%02d-%02d\n",
                   time.tm_year + 1900,
                   time.tm_mon + 1,
                   time.tm_mday);

            printk("Time: %02d:%02d:%02d\n",
                   time.tm_hour,
                   time.tm_min,
                   time.tm_sec);
        }
        else
        {
            printk("RTC read failed: %d\n", ret);
        }

        k_sleep(K_SECONDS(1));
    }

    return 0;
}
