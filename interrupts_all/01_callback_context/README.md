# 01. Who executes each callback?

**Type:** Portable kernel example  
**API baseline:** Zephyr 4.2  
**Verification:** authored and inspected source, not built or run against Zephyr here.

## Objective

Observe thread context and timer interrupt context without printing in the ISR.

## Files and build

`src/main.c` is the entry point. Read `prj.conf` before building. Run commands
from the package root inside an initialized Zephyr workspace.

```sh
west build -p always -b YOUR_BOARD 01_callback_context -d build/day5-01
west flash -d build/day5-01
```

For a suitable Linux native simulator environment, use native_sim/native/64 as the board and run with `west build -d build/day5-01 -t run`. A working Zephyr workspace and compatible toolchain are still required.

## Execution explained

main starts a one-shot timer. The expiry callback records its context and submits a work item. The workqueue thread records its own context and signals main. The semaphore orders the writes before main reads them.

## Expected observation

main reports 0, timer expiry reports 1, and the work handler reports 0.

Expected behavior is a teaching expectation, not captured target output.

## Experiment

Put breakpoints in all three functions. Identify the active execution context and call stack.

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
