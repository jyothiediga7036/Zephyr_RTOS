# 09. PRE_KERNEL to APPLICATION ordering

**Type:** Portable kernel example  
**API baseline:** Zephyr 4.2  
**Verification:** authored and inspected source, not built or run against Zephyr here.

## Objective

Observe init levels and priority ordering without using unavailable early services.

## Files and build

`src/main.c` is the entry point. Read `prj.conf` before building. Run commands
from the package root inside an initialized Zephyr workspace.

```sh
west build -p always -b YOUR_BOARD 09_initialization_order -d build/day5-09
west flash -d build/day5-09
```

For a suitable Linux native simulator environment, use native_sim/native/64 as the board and run with `west build -d build/day5-09 -t run`. A working Zephyr workspace and compatible toolchain are still required.

## Execution explained

The linker arranges init entries. Zephyr executes each according to level and priority. The two POST_KERNEL callbacks demonstrate lower init priority numbers running first within the same level. These are not thread priorities.

## Expected observation

The marker string is 12PQA. Other drivers and system init routines also run between these markers.

Expected behavior is a teaching expectation, not captured target output.

## Experiment

Swap the two POST_KERNEL priorities. Also run west build -d build/day5-09 -t initlevels.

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
