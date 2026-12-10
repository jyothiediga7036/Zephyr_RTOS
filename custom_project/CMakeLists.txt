cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(custom_drivers)

target_sources(app PRIVATE
    src/main.c
    drivers/gpio/gpio_stm32f407_custom.c
    drivers/usart/usart_stm32f407.c
)

target_include_directories(app PRIVATE
    drivers/gpio
    drivers/usart
)
