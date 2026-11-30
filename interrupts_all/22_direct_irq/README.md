# 22. A direct ISR without kernel calls

**Type:** QEMU Cortex-M3 only  
**API baseline:** Zephyr 4.2  
**Verification:** authored and inspected source, not built or run against Zephyr here.

## Objective

Observe a direct interrupt entry separately from zero-latency behavior.

## Files and build

`src/main.c` is the entry point. Read `prj.conf` before building. Run commands
from the package root inside an initialized Zephyr workspace.

```sh
west build -p always -b qemu_cortex_m3 22_direct_irq -d build/day5-22
west build -d build/day5-22 -t run
```



## Execution explained

The ISR declaration and connection use the direct macros. The handler changes one aligned word and returns zero. The selected normal priority still follows normal masking. The volatile single-writer observation is Cortex-M-specific, not a general SMP synchronization technique.

## Expected observation

A count of 1. No semaphore, work submission or printing occurs in the direct handler.

Expected behavior is a teaching expectation, not captured target output.

## Experiment

Compare masking with the next example. Do not conclude that every direct ISR is a zero-latency interrupt.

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
