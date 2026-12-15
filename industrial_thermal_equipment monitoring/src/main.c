#include <zephyr/kernel.h>
#include <zephyr/irq.h>
#include <stm32f4xx.h>
#include "bus_clocks.h"
#include "rtc_ds1307.h"
#include <stdint.h>

#include "gpio_stm32f407_custom.h"
#include "usart_stm32f407.h"
#include "i2c_stm32f407.h"
#include "adc_stm32f407.h"
#include "ili9225.h"
#include "esp_at.h"
#include "wifi_config.h"
#include <string.h>
#include <stdio.h>
#include <zephyr/sys/printk.h>

/* ---------- settings ---------- */

/* USART2 sits on APB1; its clock is the fixed value in bus_clocks.h. */
#define USART2_BAUD            115200U
#define USART2_IRQ_PRIORITY    2

/* Temperature limits on the 0..1000 scale (placeholders, set your own). */
#define WARN_TEMP_LEVEL  600U
#define CRIT_TEMP_LEVEL  800U

/* 0 = the temp pot alone sets temp, from 0 to 1000 (coal does not limit it).
 * 1 = temp is limited to coal x 10 (the old behaviour).
 */
#define TEMP_LIMITED_BY_COAL  0

/* Coal and temp. The coal pot sets coal at all times (0..100 %). The temp
 * pot sets the wanted temperature, limited to coal x 10 (coal 50 % -> up to
 * 500). The temp pot never changes coal.
 */

#define STATE_NORMAL    0U
#define STATE_WARN      1U
#define STATE_CRITICAL  2U

/* ---------- LEDs (STM32F4DISCOVERY) ---------- */

/* Only warn and critical use LEDs; normal = all LEDs off.
 * To change a pin, edit the port / pin number here.
 */
static gpio_stm32_t led_orange = { MY_GPIOD, 13U, MY_GPIO_MODE_OUTPUT };
static gpio_stm32_t led_red    = { MY_GPIOD, 14U, MY_GPIO_MODE_OUTPUT };

/* ---------- RTC date/time and state-change events ---------- */

#define RTC_ERR_HALTED  (-100)      /* DS1307 clock-halt bit is set */

/* 1 = if the DS1307 is halted (new chip / dead battery), set it once
 * from the time this firmware was built. 0 = never write the RTC.
 */
#define RTC_SET_FROM_BUILD_IF_HALTED  1

struct rtc_dt {
    uint8_t year;       /* 0..99  (20yy) */
    uint8_t month;      /* 1..12 */
    uint8_t date;       /* 1..31 */
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
};

/* Sent by the temp thread; printed by the display thread. In warn /
 * critical it becomes a LOG line with the RTC date and time.
 */

/* In warn / critical, log again when temp moved by at least this much. */
#define TEMP_LOG_STEP  20U

struct state_event {
    uint8_t  state;
    uint32_t temp;
    uint32_t coal;
};

K_MUTEX_DEFINE(usart_mutex);   /* one thread prints a line at a time */
K_MUTEX_DEFINE(i2c_mutex);     /* RTC reads (display) and writes (rx) never overlap */

K_MSGQ_DEFINE(event_q, sizeof(struct state_event), 8, 4);

/* Bytes received on USART2 (filled by the RX interrupt). */
K_MSGQ_DEFINE(rx_q, sizeof(uint8_t), 64, 1);

/* ---------- shared data between threads ---------- */

K_MUTEX_DEFINE(adc_mutex);      /* only one thread reads the ADC at a time */
K_MUTEX_DEFINE(data_mutex);     /* protects the three values below */

static uint32_t shared_coal_pct;    /* 0..100 */
static uint32_t shared_temp;        /* 0..1000, limited by coal */
static uint8_t  shared_state;       /* STATE_NORMAL / WARN / CRITICAL */

/* ---------- threads ---------- */

static void coal_thread(void *p1, void *p2, void *p3);
static void rx_thread(void *p1, void *p2, void *p3);
static void temp_thread(void *p1, void *p2, void *p3);
static void display_thread(void *p1, void *p2, void *p3);
static void led_thread(void *p1, void *p2, void *p3);
static void wifi_thread(void *p1, void *p2, void *p3);

