# 21. Runtime irq_connect_dynamic

**Type:** QEMU Cortex-M3 only  
**API baseline:** Zephyr 4.2  
**Verification:** authored and inspected source, not built or run against Zephyr here.

## Objective

Connect the interrupt handler using a runtime IRQ number.

## Files and build

`src/main.c` is the entry point. Read `prj.conf` before building. Run commands
from the package root inside an initialized Zephyr workspace.

```sh
west build -p always -b qemu_cortex_m3 21_dynamic_irq_connect -d build/day5-21
west build -d build/day5-21 -t run
```



## Execution explained

The architecture must support dynamic interrupts and the option must be enabled. The example disables and clears the source before connection. It does not replace a currently active driver IRQ.

## Expected observation

One software-pended interrupt wakes main, which reports result 0.

Expected behavior is a teaching expectation, not captured target output.

## Experiment

Compare the generated software ISR table with the static example. Do not disconnect or replace a handler while its source can still run.

## Hardware notes

For hardware examples replace YOUR_BOARD with the exact board target. GPIO
examples require the stated `sw0` or `led0` aliases. UART examples require a free
controller aliased as `uartlab`, including correct pin control and serial settings.
Copy the provided .example overlay to app.overlay only after replacing its
placeholder with a real controller. Keep console, shell, and logging off the lab
UART. Async and interrupt-driven callbacks cannot share that same controller.
QEMU interrupt examples explicitly reject other boards and use software-pended
IRQs 20 and 21, which are unclaimed in the referenced stock v4.2.0 QEMU board DTS.
They do not configure a real peripheral source.
