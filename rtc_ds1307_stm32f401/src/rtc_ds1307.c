#include "rtc_ds1307.h"
#include "i2c_stm32f407.h"

#include <errno.h>
#include <stddef.h>

#define DS1307_CH_BIT           0x80U
#define DS1307_SECONDS_MASK     0x7FU
#define DS1307_MINUTES_MASK     0x7FU
#define DS1307_HOURS_24_MASK    0x3FU
#define DS1307_HOURS_12_MASK    0x1FU
#define DS1307_DAY_MASK         0x07U
#define DS1307_DATE_MASK        0x3FU
#define DS1307_MONTH_MASK       0x1FU

/*
 * Write a sequence of bytes beginning at a DS1307 register.
 * The first transmitted data byte after the slave address is the register
 * pointer; the following bytes are written to consecutive registers.
 */
static int ds1307_write_registers(uint8_t first_register,
                                  const uint8_t *data,
                                  uint32_t length)
{
    int ret;
    uint32_t index;

    if ((data == NULL) || (length == 0U))
    {
        return -EINVAL;
    }

    ret = my_i2c_start();
    if (ret != 0)
    {
        return ret;
    }

    ret = my_i2c_write_address(DS1307_I2C_ADDRESS, 0U);
    if (ret != 0)
    {
        return ret;
    }

    ret = my_i2c_write_register_address(first_register);
    if (ret != 0)
    {
        return ret;
    }

    for (index = 0U; index < length; index++)
    {
        ret = my_i2c_write_data(data[index]);
        if (ret != 0)
        {
            return ret;
        }
    }

    my_i2c_stop();
    return 0;
}

/*
 * Read consecutive DS1307 registers.
 * This uses the exact low-level functions exposed by the supplied I2C driver:
 * START -> address+W -> register pointer -> repeated START -> address+R -> read.
 * my_i2c_read_bytes() generates STOP itself after receiving the bytes.
 */
static int ds1307_read_registers(uint8_t first_register,
                                 uint8_t *data,
                                 uint32_t length)
{
    int ret;

    if ((data == NULL) || (length == 0U))
    {
        return -EINVAL;
    }

    ret = my_i2c_start();
    if (ret != 0)
    {
        return ret;
    }

    ret = my_i2c_write_address(DS1307_I2C_ADDRESS, 0U);
    if (ret != 0)
    {
        return ret;
    }

    ret = my_i2c_write_register_address(first_register);
    if (ret != 0)
    {
        return ret;
    }

    /* Repeated START changes the transfer direction without a STOP. */
    ret = my_i2c_start();
    if (ret != 0)
    {
        return ret;
    }

    ret = my_i2c_write_address(DS1307_I2C_ADDRESS, 1U);
    if (ret != 0)
    {
        return ret;
    }

    /* This function handles ACK/NACK and STOP for the receive length. */
    return my_i2c_read_bytes(data, length);
}

static bool bcd_is_valid(uint8_t value)
{
    return (((value >> 4U) & 0x0FU) <= 9U) &&
           ((value & 0x0FU) <= 9U);
}

uint8_t rtc_bcd_to_decimal(uint8_t value)
{
    return (uint8_t)((((value >> 4U) & 0x0FU) * 10U) +
                     (value & 0x0FU));
}

uint8_t rtc_decimal_to_bcd(uint8_t value)
{
    return (uint8_t)(((value / 10U) << 4U) | (value % 10U));
}

bool rtc_is_leap_year(uint16_t full_year)
{
    if ((full_year % 400U) == 0U)
    {
        return true;
    }

    if ((full_year % 100U) == 0U)
    {
        return false;
    }

    return ((full_year % 4U) == 0U);
}

uint8_t rtc_days_in_month(uint8_t month, uint16_t full_year)
{
    static const uint8_t days_per_month[12] =
    {
        31U, 28U, 31U, 30U, 31U, 30U,
        31U, 31U, 30U, 31U, 30U, 31U
    };

    if ((month < 1U) || (month > 12U))
    {
        return 0U;
    }

    if ((month == 2U) && rtc_is_leap_year(full_year))
    {
        return 29U;
    }

    return days_per_month[month - 1U];
}