/* Created now, started from main() after the hardware is ready. */
K_THREAD_DEFINE(coal_tid,    1024, coal_thread,    NULL, NULL, NULL, 5, 0, SYS_FOREVER_MS);
K_THREAD_DEFINE(temp_tid,    1024, temp_thread,    NULL, NULL, NULL, 5, 0, SYS_FOREVER_MS);
K_THREAD_DEFINE(rx_tid,      1024, rx_thread,      NULL, NULL, NULL, 6, 0, SYS_FOREVER_MS);
K_THREAD_DEFINE(led_tid,     1024, led_thread,     NULL, NULL, NULL, 6, 0, SYS_FOREVER_MS);
K_THREAD_DEFINE(display_tid, 3072, display_thread, NULL, NULL, NULL, 7, 0, SYS_FOREVER_MS);
K_THREAD_DEFINE(wifi_tid,    3072, wifi_thread,    NULL, NULL, NULL, 8, 0, SYS_FOREVER_MS);

/* ---------- helpers ---------- */

/* Coal percentage 0..100 from the 12-bit reading 0..4095. */
static uint32_t percent_from_raw(uint16_t raw)
{
    uint32_t pct = ((uint32_t)raw * 100U) / 4095U;

    return (pct > 100U) ? 100U : pct;
}

/* Temperature 0..1000 from the 12-bit reading 0..4095. */
static uint32_t temp_from_raw(uint16_t raw)
{
    uint32_t value = ((uint32_t)raw * 1000U) / 4095U;

    return (value > 1000U) ? 1000U : value;
}

/* Average 16 reads of one ADC channel. Call with adc_mutex held. */
static uint16_t read_average(uint8_t channel)
{
    uint32_t sum = 0U;

    for (uint8_t i = 0U; i < 16U; i++) {
        sum += my_adc_read_channel(channel);
    }

    return (uint16_t)(sum / 16U);
}

static const char *state_name(uint8_t state)
{
    if (state == STATE_NORMAL) {
        return "normal";
    }
    if (state == STATE_WARN) {
        return "warn";
    }
    return "critical";
}

/* Read date and time from the DS1307 through the RTC driver.
 * Returns 0 on success, RTC_ERR_HALTED if the clock is stopped, or an
 * error code from the driver / I2C layer.
 */
static int read_rtc(struct rtc_dt *t)
{
    rtc_datetime_t dt = { 0 };
    bool halted = false;
    int ret;

    k_mutex_lock(&i2c_mutex, K_FOREVER);
    ret = rtc_is_halted(&halted);
    if ((ret == 0) && halted) {
        ret = RTC_ERR_HALTED;
    }
    if (ret == 0) {
        ret = rtc_get_datetime(&dt);
    }
    k_mutex_unlock(&i2c_mutex);

    if (ret != 0) {
        return ret;
    }

    t->year   = dt.year;
    t->month  = dt.month;
    t->date   = dt.date;
    t->hour   = dt.hours;
    t->minute = dt.minutes;
    t->second = dt.seconds;
    return 0;
}

/* Month number 1..12 from the "Mmm" in __DATE__. */
static uint8_t month_from_name(const char *m)
{
    static const char names[] = "JanFebMarAprMayJunJulAugSepOctNovDec";

    for (uint8_t i = 0U; i < 12U; i++) {
        if ((m[0] == names[i * 3U]) && (m[1] == names[(i * 3U) + 1U]) &&
            (m[2] == names[(i * 3U) + 2U])) {
            return (uint8_t)(i + 1U);
        }
    }
    return 1U;
}

/* Write a date and time (year = 0..99) into the DS1307 through the RTC
 * driver. The driver starts the clock and calculates the day of week.
 * Returns 0 on success.
 */
static int set_rtc(uint8_t year, uint8_t month, uint8_t date,
                   uint8_t hour, uint8_t min, uint8_t sec)
{
    rtc_datetime_t dt = { 0 };
    int ret;

    dt.year    = year;
    dt.month   = month;
    dt.date    = date;
    dt.hours   = hour;
    dt.minutes = min;
    dt.seconds = sec;
    dt.day     = 0U;            /* 0 = calculate the weekday */

    k_mutex_lock(&i2c_mutex, K_FOREVER);
    ret = rtc_set_datetime(&dt);
    k_mutex_unlock(&i2c_mutex);

    return ret;
}

