# 14. UART polled input and output

**Type:** Hardware UART  
**API baseline:** Zephyr 4.2  
**Verification:** authored and inspected source, not built or run against Zephyr here.

## Objective

Echo bytes using uart_poll_in and uart_poll_out.

## Files and build

`src/main.c` is the entry point. Read `prj.conf` before building. Run commands
from the package root inside an initialized Zephyr workspace.

```sh
west build -p always -b YOUR_BOARD 14_uart_polling -d build/day5-14
west flash -d build/day5-14
```



## Execution explained

The application checks one byte. If none is ready it sleeps briefly. A received byte is echoed with blocking polled output. The provided alias overlay is a template requiring a real controller.

## Expected observation

A terminal connected to uartlab receives its typed bytes back.

Expected behavior is a teaching expectation, not captured target output.

## Experiment

Disable terminal local echo. Compare slow typing with pasted bursts and explain receive overrun risk.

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
