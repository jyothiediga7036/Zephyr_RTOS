# 19. Timer and button records reach one worker

**Type:** Hardware GPIO, optional sw0  
**API baseline:** Zephyr 4.2  
**Verification:** authored and inspected source, not built or run against Zephyr here.

## Objective

Combine event producers without performing reporting in the ISR.

## Files and build

`src/main.c` is the entry point. Read `prj.conf` before building. Run commands
from the package root inside an initialized Zephyr workspace.

```sh
west build -p always -b YOUR_BOARD 19_combined_event_monitor -d build/day5-19
west flash -d build/day5-19
```



## Execution explained

Both callback paths send the same fixed-size event type. Each source has its own sequence counter. main is the processing worker. Without sw0 the program runs with timer events only. The raw button input is intentionally not debounced.

## Expected observation

source 0 reports periodic timer events and source 1 reports active button edges when a supported button exists.

Expected behavior is a teaching expectation, not captured target output.

## Experiment

Use Example 13 to replace raw button events with accepted stable transitions. Keep event producers non-blocking and count rejected records.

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
