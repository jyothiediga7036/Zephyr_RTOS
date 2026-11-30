# 08. Measuring a software handoff delay

**Type:** Portable kernel example  
**API baseline:** Zephyr 4.2  
**Verification:** authored and inspected source, not built or run against Zephyr here.

## Objective

Measure callback-to-thread delay without claiming physical IRQ latency.

## Files and build

`src/main.c` is the entry point. Read `prj.conf` before building. Run commands
from the package root inside an initialized Zephyr workspace.

```sh
west build -p always -b YOUR_BOARD 08_timestamp_worker_delay -d build/day5-08
west flash -d build/day5-08
```

For a suitable Linux native simulator environment, use native_sim/native/64 as the board and run with `west build -d build/day5-08 -t run`. A working Zephyr workspace and compatible toolchain are still required.

## Execution explained

A one-shot producer writes the cycle count and signals. main subtracts using unsigned arithmetic, which handles one 32-bit wrap for a suitably short interval. No second producer can overwrite the timestamp.

## Expected observation

A target-dependent cycle and microsecond interval. It may round to zero on some counters.

Expected behavior is a teaching expectation, not captured target output.

## Experiment

Add a more urgent worker. Observe the scheduling contribution. Counter frequency changes and long intervals require a more careful measurement method.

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
