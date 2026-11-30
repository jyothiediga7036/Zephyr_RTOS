# 10. Device config, data, API and two instances

**Type:** Portable kernel example  
**API baseline:** Zephyr 4.2  
**Verification:** authored and inspected source, not built or run against Zephyr here.

## Objective

Exercise a real device-object definition backed by synthetic RAM state.

## Files and build

`src/main.c` is the entry point. Read `prj.conf` before building. Run commands
from the package root inside an initialized Zephyr workspace.

```sh
west build -p always -b YOUR_BOARD 10_device_model_instances -d build/day5-10
west flash -d build/day5-10
```

For a suitable Linux native simulator environment, use native_sim/native/64 as the board and run with `west build -d build/day5-10 -t run`. A working Zephyr workspace and compatible toolchain are still required.

## Execution explained

The YAML binding validates initial-value. CMake compiles the driver. DT_INST_FOREACH_STATUS_OKAY creates one device per enabled matching node. Each instance owns its const config and mutable data. main checks readiness and calls the private API.

## Expected observation

demo0 starts at 10 and demo1 at 100. Updating demo0 to 42 leaves demo1 at 100.

Expected behavior is a teaching expectation, not captured target output.

## Experiment

Change one initial-value, inspect zephyr.dts, and place a breakpoint in demo_init. This is a private supervisor API, not a complete hardware driver or userspace subsystem.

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
