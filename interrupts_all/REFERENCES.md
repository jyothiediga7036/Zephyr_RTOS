# Official references and source baseline

- [Zephyr 4.2 ISR APIs](https://docs.zephyrproject.org/4.2.0/doxygen/html/group__isr__apis.html)
- [Zephyr interrupt concepts](https://docs.zephyrproject.org/latest/kernel/services/interrupts.html)
- [Timer concepts](https://docs.zephyrproject.org/latest/kernel/services/timing/timers.html)
- [Device model, Zephyr 4.2](https://docs.zephyrproject.org/4.2.0/kernel/drivers/index.html)
- [UART APIs, Zephyr 4.2](https://docs.zephyrproject.org/4.2.0/hardware/peripherals/uart.html)
- [UART async events, Zephyr 4.2](https://docs.zephyrproject.org/4.2.0/doxygen/html/group__uart__async.html)
- [UART interrupt API](https://docs.zephyrproject.org/4.2.0/doxygen/html/group__uart__interrupt.html)
- [GPIO API](https://docs.zephyrproject.org/4.2.0/doxygen/html/group__gpio__interface.html)
- [v4.2.0 QEMU board DTS](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/qemu/cortex_m3/qemu_cortex_m3.dts)
- [v4.2.0 LM3S6965 peripheral IRQ assignments](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/dts/arm/ti/lm3s6965.dtsi)

The two exact-tag DTS files above were inspected while authoring the QEMU examples.
No enabled stock peripheral in that source claims IRQ 20 or 21. Custom overlays,
new drivers, a different release or another board can invalidate that choice.
The snippets in current conceptual documentation can differ from release APIs.
This package deliberately retains the Zephyr 4.2 spellings.

Lesson basis: the current TechDhaba_Zephyr_Day5_Masterclass.md supplied in the
conversation. Code is synthetic training material, not an upstream Zephyr sample.