/* Returns 1=Sunday, 2=Monday, ..., 7=Saturday; 0 means invalid input. */
uint8_t rtc_calculate_weekday(uint16_t full_year,
                              uint8_t month,
                              uint8_t date)
{
    static const uint8_t month_offset[12] =
    {
        0U, 3U, 2U, 5U, 0U, 3U,
        5U, 1U, 4U, 6U, 2U, 4U
    };
    uint32_t year;
    uint32_t result;

    if ((month < 1U) || (month > 12U) || (date < 1U) ||
        (date > rtc_days_in_month(month, full_year)))
    {
        return 0U;
    }

    year = full_year;
    if (month < 3U)
    {
        year--;
    }

    /* Sakamoto's algorithm: 0=Sunday, then convert to 1..7. */
    result = (year + (year / 4U) - (year / 100U) + (year / 400U) +
              month_offset[month - 1U] + date) % 7U;

    return (uint8_t)(result + 1U);
}

bool rtc_validate_datetime(const rtc_datetime_t *datetime)
{
    uint16_t full_year;
    uint8_t calculated_day;

    if (datetime == NULL)
    {
        return false;
    }

    if ((datetime->seconds > 59U) || (datetime->minutes > 59U) ||
        (datetime->hours > 23U))
    {
        return false;
    }

    if ((datetime->month < 1U) || (datetime->month > 12U) ||
        (datetime->date < 1U) || (datetime->year > 99U))
    {
        return false;
    }

    full_year = (uint16_t)(2000U + datetime->year);

    if (datetime->date > rtc_days_in_month(datetime->month, full_year))
    {
        return false;
    }

    /* day=0 asks rtc_set_datetime() to calculate the weekday. */
    if (datetime->day > 7U)
    {
        return false;
    }

    if (datetime->day != 0U)
    {
        calculated_day = rtc_calculate_weekday(full_year,
                                                datetime->month,
                                                datetime->date);
        if (datetime->day != calculated_day)
        {
            return false;
        }
    }

    return true;
}

int rtc_init(void)
{
    uint8_t raw[7];
    int ret;

    /* Read the clock/calendar registers to confirm that the RTC ACKs. */
    ret = ds1307_read_registers(DS1307_REG_SECONDS, raw, sizeof(raw));
    if (ret != 0)
    {
        return ret;
    }

    /* If CH=1, enable the oscillator without overwriting the stored seconds. */
    if ((raw[0] & DS1307_CH_BIT) != 0U)
    {
        ret = rtc_start();
        if (ret != 0)
        {
            return ret;
        }
    }

    return 0;
}

int rtc_start(void)
{
    uint8_t seconds;
    int ret;

    ret = ds1307_read_registers(DS1307_REG_SECONDS, &seconds, 1U);
    if (ret != 0)
    {
        return ret;
    }

    seconds &= (uint8_t)~DS1307_CH_BIT;
    return ds1307_write_registers(DS1307_REG_SECONDS, &seconds, 1U);
}

int rtc_stop(void)
{
    uint8_t seconds;
    int ret;

    ret = ds1307_read_registers(DS1307_REG_SECONDS, &seconds, 1U);
    if (ret != 0)
    {
        return ret;
    }

    seconds |= DS1307_CH_BIT;
    return ds1307_write_registers(DS1307_REG_SECONDS, &seconds, 1U);
}

int rtc_set_datetime(const rtc_datetime_t *datetime)
{
    rtc_datetime_t value;
    uint8_t raw[7];
    uint16_t full_year;

    if (!rtc_validate_datetime(datetime))
    {
        return -EINVAL;
    }

    value = *datetime;
    full_year = (uint16_t)(2000U + value.year);

    if (value.day == 0U)
    {
        value.day = rtc_calculate_weekday(full_year,
                                          value.month,
                                          value.date);
    }

    raw[0] = (uint8_t)(rtc_decimal_to_bcd(value.seconds) &
                       DS1307_SECONDS_MASK); /* CH=0: oscillator enabled */
    raw[1] = (uint8_t)(rtc_decimal_to_bcd(value.minutes) &
                       DS1307_MINUTES_MASK);
    raw[2] = (uint8_t)(rtc_decimal_to_bcd(value.hours) &
                       DS1307_HOURS_24_MASK); /* force 24-hour mode */
    raw[3] = (uint8_t)(rtc_decimal_to_bcd(value.day) & DS1307_DAY_MASK);
    raw[4] = (uint8_t)(rtc_decimal_to_bcd(value.date) & DS1307_DATE_MASK);
    raw[5] = (uint8_t)(rtc_decimal_to_bcd(value.month) & DS1307_MONTH_MASK);
    raw[6] = rtc_decimal_to_bcd(value.year);

    /* One burst write: seconds through year, registers 0x00..0x06. */
    return ds1307_write_registers(DS1307_REG_SECONDS, raw, sizeof(raw));
}

