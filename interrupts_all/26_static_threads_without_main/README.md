# 26. Static threads without an application main

**Type:** Portable kernel example  
**API baseline:** Zephyr 4.2  
**Verification:** authored and inspected source, not built or run against Zephyr here.

## Objective

Connect the earlier no-main question to static thread registration.

## Files and build

`src/main.c` is the entry point. Read `prj.conf` before building. Run commands
from the package root inside an initialized Zephyr workspace.

```sh
west build -p always -b YOUR_BOARD 26_static_threads_without_main -d build/day5-26
west flash -d build/day5-26
```

For a suitable Linux native simulator environment, use native_sim/native/64 as the board and run with `west build -d build/day5-26 -t run`. A working Zephyr workspace and compatible toolchain are still required.

## Execution explained

K_THREAD_DEFINE creates thread metadata and stack storage. Zephyr initializes these workers during startup and the scheduler runs them. The entry functions are not ordinary calls from application main.

## Expected observation

Four reports from each worker. Once they return and main has ended, idle work can continue.

Expected behavior is a teaching expectation, not captured target output.

## Experiment

Add int main(void) that prints once and returns. Explain why the registered worker threads still execute.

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
