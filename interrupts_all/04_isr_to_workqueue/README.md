# 04. Offloading with a separate event count

**Type:** Portable kernel example  
**API baseline:** Zephyr 4.2  
**Verification:** authored and inspected source, not built or run against Zephyr here.

## Objective

Separate event counting from a coalescing work item.

## Files and build

`src/main.c` is the entry point. Read `prj.conf` before building. Run commands
from the package root inside an initialized Zephyr workspace.

```sh
west build -p always -b YOUR_BOARD 04_isr_to_workqueue -d build/day5-04
west flash -d build/day5-04
```

For a suitable Linux native simulator environment, use native_sim/native/64 as the board and run with `west build -d build/day5-04 -t run`. A working Zephyr workspace and compatible toolchain are still required.

## Execution explained

Each expiry increments pending and requests the same persistent work item. The handler atomically takes the pending count. Work requests can combine while the counter preserves the number represented by a batch. Keep the system workqueue handler brief.

## Expected observation

Several batches and zero remaining pending events in the normal single-CPU demonstration.

Expected behavior is a teaching expectation, not captured target output.

## Experiment

Shorten the timer period. Compare work-handler invocations with events per batch. For SMP shutdown, add explicit synchronization with any in-flight producer callback.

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
