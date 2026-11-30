# 25. Queue overflow and a visible loss policy

**Type:** Portable kernel example  
**API baseline:** Zephyr 4.2  
**Verification:** authored and inspected source, not built or run against Zephyr here.

## Objective

Demonstrate a producer that is faster than its consumer.

## Files and build

`src/main.c` is the entry point. Read `prj.conf` before building. Run commands
from the package root inside an initialized Zephyr workspace.

```sh
west build -p always -b YOUR_BOARD 25_queue_overload -d build/day5-25
west flash -d build/day5-25
```

For a suitable Linux native simulator environment, use native_sim/native/64 as the board and run with `west build -d build/day5-25 -t run`. A working Zephyr workspace and compatible toolchain are still required.

## Execution explained

The producer creates one record every 10 ms. The consumer waits 100 ms after each received record. An eight-record queue fills and records are dropped, which creates visible sequence gaps.

## Expected observation

A rising drop count and gaps in accepted sequence numbers.

Expected behavior is a teaching expectation, not captured target output.

## Experiment

Increase queue depth, then run longer. Explain why extra space cannot fix a permanent throughput mismatch.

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