/* Fallback: set the RTC from the time this firmware was built
 * (__DATE__ "Dec 10 2026", __TIME__ "11:02:15").
 */
static int set_rtc_from_build(void)
{
    static const char d[] = __DATE__;
    static const char t[] = __TIME__;
    uint8_t date  = (uint8_t)(((d[4] == ' ') ? 0 : (d[4] - '0')) * 10 + (d[5] - '0'));
    uint8_t month = month_from_name(d);
    uint8_t year  = (uint8_t)(((d[9] - '0') * 10) + (d[10] - '0'));
    uint8_t hour  = (uint8_t)(((t[0] - '0') * 10) + (t[1] - '0'));
    uint8_t min   = (uint8_t)(((t[3] - '0') * 10) + (t[4] - '0'));
    uint8_t sec   = (uint8_t)(((t[6] - '0') * 10) + (t[7] - '0'));

    return set_rtc(year, month, date, hour, min, sec);
}

/* ---------- USART output (used only by display_thread) ---------- */

static void usart_put_str(const char *s)
{
    my_usart_transmit_string(USART2, s);
}

static void usart_put_uint(uint32_t value)
{
    char buf[10];
    uint8_t n = 0U;

    do {
        buf[n] = (char)('0' + (value % 10U));
        n++;
        value = value / 10U;
    } while ((value > 0U) && (n < 10U));

    while (n > 0U) {
        n--;
        my_usart_transmit(USART2, (uint8_t)buf[n]);
    }
}

static void usart_put_2digits(uint8_t value)
{
    my_usart_transmit(USART2, (uint8_t)('0' + (value / 10U)));
    my_usart_transmit(USART2, (uint8_t)('0' + (value % 10U)));
}

/* Print "20yy-mm-dd hh:mm:ss", or dashes if the RTC could not be read. */
static void usart_put_datetime(const struct rtc_dt *t, int rtc_ok)
{
    if (!rtc_ok) {
        usart_put_str("----------- --:--:--");
        return;
    }

    usart_put_str("20");
    usart_put_2digits(t->year);
    usart_put_str("-");
    usart_put_2digits(t->month);
    usart_put_str("-");
    usart_put_2digits(t->date);
    usart_put_str(" ");
    usart_put_2digits(t->hour);
    usart_put_str(":");
    usart_put_2digits(t->minute);
    usart_put_str(":");
    usart_put_2digits(t->second);
}

/* ---------- thread 1: coal setting (PA1) ---------- */

static void coal_thread(void *p1, void *p2, void *p3)
{
    (void)p1;
    (void)p2;
    (void)p3;

    while (1) {
        uint16_t raw;

        k_mutex_lock(&adc_mutex, K_FOREVER);
        raw = read_average(ADC_CH_COAL);
        k_mutex_unlock(&adc_mutex);

        uint32_t new_coal = percent_from_raw(raw);

        k_mutex_lock(&data_mutex, K_FOREVER);
        shared_coal_pct = new_coal;     /* coal always follows the coal pot */
        k_mutex_unlock(&data_mutex);

        k_msleep(200);
    }
}

/* ---------- thread 2: temperature (PC0), limited by coal ---------- */

