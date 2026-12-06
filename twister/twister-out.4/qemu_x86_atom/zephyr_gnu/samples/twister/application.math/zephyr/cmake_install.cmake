# Install script for directory: /home/mirafra/zephyrproject/zephyr

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/usr/local")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "TRUE")
endif()

# Set default install directory permissions.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "/home/mirafra/zephyr-sdk-1.0.1/gnu/x86_64-zephyr-elf/bin/x86_64-zephyr-elf-objdump")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/zephyr/arch/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/zephyr/lib/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/zephyr/soc/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/zephyr/boards/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/zephyr/subsys/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/zephyr/drivers/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/acpica/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/cmsis/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/cmsis-dsp/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/cmsis-nn/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/cmsis_6/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/dhara/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/fatfs/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/adi/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/hal_afbr/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/hal_ambiq/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/atmel/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/hal_bouffalolab/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/hal_espressif/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/hal_ethos_u/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/hal_gigadevice/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/hal_infineon/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/hal_intel/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/microchip/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/hal_nordic/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/nuvoton/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/hal_nxp/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/openisa/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/quicklogic/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/hal_realtek/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/hal_renesas/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/hal_rpi_pico/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/hal_sifli/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/hal_silabs/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/hal_st/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/hal_stm32/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/hal_tdk/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/hal_telink/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/ti/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/hal_wch/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/hal_wurthelektronik/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/xtensa/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/hostap/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/liblc3/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/libmctp/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/libmetal/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/libsbc/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/littlefs/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/lora-basics-modem/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/loramac-node/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/lvgl/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/mbedtls/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/mcuboot/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/mipi-sys-t/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/nanopb/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/nrf_wifi/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/open-amp/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/openthread/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/percepio/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/picolibc/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/segger/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/trusted-firmware-a/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/trusted-firmware-m/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/uoscore-uedhoc/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/zcbor/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/modules/nrf_hw_models/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/zephyr/kernel/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/zephyr/cmake/flash/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/zephyr/cmake/usage/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/mirafra/zephyrproject/zephyr/samples/twister/twister-out/qemu_x86_atom/zephyr_gnu/samples/twister/application.math/zephyr/cmake/reports/cmake_install.cmake")
endif()

