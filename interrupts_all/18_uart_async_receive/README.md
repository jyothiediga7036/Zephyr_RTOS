# 18. Async RX double buffers and copied chunks

**Type:** Hardware UART async  
**API baseline:** Zephyr 4.2  
**Verification:** authored and inspected source, not built or run against Zephyr here.

## Objective

Track driver ownership independently from the worker queue and honor RX offsets.

## Files and build

`src/main.c` is the entry point. Read `prj.conf` before building. Run commands
from the package root inside an initialized Zephyr workspace.

```sh
west build -p always -b YOUR_BOARD 18_uart_async_receive -d build/day5-18
west flash -d build/day5-18
```



## Execution explained

A protected bit mask tracks two driver-owned buffers. The callback copies the exact RX_RDY range into independent queue records. A buffer becomes reusable only on RX_BUF_RELEASED. RX_BUF_REQUEST receives a claimed free buffer. Calls into the UART driver happen outside the pool lock. RX_DISABLED asks main to restart. The queue can drop bytes under overload and records that loss.

## Expected observation

Hex output on the separate console for bytes arriving at uartlab. Buffer release and replenishment allow continuous reception when the consumer keeps up.

Expected behavior is a teaching expectation, not captured target output.

## Experiment

Send data spanning more than 256 bytes. Reduce queue depth or delay the consumer. Check drops, released-buffer reuse and chunk boundaries. This example does not add protocol framing, flow control or a universal cache-maintenance policy.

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
