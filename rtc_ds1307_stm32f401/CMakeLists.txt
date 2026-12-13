cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(rtc_ds1307_stm32f401)

target_include_directories(app PRIVATE include)

target_sources(app PRIVATE
    src/main.c
    src/rtc_ds1307.c
    src/i2c_stm32f407.c
)

# IMPORTANT:
# Your supplied i2c_stm32f407.c also includes and calls your existing
# gpio_stm32f407_custom and clock_stm32f407 modules. Add their .c files
# to target_sources() here, and place their headers in include/ or another
# configured include directory.
