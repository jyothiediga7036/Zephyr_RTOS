DS1307 RTC add-on for the supplied register-level STM32F4 I2C1 driver

Target assumption:
- STM32F401RBT6
- Zephyr application (the supplied I2C source uses Zephyr kernel timing APIs)
- DS1307 RTC at 7-bit I2C address 0x68
- I2C1 on PB6=SCL and PB7=SDA, AF4

Files:
- include/i2c_stm32f407.h and src/i2c_stm32f407.c: copied unchanged from the uploaded i2c.zip
- include/rtc_ds1307.h and src/rtc_ds1307.c: RTC driver that calls the exact my_i2c_* APIs in the uploaded driver
- src/main.c: initializes I2C and RTC, then prints date/time once per second

IMPORTANT MISSING DEPENDENCIES:
The uploaded i2c_stm32f407.c includes:
  gpio_stm32f407_custom.h
  clock_stm32f407.h
and calls functions implemented by those modules, including my_clock_pclk1(),
my_gpio_set_alternate_function(), my_gpio_set_output_type(), and associated
GPIO functions. Those GPIO and clock files were not present in i2c.zip.
Copy your existing GPIO/clock headers and source files into this app and add
their .c files to target_sources() in CMakeLists.txt. The app will not link
until those dependencies are included.

FIRST TIME SETUP:
1. Set RTC_SET_TIME_ON_BOOT to 1 in src/main.c.
2. Edit initial_time to the correct current local date/time.
3. Build and flash once. Confirm the displayed date/time.
4. Set RTC_SET_TIME_ON_BOOT back to 0 and rebuild/flash.
   This prevents resetting the RTC every MCU boot.

The driver stores the DS1307 two-digit year as 2000..2099 in software.
For rtc_set_datetime(), use day=0 to calculate weekday automatically, or
provide the correct weekday (1=Sunday ... 7=Saturday).

The DS1307 time/calendar registers use BCD. Its seconds register bit 7 is
CH: CH=1 stops the oscillator; CH=0 enables it. The driver preserves this
bit when using rtc_start()/rtc_stop(). The date and weekday registers are
read from the RTC; the weekday is not inferred during a read.

HARDWARE:
DS1307 itself normally requires a 5V supply. Ensure SDA/SCL pull-ups do not
pull STM32 pins to 5V. Use pull-ups to a safe 3.3V bus level or a suitable
I2C level shifter, and verify the RTC module's onboard pull-ups.
Use a 32.768 kHz crystal and backup battery as required by your module.

CLOCK CONFIGURATION:
The I2C driver's my_clock_pclk1() must return the actual APB1 clock frequency.
The I2C1 timing calculation uses that value to configure 100 kHz Standard Mode.