static void temp_thread(void *p1, void *p2, void *p3)
{
    (void)p1;
    (void)p2;
    (void)p3;

    uint8_t prev_state = STATE_NORMAL;
    uint32_t last_logged_temp = 0U;

    while (1) {
        uint16_t raw;
        uint32_t temp_req;
        uint32_t coal;
        uint32_t allowed;
        uint32_t temp_now;
        uint8_t state;

        /* Temperature asked for by the temp pot (can go up or down). */
        k_mutex_lock(&adc_mutex, K_FOREVER);
        raw = read_average(ADC_CH_TEMP);
        k_mutex_unlock(&adc_mutex);
        temp_req = temp_from_raw(raw);

        /* The temp pot never changes coal: only read it. */
        k_mutex_lock(&data_mutex, K_FOREVER);
        coal = shared_coal_pct;
        k_mutex_unlock(&data_mutex);

        /* Coal decides the highest temperature that can be reached:
         * coal 0 % -> 0, coal 50 % -> 500, coal 100 % -> 1000.
         */

#if TEMP_LIMITED_BY_COAL
        allowed = coal * 10U;
        temp_now = (temp_req < allowed) ? temp_req : allowed;
#else
        allowed = 1000U;
        temp_now = temp_req;            /* temp pot only: up and down freely */
#endif
        (void)allowed;

        /* State comes from the temperature; the LED thread blinks for it. */
        if (temp_now <= WARN_TEMP_LEVEL) {
            state = STATE_NORMAL;
        } else if (temp_now <= CRIT_TEMP_LEVEL) {
            state = STATE_WARN;
        } else {
            state = STATE_CRITICAL;
        }

        k_mutex_lock(&data_mutex, K_FOREVER);
        shared_temp = temp_now;
        shared_state = state;
        k_mutex_unlock(&data_mutex);

        /* Tell the display thread when the state changes, and, while in
         * warn / critical, whenever temp moved by TEMP_LOG_STEP or more.
         * K_NO_WAIT: this thread must never block here.
         */
        {
            uint32_t diff = (temp_now > last_logged_temp) ?
                            (temp_now - last_logged_temp) :
                            (last_logged_temp - temp_now);

            if ((state != prev_state) ||
                ((state != STATE_NORMAL) && (diff >= TEMP_LOG_STEP))) {
                struct state_event ev;

                ev.state = state;
                ev.temp = temp_now;
                ev.coal = coal;
                (void)k_msgq_put(&event_q, &ev, K_NO_WAIT);
                prev_state = state;
                last_logged_temp = temp_now;
            } else if (state == STATE_NORMAL) {
                last_logged_temp = temp_now;    /* normal: just track it */
            }
        }

        k_msleep(200);
    }
}

/* ---------- thread 3: LCD and USART display ---------- */

static void display_thread(void *p1, void *p2, void *p3)
{
    uint32_t last_coal = 0xFFFFFFFFU;
    uint32_t last_temp = 0xFFFFFFFFU;
    uint8_t last_state = 0xFFU;

    (void)p1;
    (void)p2;
    (void)p3;

    while (1) {
        uint32_t coal;
        uint32_t temp;
        uint8_t state;
        struct rtc_dt now = { 0U, 0U, 0U, 0U, 0U, 0U };
        struct state_event ev;
        int rtc_ok;

        k_mutex_lock(&data_mutex, K_FOREVER);
        coal = shared_coal_pct;
        temp = shared_temp;
        state = shared_state;
        k_mutex_unlock(&data_mutex);

        /* LCD: redraw only what changed. */
        if (coal != last_coal) {
            ili9225_show_coal_value((uint16_t)coal);
            last_coal = coal;
        }

        if (temp != last_temp) {
            ili9225_show_temp_value((uint16_t)temp);
            last_temp = temp;
        }

        if (state != last_state) {
            ili9225_show_state(state_name(state));
            last_state = state;
        }

        rtc_ok = (read_rtc(&now) == 0);
        if (rtc_ok) {
            ili9225_show_time(now.hour, now.minute, now.second);
        }

        /* USART: one status line per update. */
        k_mutex_lock(&usart_mutex, K_FOREVER);
        usart_put_str("coal=");
        usart_put_uint(coal);
        usart_put_str(" temp=");
        usart_put_uint(temp);
        usart_put_str(" state=");
        usart_put_str(state_name(state));
        usart_put_str(" coal_free");     /* coal is never locked now */
        if (state != STATE_NORMAL) {
            /* Date and time only for warn / critical. */
            usart_put_str(" ");
            usart_put_datetime(&now, rtc_ok);
        }
        usart_put_str("\r\n");
        k_mutex_unlock(&usart_mutex);

        /* Wait up to 500 ms. If the temp thread reports a state change,
         * wake at once and log it with the RTC date and time.
         */
        if (k_msgq_get(&event_q, &ev, K_MSEC(500)) == 0) {
            if (ev.state != STATE_NORMAL) {
                /* warn / critical: date, time, temp, coal, state.
                 * tools/log_uart.py saves the LOG lines to a .txt file.
                 */
                rtc_ok = (read_rtc(&now) == 0);
                k_mutex_lock(&usart_mutex, K_FOREVER);
                usart_put_str("LOG ");
                usart_put_datetime(&now, rtc_ok);
            } else {
                k_mutex_lock(&usart_mutex, K_FOREVER);
                usart_put_str("INFO");      /* normal: no date / time, not logged */
            }

            usart_put_str(" temp=");
            usart_put_uint(ev.temp);
            usart_put_str(" coal=");
            usart_put_uint(ev.coal);
            usart_put_str(" state=");
            usart_put_str(state_name(ev.state));
            usart_put_str("\r\n");
            k_mutex_unlock(&usart_mutex);
        }
    }
}

