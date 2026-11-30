# TechDhaba Zephyr Day 5: Code for every topic

**Trainer:** Prashant Soni  
**Baseline:** Zephyr 4.2  
**Contents:** 26 independent example applications, a topic map, and one host test.

## Start here

1. Read the table and select one example.
2. Open its README, src/main.c, CMakeLists.txt and prj.conf in VS Code.
3. Activate your existing Zephyr workspace and select your exact board target.
4. Build one application at a time with a separate build directory.

The five earlier labs are expanded here. The original files are preserved in
their existing source items. Portable examples use real Zephyr kernel APIs, not
host simulations of Zephyr. Native simulator execution requires a supported host.
QEMU IRQ examples explicitly target qemu_cortex_m3 and software-pend a spare IRQ.
GPIO and UART projects use devicetree aliases and need matching hardware setup.

## Examples

| No. | Topic | Folder | Type |
| --- | --- | --- | --- |
| 01 | Who executes each callback? | [01_callback_context](01_callback_context/README.md) | Portable kernel example |
| 02 | A short ISR wakes a thread | [02_isr_to_semaphore](02_isr_to_semaphore/README.md) | Portable kernel example |
| 03 | Copied event records and timestamps | [03_isr_to_message_queue](03_isr_to_message_queue/README.md) | Portable kernel example |
| 04 | Offloading with a separate event count | [04_isr_to_workqueue](04_isr_to_workqueue/README.md) | Portable kernel example |
| 05 | A one-shot timer and status synchronization | [05_one_shot_timer](05_one_shot_timer/README.md) | Portable kernel example |
| 06 | Periodic timers, stop and restart | [06_periodic_stop_restart](06_periodic_stop_restart/README.md) | Portable kernel example |
| 07 | Rescheduling a delayed job | [07_delayable_work](07_delayable_work/README.md) | Portable kernel example |
| 08 | Measuring a software handoff delay | [08_timestamp_worker_delay](08_timestamp_worker_delay/README.md) | Portable kernel example |
| 09 | PRE_KERNEL to APPLICATION ordering | [09_initialization_order](09_initialization_order/README.md) | Portable kernel example |
| 10 | Device config, data, API and two instances | [10_device_model_instances](10_device_model_instances/README.md) | Portable kernel example |
| 11 | GPIO output and active-low flags | [11_gpio_logical_output](11_gpio_logical_output/README.md) | Hardware GPIO |
| 12 | A button callback signals a worker | [12_gpio_callback_signal](12_gpio_callback_signal/README.md) | Hardware GPIO |
| 13 | Delayed-work debounce with an edge-generation check | [13_gpio_debounce](13_gpio_debounce/README.md) | Hardware GPIO |
| 14 | UART polled input and output | [14_uart_polling](14_uart_polling/README.md) | Hardware UART |
| 15 | UART interrupt-driven receive | [15_uart_irq_receive](15_uart_irq_receive/README.md) | Hardware UART |
| 16 | UART TX FIFO progress and interrupt shutdown | [16_uart_irq_transmit](16_uart_irq_transmit/README.md) | Hardware UART |
| 17 | Async TX completion and abort handling | [17_uart_async_transmit](17_uart_async_transmit/README.md) | Hardware UART async |
| 18 | Async RX double buffers and copied chunks | [18_uart_async_receive](18_uart_async_receive/README.md) | Hardware UART async |
| 19 | Timer and button records reach one worker | [19_combined_event_monitor](19_combined_event_monitor/README.md) | Hardware GPIO, optional sw0 |
| 20 | Static IRQ_CONNECT and masking | [20_static_irq_connect](20_static_irq_connect/README.md) | QEMU Cortex-M3 only |
| 21 | Runtime irq_connect_dynamic | [21_dynamic_irq_connect](21_dynamic_irq_connect/README.md) | QEMU Cortex-M3 only |
| 22 | A direct ISR without kernel calls | [22_direct_irq](22_direct_irq/README.md) | QEMU Cortex-M3 only |
| 23 | A zero-latency IRQ while normal IRQs are locked | [23_zero_latency_irq](23_zero_latency_irq/README.md) | QEMU Cortex-M3 only |
| 24 | Interrupt priorities and nesting | [24_irq_priority_nesting](24_irq_priority_nesting/README.md) | QEMU Cortex-M3 only |
| 25 | Queue overflow and a visible loss policy | [25_queue_overload](25_queue_overload/README.md) | Portable kernel example |
| 26 | Static threads without an application main | [26_static_threads_without_main](26_static_threads_without_main/README.md) | Portable kernel example |

## Topic coverage

TOPIC_MAP.csv maps all 78 lesson sections to concrete examples or the references.
Conceptual and repeated sections intentionally share a relevant application.
Every application has its own build/config files and explanation. Short textbook
fragments are expanded into full source with persistent callback objects.

## Generic hardware setup

- led0: a GPIO LED node with the correct active-low flags.
- sw0: a GPIO button node with a defined input level and interrupt support.
- uartlab: a free UART with pinctrl, baud, and any driver-specific DMA resources.
- Check schematic routing, TX/RX crossing, common ground and logic voltage.
- Keep the lab UART separate from console, shell, logging and other UART users.
- Select exactly one callback API style on a UART at a time.

No STM32 or NXP pin assignment is invented. uart.overlay.example is intentionally
not an automatically applied .overlay. Edit it for your actual board first.
For async/DMA, verify RAM reachability, alignment and cache policy in the driver.

## Expected output and experiments

Each README describes what learners should observe and what parameter to change.
Expected output is illustrative, not captured hardware output. Build/flash/run
commands assume the required SDK, modules and hardware are already configured.

## Verification limits

No west executable, Zephyr checkout, Zephyr SDK, CMake or QEMU was available in the
authoring environment. None of the 26 firmware applications was built or run here.
The package structure and source were inspected. The separate GCC host test checks
the actual RX buffer ownership helper only. See VALIDATION.md for its result.

## Source navigation

Use a breakpoint in main, a timer handler, a work handler, a GPIO callback, a UART
callback, and demo_init to observe who calls each function. Avoid evaluating
blocking APIs from ISR breakpoints. Breakpoints change timing measurements.
