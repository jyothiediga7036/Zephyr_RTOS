# Final project: coal, temperature, state, LCD, USART, LEDs

The LCD uses the Zephyr SPI1 and GPIO drivers: `src/ili9225.c` plus the pins in `app.overlay`.
The other peripherals use register-level drivers with CMSIS register names (`RCC->`, `GPIOA->`,
`USART2->`, `I2C1->`, `ADC1->`): GPIO, USART2, I2C1 (DS1307), ADC1.
Zephyr is used for threads, mutexes, message queues, `k_msleep()` and the LCD bus.
Build with `west build -p always -b jag_f401rb -d build .` (the old `build/` output is stale).

## LCD text

`ili9225_draw_text()` / `ili9225_draw_char()` print a-z, A-Z, 0-9, space and `: . - % / = _`
(5x7 font, scale 1..8). `ili9225_show_alphabet()` prints the whole alphabet; it runs at start-up.

## Pins

| Function        | Pin  | Note                              |
|-----------------|------|-----------------------------------|
| Coal pot        | PA1  | ADC1_IN1, 0..100 %                |
| Temp pot        | PC0  | ADC1_IN10, 0..1000                |
| LCD CS          | PA4  | GPIO output, active low           |
| LCD SCK         | PA5  | SPI1_SCK, AF5                     |
| LCD MOSI        | PA7  | SPI1_MOSI, AF5                    |
| LCD D/C         | PB0  | GPIO output                       |
| LCD RESET       | PB1  | GPIO output, active low           |
| DS1307 SCL      | PB6  | I2C1, AF4, open-drain             |
| DS1307 SDA      | PB7  | I2C1, AF4, open-drain             |
| USART2 TX       | PA2  | to USB-serial RX                  |
| USART2 RX       | PA3  | to USB-serial TX                  |
| LED orange      | PD13 | warn, medium blink (normal = LEDs off) |
| LED red         | PD14 | critical, fast blink              |

## Clock and RTC drivers

- The bus clocks are read from the RCC registers at run time (`include/bus_clocks.h`): SYSCLK,
  HCLK, APB1 and APB2. They are used for the USART2 baud rate, the I2C1 timing and the
  `HCLK= PCLK1= PCLK2=` start-up line. Whatever clock Zephyr sets up is used. There is no separate
  clock source file.
- The DS1307 driver is in its own files: `src/rtc_ds1307.c` and `include/rtc_ds1307.h`. It uses the
  I2C1 driver. `read_rtc()` and `set_rtc()` in `src/main.c` wrap it, so the display and the
  `SETTIME` command print exactly as before.
- `rtc_is_halted()` only reads the CH bit. `rtc_init()` is not called, because it would start a halted
  clock before the start-up check (`RTC was halted: set from build time`) can see it.

## Threads

| Thread   | Priority | Job                                              |
|----------|----------|--------------------------------------------------|
| coal     | 5        | read coal pot every 200 ms                       |
| temp     | 5        | read temp pot; fix coal; limit temp; set state   |
| led      | 6        | blink the LED for the current state              |
| display  | 7        | LCD (changed values only), RTC, USART line       |

The threads share three values through `data_mutex`. ADC reads share `adc_mutex`.

## Rules (placeholders, change to your values)

- Allowed temperature = coal % x 10 (coal 50 % allows up to 500).
- Temp shown = min(temp pot, allowed temperature). Temp moves when either pot moves.
- The coal pot always sets coal. The temp pot never changes coal.
- normal: temp <= 600; warn: 601 to 800; critical: above 800.

## How coal and temp work

1. Turn the coal pot to set coal (0..100 %). Coal always follows the coal pot.
2. Turn the temp pot to set the wanted temperature. Temp can reach at most coal x 10
   (coal 70 % -> up to 700).
3. Turn the coal pot down and temp is limited to the new maximum. Turn it up and temp can
   rise again, up to the temp pot setting.
4. The state (normal / warn / critical), the LCD, the LEDs and the USART line follow the temperature.

The state levels are `WARN_TEMP_LEVEL` / `CRIT_TEMP_LEVEL` at the top of `src/main.c`.

## USART output (115200 baud, 8N1)

Status line every 500 ms. Date and time only in warn / critical:

- normal:   `coal=50 temp=400 state=normal coal_free`
- warn:     `coal=70 temp=650 state=warn coal_free 2026-12-10 11:02:15`

## Log file (warn / critical)

In warn / critical the board prints a LOG line with date, time, temp, coal and state:
when the state changes, and again whenever temp moves by `TEMP_LOG_STEP` (20) or more.

```
LOG 2026-12-10 11:02:15 temp=650 coal=70 state=warn
LOG 2026-12-10 11:03:01 temp=700 coal=70 state=warn
LOG 2026-12-10 11:03:40 temp=820 coal=70 state=critical
INFO temp=580 coal=70 state=normal
```

`INFO` (back to normal) has no date or time and is not saved.

The STM32 has no file system here, so the file is saved on the PC:
`python3 tools/log_uart.py /dev/ttyUSB0` appends every LOG line to `events.txt`.

- **Exact time:** when `tools/log_uart.py` starts it sends `SETTIME YYYY-MM-DD HH:MM:SS`
  with the PC's current time; the board writes it to the DS1307 and answers `RTC: time set`.
  Make sure the PC clock is correct. Use `--no-sync` to skip.
- Fallback: if the DS1307 is halted, the firmware sets it from the build time
  (`RTC_SET_FROM_BUILD_IF_HALTED` in `src/main.c`), which is not the exact time.