/* ---------- thread: set the RTC from the PC over USART2 (PA3 RX) ----------
 * The PC sends one line:  SETTIME 2026-12-10 11:02:15
 * tools/log_uart.py sends it automatically with the PC's current time.
 */

static int two_digits(const char *p)
{
    if ((p[0] < '0') || (p[0] > '9') || (p[1] < '0') || (p[1] > '9')) {
        return -1;
    }
    return ((p[0] - '0') * 10) + (p[1] - '0');
}

static void handle_command(const char *line)
{
    static const char cmd[] = "SETTIME ";
    int yh, yl, mo, da, hh, mi, ss;

    for (uint8_t i = 0U; i < 8U; i++) {
        if (line[i] != cmd[i]) {
            return;                         /* not our command */
        }
    }

    /* "SETTIME YYYY-MM-DD HH:MM:SS" = 27 characters. */
    yh = two_digits(&line[8]);
    yl = two_digits(&line[10]);
    mo = two_digits(&line[13]);
    da = two_digits(&line[16]);
    hh = two_digits(&line[19]);
    mi = two_digits(&line[22]);
    ss = two_digits(&line[25]);

    if ((yh != 20) || (yl < 0) || (mo < 0) || (da < 0) || (hh < 0) ||
        (mi < 0) || (ss < 0) || (line[12] != '-') || (line[15] != '-') ||
        (line[18] != ' ') || (line[21] != ':') || (line[24] != ':') ||
        (line[27] != '\0')) {
        usart_put_str("RTC: bad SETTIME format\r\n");
        return;
    }

    if (set_rtc((uint8_t)yl, (uint8_t)mo, (uint8_t)da,
                (uint8_t)hh, (uint8_t)mi, (uint8_t)ss) == 0) {
        usart_put_str("RTC: time set\r\n");
    } else {
        usart_put_str("RTC: set failed\r\n");
    }
}

/* USART2 RX interrupt: move every received byte into rx_q. Reading SR then
 * DR also clears an overrun error, so the receiver never stays blocked.
 */
static void usart2_isr(const void *arg)
{
    uint32_t sr = USART2->SR;

    ARG_UNUSED(arg);

    if ((sr & ((1U << 5) | (1U << 3))) != 0U) {
        uint8_t c = (uint8_t)(USART2->DR & 0xFFU);

        if ((sr & (1U << 5)) != 0U) {
            (void)k_msgq_put(&rx_q, &c, K_NO_WAIT);
        }
    }
}

static void usart2_rx_irq_init(void)
{
    IRQ_CONNECT(USART2_IRQn, USART2_IRQ_PRIORITY, usart2_isr, NULL, 0);
    USART2->CR1 |= (1U << 5);   /* RXNEIE */
    irq_enable(USART2_IRQn);
}

static void rx_thread(void *p1, void *p2, void *p3)
{
    char line[40];
    uint8_t n = 0U;

    (void)p1;
    (void)p2;
    (void)p3;

    while (1) {
        uint8_t byte;
        char c;

        (void)k_msgq_get(&rx_q, &byte, K_FOREVER);
        c = (char)byte;

        if ((c == '\n') || (c == '\r')) {
            if (n > 0U) {
                line[n] = '\0';
                k_mutex_lock(&usart_mutex, K_FOREVER);
                handle_command(line);
                k_mutex_unlock(&usart_mutex);
            }
            n = 0U;
        } else if (n < (sizeof(line) - 1U)) {
            line[n++] = c;
        }
    }
}

/* ---------- thread 4: LED blinking by state ---------- */

