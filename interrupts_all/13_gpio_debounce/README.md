# 13. Delayed-work debounce with an edge-generation check

**Type:** Hardware GPIO  
**API baseline:** Zephyr 4.2  
**Verification:** authored and inspected source, not built or run against Zephyr here.

## Objective

Accept a state only after a quiet interval in the observed callback stream.

## Files and build

`src/main.c` is the entry point. Read `prj.conf` before building. Run commands
from the package root inside an initialized Zephyr workspace.

```sh
west build -p always -b YOUR_BOARD 13_gpio_debounce -d build/day5-13
west flash -d build/day5-13
```



## Execution explained

Each observed edge stores a timestamp and increments generation under a short spinlock. The delayed handler checks the interval, reads GPIO outside the lock, then rejects its sample if a new edge arrived during the read. Reporting occurs outside the lock. This concerns observed edges, not a proof about unobserved physical transitions.

## Expected observation

Stable press and release reports with fewer accepted states than raw bounce edges.

Expected behavior is a teaching expectation, not captured target output.

## Experiment

Vary QUIET_MS after measuring the switch. Add a raw edge counter and compare. The generation comparison assumes fewer than 2^32 edges during one check.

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