int rtc_get_datetime(rtc_datetime_t *datetime)
{
    uint8_t raw[7];
    uint8_t hour_register;
    uint8_t hour_value;
    uint8_t is_pm;
    int ret;

    if (datetime == NULL)
    {
        return -EINVAL;
    }

    ret = ds1307_read_registers(DS1307_REG_SECONDS, raw, sizeof(raw));
    if (ret != 0)
    {
        return ret;
    }

    /* Validate BCD digits after removing non-time control bits. */
    if (!bcd_is_valid((uint8_t)(raw[0] & DS1307_SECONDS_MASK)) ||
        !bcd_is_valid((uint8_t)(raw[1] & DS1307_MINUTES_MASK)) ||
        !bcd_is_valid((uint8_t)(raw[4] & DS1307_DATE_MASK)) ||
        !bcd_is_valid((uint8_t)(raw[5] & DS1307_MONTH_MASK)) ||
        !bcd_is_valid(raw[6]))
    {
        return -EILSEQ;
    }

    datetime->seconds = rtc_bcd_to_decimal(
                            (uint8_t)(raw[0] & DS1307_SECONDS_MASK));
    datetime->minutes = rtc_bcd_to_decimal(
                            (uint8_t)(raw[1] & DS1307_MINUTES_MASK));

    /* Decode both 12-hour and 24-hour register modes. */
    hour_register = raw[2];
    if ((hour_register & 0x40U) != 0U)
    {
        if (!bcd_is_valid((uint8_t)(hour_register & DS1307_HOURS_12_MASK)))
        {
            return -EILSEQ;
        }

        hour_value = rtc_bcd_to_decimal(
                         (uint8_t)(hour_register & DS1307_HOURS_12_MASK));
        is_pm = (uint8_t)((hour_register & 0x20U) != 0U);

        if ((hour_value < 1U) || (hour_value > 12U))
        {
            return -EILSEQ;
        }

        if (hour_value == 12U)
        {
            datetime->hours = (is_pm != 0U) ? 12U : 0U;
        }
        else
        {
            datetime->hours = (uint8_t)(hour_value +
                                         ((is_pm != 0U) ? 12U : 0U));
        }
    }
    else
    {
        if (!bcd_is_valid((uint8_t)(hour_register & DS1307_HOURS_24_MASK)))
        {
            return -EILSEQ;
        }
        datetime->hours = rtc_bcd_to_decimal(
                              (uint8_t)(hour_register & DS1307_HOURS_24_MASK));
    }

    datetime->day = (uint8_t)(raw[3] & DS1307_DAY_MASK);
    datetime->date = rtc_bcd_to_decimal(
                         (uint8_t)(raw[4] & DS1307_DATE_MASK));
    datetime->month = rtc_bcd_to_decimal(
                          (uint8_t)(raw[5] & DS1307_MONTH_MASK));
    datetime->year = rtc_bcd_to_decimal(raw[6]);

    if ((datetime->seconds > 59U) || (datetime->minutes > 59U) ||
        (datetime->hours > 23U) || (datetime->day < 1U) ||
        (datetime->day > 7U) || (datetime->month < 1U) ||
        (datetime->month > 12U) || (datetime->year > 99U))
    {
        return -EILSEQ;
    }

    if (datetime->date < 1U ||
        datetime->date > rtc_days_in_month(datetime->month,
                          (uint16_t)(2000U + datetime->year)))
    {
        return -EILSEQ;
    }

    return 0;
}
