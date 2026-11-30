# 12. A button callback signals a worker

**Type:** Hardware GPIO  
**API baseline:** Zephyr 4.2  
**Verification:** authored and inspected source, not built or run against Zephyr here.

## Objective

Register a persistent GPIO callback before enabling the interrupt source.

## Files and build

`src/main.c` is the entry point. Read `prj.conf` before building. Run commands
from the package root inside an initialized Zephyr workspace.

```sh
west build -p always -b YOUR_BOARD 12_gpio_callback_signal -d build/day5-12
west flash -d build/day5-12
```



## Execution explained

The GPIO driver owns its IRQ and invokes the callback. The callback gives a binary semaphore. main handles the signal in thread context. This initial version deliberately has no debounce.

## Expected observation

Active edges wake the worker. Contact bounce may produce extra observations and some signals may merge.

Expected behavior is a teaching expectation, not captured target output.

## Experiment

Compare active-edge and both-edge modes. Then run Example 13 to add a debounce policy.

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
