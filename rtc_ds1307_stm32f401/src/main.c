#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#include "i2c_stm32f407.h"
#include "rtc_ds1307.h"

/*
 * Set this to 1 for ONE initial time-setting run.
 * After the RTC has been set successfully, change it back to 0 and rebuild.
 * Otherwise, every MCU reset would overwrite the RTC time.
 */
#define RTC_SET_TIME_ON_BOOT    0

static const char *weekday_name(uint8_t day)
{
    static const char *const names[8] =
    {
        "Invalid", "Sunday", "Monday", "Tuesday",
        "Wednesday", "Thursday", "Friday", "Saturday"
    };

    if ((day < 1U) || (day > 7U))
    {
        return names[0];
    }

    return names[day];
}

int main(void)
{
    int ret;
    rtc_datetime_t now;

    printk("STM32F401RBT6 + DS1307 RTC example\n");

    /* 1. Initialize the user's register-level I2C1 driver. */
    ret = my_i2c_init();
    if (ret != 0)
    {
        printk("I2C1 initialization failed: %d\n", ret);
        return ret;
    }

    printk("I2C1 initialized. Checking DS1307...\n");

    /* 2. Check that the DS1307 responds; start oscillator if CH=1. */
    ret = rtc_init();
    if (ret != 0)
    {
        printk("DS1307 initialization/read failed: %d\n", ret);
        printk("Check power, GND, PB6/SCL, PB7/SDA and pull-ups.\n");
        return ret;
    }

    printk("DS1307 detected.\n");

#if RTC_SET_TIME_ON_BOOT
    /*
     * Example initial setting: 13-Dec-2026, 12:00:00.
     * day=0 tells the driver to calculate the weekday automatically.
     * Change these fields to the correct current local date/time before
     * enabling this block. Disable the macro again after setting the RTC.
     */
    {
        const rtc_datetime_t initial_time =
        {
            .seconds = 0U,
            .minutes = 0U,
            .hours   = 12U,
            .day     = 0U,
            .date    = 13U,
            .month   = 12U,
            .year    = 26U
        };

        ret = rtc_set_datetime(&initial_time);
        if (ret != 0)
        {
            printk("Setting RTC date/time failed: %d\n", ret);
            return ret;
        }

        printk("RTC date/time programmed. Disable RTC_SET_TIME_ON_BOOT.\n");
    }
#endif

    /* 3. Read and display the date/time once per second. */
    while (1)
    {
        ret = rtc_get_datetime(&now);
        if (ret == 0)
        {
            printk("%04u-%02u-%02u %02u:%02u:%02u (%s)\n",
                   (unsigned int)(2000U + now.year),
                   (unsigned int)now.month,
                   (unsigned int)now.date,
                   (unsigned int)now.hours,
                   (unsigned int)now.minutes,
                   (unsigned int)now.seconds,
                   weekday_name(now.day));
        }
        else
        {
            printk("RTC read failed: %d\n", ret);
        }

        k_sleep(K_SECONDS(1));
    }

    return 0;
}
