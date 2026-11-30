# 02. A short ISR wakes a thread

**Type:** Portable kernel example  
**API baseline:** Zephyr 4.2  
**Verification:** authored and inspected source, not built or run against Zephyr here.

## Objective

Use the Day 4 semaphore to connect timer ISR context to thread processing.

## Files and build

`src/main.c` is the entry point. Read `prj.conf` before building. Run commands
from the package root inside an initialized Zephyr workspace.

```sh
west build -p always -b YOUR_BOARD 02_isr_to_semaphore -d build/day5-02
west flash -d build/day5-02
```

For a suitable Linux native simulator environment, use native_sim/native/64 as the board and run with `west build -d build/day5-02 -t run`. A working Zephyr workspace and compatible toolchain are still required.

## Execution explained

The timer expiry gives a token. main waits for it, then processes the notification. A binary semaphore stores at most one pending token.

## Expected observation

Six worker reports, approximately one every 250 ms under light load.

Expected behavior is a teaching expectation, not captured target output.

## Experiment

Add k_msleep(1000) after each report. Explain why multiple timer expiries can combine into one pending token.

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
