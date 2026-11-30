# 23. A zero-latency IRQ while normal IRQs are locked

**Type:** QEMU Cortex-M3 only  
**API baseline:** Zephyr 4.2  
**Verification:** authored and inspected source, not built or run against Zephyr here.

## Objective

Observe the kernel masking distinction without calling kernel services from the handler.

## Files and build

`src/main.c` is the entry point. Read `prj.conf` before building. Run commands
from the package root inside an initialized Zephyr workspace.

```sh
west build -p always -b qemu_cortex_m3 23_zero_latency_irq -d build/day5-23
west build -d build/day5-23 -t run
```



## Execution explained

On the supported Cortex-M3 setup, the configured zero-latency priority remains unmasked by ordinary irq_lock. The handler only updates its dedicated word and returns zero. This does not measure physical latency or establish an SMP-safe handoff.

## Expected observation

The word is already 1 while the normal kernel interrupt lock remains held.

Expected behavior is a teaching expectation, not captured target output.

## Experiment

Compare with Example 20. Never add printk, k_sem_give, k_work_submit or a kernel lock to this handler. A real peripheral still requires its own source-servicing sequence.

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
