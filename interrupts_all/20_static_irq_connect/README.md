# 20. Static IRQ_CONNECT and masking

**Type:** QEMU Cortex-M3 only  
**API baseline:** Zephyr 4.2  
**Verification:** authored and inspected source, not built or run against Zephyr here.

## Objective

Show a build-time connection and a software-pended regular interrupt.

## Files and build

`src/main.c` is the entry point. Read `prj.conf` before building. Run commands
from the package root inside an initialized Zephyr workspace.

```sh
west build -p always -b qemu_cortex_m3 20_static_irq_connect -d build/day5-20
west build -d build/day5-20 -t run
```



## Execution explained

IRQ_CONNECT installs static metadata although the macro appears inside main. A normal irq_lock masks this kernel-aware interrupt until unlock. Setting the NVIC pending bit provides a reproducible notification without touching a physical peripheral.

## Expected observation

The handler gives the token after unlock and main reports result 0.

Expected behavior is a teaching expectation, not captured target output.

## Experiment

Break in the handler and inspect the generated ISR table. For real hardware select and service an actual peripheral source through its driver instead of reusing IRQ 20.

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