static void led_thread(void *p1, void *p2, void *p3)
{
    (void)p1;
    (void)p2;
    (void)p3;

    while (1) {
        uint8_t state;
        gpio_stm32_t *led;
        uint32_t period;

        k_mutex_lock(&data_mutex, K_FOREVER);
        state = shared_state;
        k_mutex_unlock(&data_mutex);

        /* All LEDs off first. */
        my_gpio_output(&led_orange, 0U);
        my_gpio_output(&led_red, 0U);

        if (state == STATE_NORMAL) {
            k_msleep(100U);             /* normal: no LED, just re-check */
            continue;
        }

        if (state == STATE_WARN) {
            led = &led_orange;          /* medium blink */
            period = 250U;
        } else {
            led = &led_red;             /* fast blink */
            period = 100U;
        }

        my_gpio_output(led, 1U);
        k_msleep(period);
        my_gpio_output(led, 0U);
        k_msleep(period);
    }
}

/* ---------- thread 5: send the LCD data to the laptop over WiFi ----------
 * Joins the hotspot through the on-board ESP-07 (USART6), opens TCP to the
 * laptop and sends one line per second with the values the LCD shows.
 * On the laptop run: python3 tools/lcd_monitor.py
 */

static void wifi_log(const char *s)
{
    k_mutex_lock(&usart_mutex, K_FOREVER);
    usart_put_str(s);
    k_mutex_unlock(&usart_mutex);
}

static bool wifi_join(void)
{
    char cmd[160];
    int r = 0;

    for (uint8_t i = 0U; (i < 3U) && (r != 1); i++) {
        r = esp_at_cmd("AT", "OK", "ERROR", 1000);
        if (r != 1) {
            k_msleep(300);
        }
    }
    if (r != 1) {
        wifi_log("WIFI: no answer to AT\r\n");
        return false;
    }

    (void)esp_at_cmd("ATE0", "OK", NULL, 1000);

    if (esp_at_cmd("AT+CWMODE=1", "OK", "ERROR", 3000) != 1) {
        wifi_log("WIFI: station mode failed\r\n");
        return false;
    }

    /* Already joined? Otherwise join the hotspot. */
    (void)esp_at_cmd("AT+CWJAP?", "OK", "ERROR", 3000);
    if (!esp_at_contains("+CWJAP:")) {
        snprintk(cmd, sizeof(cmd), "AT+CWJAP=\"%s\",\"%s\"", WIFI_SSID, WIFI_PASS);
        if (esp_at_cmd(cmd, "OK", "FAIL", 25000) != 1) {
            wifi_log("WIFI: join failed (2.4 GHz? password?)\r\n");
            return false;
        }
    }

    (void)esp_at_cmd("AT+CIPMUX=0", "OK", "ERROR", 2000);
    wifi_log("WIFI: joined hotspot\r\n");
    return true;
}

static bool wifi_open_tcp(void)
{
    char cmd[120];

    (void)esp_at_cmd("AT+CIPCLOSE", "OK", NULL, 1500);   /* may not be open */
    snprintk(cmd, sizeof(cmd), "AT+CIPSTART=\"TCP\",\"%s\",%d", LAPTOP_IP, LAPTOP_PORT);
    if (esp_at_cmd(cmd, "OK", "ERROR", 10000) != 1) {
        wifi_log("WIFI: cannot open TCP to laptop (IP, port, firewall?)\r\n");
        return false;
    }
    wifi_log("WIFI: connected to laptop\r\n");
    return true;
}

static bool wifi_send_line(const char *line)
{
    char cmd[32];
    size_t len = strlen(line);

    snprintk(cmd, sizeof(cmd), "AT+CIPSEND=%u", (unsigned int)len);
    if (esp_at_cmd(cmd, ">", "ERROR", 3000) != 1) {
        return false;
    }
    return esp_at_send_data(line, len);
}

