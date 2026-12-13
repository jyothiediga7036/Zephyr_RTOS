#ifndef RTC_DS1307_H
#define RTC_DS1307_H

#include <stdbool.h>
#include <stdint.h>

/* DS1307 uses the 7-bit I2C address 0x68. */
#define DS1307_I2C_ADDRESS       0x68U

/* DS1307 time/calendar register addresses. */
#define DS1307_REG_SECONDS      0x00U
#define DS1307_REG_MINUTES      0x01U
#define DS1307_REG_HOURS        0x02U
#define DS1307_REG_DAY          0x03U
#define DS1307_REG_DATE         0x04U
#define DS1307_REG_MONTH        0x05U
#define DS1307_REG_YEAR         0x06U
#define DS1307_REG_CONTROL      0x07U

/*
 * DS1307 date/time representation.
 *
 * year: 0..99, interpreted by this driver as 2000..2099.
 * day : weekday, 1=Sunday, 2=Monday, ..., 7=Saturday.
 *       Set day to 0 in rtc_set_datetime() to calculate it automatically.
 */
typedef struct
{
    uint8_t seconds;  /* 0..59 */
    uint8_t minutes;  /* 0..59 */
    uint8_t hours;    /* 0..23, 24-hour representation */
    uint8_t day;      /* 1..7; 0 means calculate when setting */
    uint8_t date;     /* 1..31 */
    uint8_t month;    /* 1..12 */
    uint8_t year;     /* 0..99; 00 means 2000 */
} rtc_datetime_t;

/* Check I2C communication and start the oscillator if CH is set. */
int rtc_init(void);

/* Set/read the complete date and time. */
int rtc_set_datetime(const rtc_datetime_t *datetime);
int rtc_get_datetime(rtc_datetime_t *datetime);

/* Control the DS1307 oscillator using the CH bit in seconds register. */
int rtc_start(void);
int rtc_stop(void);

/* Date/time helper functions. */
uint8_t rtc_bcd_to_decimal(uint8_t value);
uint8_t rtc_decimal_to_bcd(uint8_t value);
bool rtc_is_leap_year(uint16_t full_year);
uint8_t rtc_days_in_month(uint8_t month, uint16_t full_year);
uint8_t rtc_calculate_weekday(uint16_t full_year,
                              uint8_t month,
                              uint8_t date);
bool rtc_validate_datetime(const rtc_datetime_t *datetime);

#endif /* RTC_DS1307_H */
