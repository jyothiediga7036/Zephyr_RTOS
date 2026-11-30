# 17. Async TX completion and abort handling

**Type:** Hardware UART async  
**API baseline:** Zephyr 4.2  
**Verification:** authored and inspected source, not built or run against Zephyr here.

## Objective

Keep a transmit buffer valid until the driver reports completion or abort.

## Files and build

`src/main.c` is the entry point. Read `prj.conf` before building. Run commands
from the package root inside an initialized Zephyr workspace.

```sh
west build -p always -b YOUR_BOARD 17_uart_async_transmit -d build/day5-17
west flash -d build/day5-17
```



## Execution explained

main submits one persistent RAM buffer and waits. The callback records the byte count and final status, then signals. On a timeout main requests abort and waits for its event. The buffer remains static even if no terminal event arrives.

## Expected observation

A TX_DONE event on a supported controller, or a clear setup/transfer/abort error path.

Expected behavior is a teaching expectation, not captured target output.

## Experiment

The buffer is already in static RAM. Verify that its exact RAM region is DMA-accessible for the chosen controller, and check alignment and cache requirements before hardware use.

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