static void wifi_thread(void *p1, void *p2, void *p3)
{
    char line[96];
    bool joined = false;
    bool link = false;

    (void)p1;
    (void)p2;
    (void)p3;

    k_msleep(3000);                 /* let the ESP-07 start up */

    while (1) {
        uint32_t coal;
        uint32_t temp;
        uint8_t state;
        struct rtc_dt now = { 0U, 0U, 0U, 0U, 0U, 0U };
        int rtc_ok;

        if (!joined) {
            joined = wifi_join();
        }
        if (joined && !link) {
            link = wifi_open_tcp();
            if (!link) {
                joined = false;     /* join again on the next pass */
            }
        }
        if (!link) {
            k_msleep(5000);
            continue;
        }

        k_mutex_lock(&data_mutex, K_FOREVER);
        coal = shared_coal_pct;
        temp = shared_temp;
        state = shared_state;
        k_mutex_unlock(&data_mutex);

        rtc_ok = (read_rtc(&now) == 0);
        if (rtc_ok) {
            snprintk(line, sizeof(line),
                     "coal=%u temp=%u state=%s time=20%02u-%02u-%02u %02u:%02u:%02u\r\n",
                     (unsigned int)coal, (unsigned int)temp, state_name(state),
                     (unsigned int)now.year, (unsigned int)now.month,
                     (unsigned int)now.date, (unsigned int)now.hour,
                     (unsigned int)now.minute, (unsigned int)now.second);
        } else {
            snprintk(line, sizeof(line),
                     "coal=%u temp=%u state=%s time=none\r\n",
                     (unsigned int)coal, (unsigned int)temp, state_name(state));
        }

        if (!wifi_send_line(line)) {
            wifi_log("WIFI: send failed, reconnecting\r\n");
            link = false;
        }

        k_msleep(1000);
    }
}

/* ---------- main: set up the hardware, then start the threads ---------- */

int main(void)
{
    /* USART2 (PA2 TX, PA3 RX): status output. */
    my_usart_init(USART2, bus_pclk1_hz(), USART2_BAUD);
    usart_put_str("Final project start\r\n");
    usart2_rx_irq_init();

    /* Bus clocks from RCC (bus_clocks.h): baud and I2C timing depend on them. */
    usart_put_str("HCLK=");
    usart_put_uint(bus_hclk_hz());
    usart_put_str(" PCLK1=");
    usart_put_uint(bus_pclk1_hz());
    usart_put_str(" PCLK2=");
    usart_put_uint(bus_pclk2_hz());
    usart_put_str("\r\n");

    /* LEDs. */
    my_gpio_init(&led_orange);
    my_gpio_init(&led_red);

    /* I2C1 (PB6 SCL, PB7 SDA): DS1307 RTC. */
    if (my_i2c_init() != 0) {
        usart_put_str("I2C init failed\r\n");
    }

#if RTC_SET_FROM_BUILD_IF_HALTED
    {
        struct rtc_dt probe;

        if (read_rtc(&probe) == RTC_ERR_HALTED) {
            if (set_rtc_from_build() == 0) {
                usart_put_str("RTC was halted: set from build time\r\n");
            } else {
                usart_put_str("RTC set failed\r\n");
            }
        }
    }
#endif

    /* ADC: coal pot on PA1, temp pot on PC0. */
    my_adc_init();

    /* LCD on SPI1: labels drawn once. */
    usart_put_str("LCD init...\r\n");
    ili9225_init();
    usart_put_str("LCD init done\r\n");

    /* Colour test: if the screen turns red, green, blue the LCD wiring works. */
    ili9225_clear(ILI9225_RED);
    k_msleep(300);
    ili9225_clear(ILI9225_GREEN);
    k_msleep(300);
    ili9225_clear(ILI9225_BLUE);
    k_msleep(300);

    /* Start-up screen: HELLO and the whole alphabet. */
    ili9225_show_hello();
    k_msleep(1000);
    ili9225_show_alphabet();
    k_msleep(2000);

    ili9225_show_coal_label();
    ili9225_show_temp_label();

    /* ESP-07 link on USART6 (Zephyr UART driver, see app.overlay). */
    if (esp_at_init() != 0) {
        usart_put_str("ESP USART6 not ready\r\n");
    }

    /* Everything is ready: start the threads. */
    k_thread_start(coal_tid);
    k_thread_start(temp_tid);
    k_thread_start(rx_tid);
    k_thread_start(led_tid);
    k_thread_start(display_tid);
    k_thread_start(wifi_tid);

    return 0;
}
