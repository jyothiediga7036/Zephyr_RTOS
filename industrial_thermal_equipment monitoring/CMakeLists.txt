cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(final_project)

target_sources(app PRIVATE
    src/main.c
    src/ili9225.c
    src/adc_stm32f407.c
    src/rtc_ds1307.c
    src/esp_at.c
    drivers/gpio/gpio_stm32f407_custom.c
    drivers/usart/usart_stm32f407.c
    drivers/i2c/i2c_stm32f407.c)

target_include_directories(app PRIVATE include)
