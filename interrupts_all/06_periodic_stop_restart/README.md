# 06. Periodic timers, stop and restart

**Type:** Portable kernel example  
**API baseline:** Zephyr 4.2  
**Verification:** authored and inspected source, not built or run against Zephyr here.

## Objective

Observe the difference between initial duration and repeat period.

## Files and build

`src/main.c` is the entry point. Read `prj.conf` before building. Run commands
from the package root inside an initialized Zephyr workspace.

```sh
west build -p always -b YOUR_BOARD 06_periodic_stop_restart -d build/day5-06
west flash -d build/day5-06
```

For a suitable Linux native simulator environment, use native_sim/native/64 as the board and run with `west build -d build/day5-06 -t run`. A working Zephyr workspace and compatible toolchain are still required.

## Execution explained

The first expiry follows about 100 ms after each start. Later expiries follow the 300 ms period. Stop removes future expiry scheduling. A new start resets status and starts a fresh duration.

## Expected observation

Two groups of three reports, separated by the stop interval.

Expected behavior is a teaching expectation, not captured target output.

## Experiment

Make printing or processing slower than the timer period. Explain why a status read can report multiple expirations.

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
