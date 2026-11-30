# 24. Interrupt priorities and nesting

**Type:** QEMU Cortex-M3 only  
**API baseline:** Zephyr 4.2  
**Verification:** authored and inspected source, not built or run against Zephyr here.

## Objective

Show that a more urgent hardware interrupt can interrupt an ISR.

## Files and build

`src/main.c` is the entry point. Read `prj.conf` before building. Run commands
from the package root inside an initialized Zephyr workspace.

```sh
west build -p always -b qemu_cortex_m3 24_irq_priority_nesting -d build/day5-24
west build -d build/day5-24 -t run
```



## Execution explained

The low ISR appends 1, pends a more urgent IRQ, then appends 3. The high handler appends 2 using an atomic slot allocation. The resulting array records actual callback order. Both IRQ priorities are normal kernel-aware priorities. These numbers are unrelated to application thread priorities.

## Expected observation

The trace is 1, 2, 3 when the high IRQ interrupts the low handler.

Expected behavior is a teaching expectation, not captured target output.

## Experiment

Change the high IRQ to a less urgent priority, such as 4. Expect 1, 3, 2 and the intentionally strict original-order check to return -EIO. Restore priority 1 for the original example.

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
