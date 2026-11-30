# 03. Copied event records and timestamps

**Type:** Portable kernel example  
**API baseline:** Zephyr 4.2  
**Verification:** authored and inspected source, not built or run against Zephyr here.

## Objective

Preserve a sequence and timestamp for each accepted event.

## Files and build

`src/main.c` is the entry point. Read `prj.conf` before building. Run commands
from the package root inside an initialized Zephyr workspace.

```sh
west build -p always -b YOUR_BOARD 03_isr_to_message_queue -d build/day5-03
west flash -d build/day5-03
```

For a suitable Linux native simulator environment, use native_sim/native/64 as the board and run with `west build -d build/day5-03 -t run`. A working Zephyr workspace and compatible toolchain are still required.

## Execution explained

The expiry callback creates a small local record and puts a copy into a message queue with K_NO_WAIT. main receives a copy. The atomic drop count records rejected puts. No pointer to the callback local record escapes.

## Expected observation

Twenty records with sequence numbers and timestamps. A quiet system usually has no drops.

Expected behavior is a teaching expectation, not captured target output.

## Experiment

Compare the timestamp saved by the callback with main receive time. This interval includes scheduling delay, not external interrupt detection latency.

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
