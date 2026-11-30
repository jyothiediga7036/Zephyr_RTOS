# 05. A one-shot timer and status synchronization

**Type:** Portable kernel example  
**API baseline:** Zephyr 4.2  
**Verification:** authored and inspected source, not built or run against Zephyr here.

## Objective

Explain first delay, zero period, and reading the timer expiry count.

## Files and build

`src/main.c` is the entry point. Read `prj.conf` before building. Run commands
from the package root inside an initialized Zephyr workspace.

```sh
west build -p always -b YOUR_BOARD 05_one_shot_timer -d build/day5-05
west flash -d build/day5-05
```

For a suitable Linux native simulator environment, use native_sim/native/64 as the board and run with `west build -d build/day5-05 -t run`. A working Zephyr workspace and compatible toolchain are still required.

## Execution explained

main blocks on timer status. One expiry wakes it. A zero period makes the timer stop automatically. Reading timer status consumes the reported expiry count.

## Expected observation

First count is 1, then the later status read is 0.

Expected behavior is a teaching expectation, not captured target output.

## Experiment

Change the zero period to K_MSEC(200) and compare the behavior.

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
