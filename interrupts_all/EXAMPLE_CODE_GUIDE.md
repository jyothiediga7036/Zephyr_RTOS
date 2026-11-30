# TechDhaba Zephyr Day 5: Example Code Guide

**Prashant Soni | Zephyr 4.2 | 26 example applications**

This companion expands the Day 5 lesson into source code. The ZIP contains independent project directories. This guide includes every application source and configuration for easy teaching and review.

## Build and hardware prerequisites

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


## Topic-to-example mapping

| Lesson section | Topic | Examples |
| --- | --- | --- |
| 01 | Zephyr Day 5 | 01 |
| 02 | What you will learn | 01 |
| 03 | Our event-monitor example | 19 |
| 04 | A suggested teaching day | 19 |
| 05 | What Days 3 and 4 gave us | 02, 03, 04 |
| 06 | Who calls this function? | 01, 26 |
| 07 | An interrupt is an urgent notification | 20 |
| 08 | Polling and interrupts | 14, 15 |
| 09 | The interrupt path | 20, 24 |
| 10 | IRQ priority and thread priority | 24 |
| 11 | A short ISR has a clear job | 20 |
| 12 | Calls inside a regular ISR | 02, 03, 04 |
| 13 | A static interrupt connection | 20 |
| 14 | A dynamic interrupt connection | 21 |
| 15 | Static and dynamic are different | 20, 21, 22 |
| 16 | A direct ISR has a shorter entry path | 22 |
| 17 | Zero-latency interrupts have strict rules | 23 |
| 18 | Direct and zero-latency | 22, 23 |
| 19 | A worker finishes the longer job | 02, 03, 04 |
| 20 | A semaphore signals an event | 02 |
| 21 | A message queue carries a small record | 03 |
| 22 | One work item can combine requests | 04 |
| 23 | A kernel timer watches the system clock | 05, 06 |
| 24 | A one-shot timer expires once | 05 |
| 25 | A periodic timer repeats | 06 |
| 26 | The expiry handler stays short | 02 |
| 27 | Timer expiry and delayed work | 07 |
| 28 | Stopping and restarting a timer | 06 |
| 29 | A timestamp and a worker delay | 08 |
| 30 | Timer events reach a worker | 03 |
| 31 | A queue overflow experiment | 25 |
| 32 | A device object represents one instance | 10 |
| 33 | The useful fields in struct device | 10 |
| 34 | The application calls a subsystem API | 10, 14 |
| 35 | What devicetree contributes | 10 |
| 36 | Description, build and runtime | 10 |
| 37 | Initialization follows ordered levels | 09 |
| 38 | Initialization priority is another number | 09 |
| 39 | DEVICE_DT_GET and readiness | 10 |
| 40 | SYS_INIT runs a boot function | 09 |
| 41 | A software device teaches the structure | 10 |
| 42 | Read-only configuration and mutable state | 10 |
| 43 | A small API table | 10 |
| 44 | Creating each device instance | 10 |
| 45 | The lab binding and overlay | 10 |
| 46 | A driver debugging checklist | 10 |
| 47 | GPIO describes a digital pin | 11 |
| 48 | A devicetree GPIO specification | 11, 12 |
| 49 | Logical state and electrical level | 11 |
| 50 | A GPIO callback receives the event | 12 |
| 51 | Callback registration and interrupt enable | 12 |
| 52 | One press may create several edges | 13 |
| 53 | Delayed work checks the settled input | 13 |
| 54 | The debounce handler runs in a thread | 13 |
| 55 | A debounced button and LED | 13 |
| 56 | UART carries a stream of bytes | 14 |
| 57 | The three UART access modes | 14, 15, 17, 18 |
| 58 | Polling starts with simple calls | 14 |
| 59 | A dedicated lab UART avoids contention | 14 |
| 60 | Interrupt-driven RX needs a callback | 15 |
| 61 | The RX callback drains available bytes | 15 |
| 62 | Interrupt-driven TX needs progress tracking | 16 |
| 63 | The async API owns buffers temporarily | 17 |
| 64 | Important async events | 17, 18 |
| 65 | RX data uses an offset and a length | 18 |
| 66 | Two buffers allow continuous reception | 18 |
| 67 | DMA still needs CPU coordination | 17, 18 |
| 68 | Configuration selects an API | 14, 15, 17, 18 |
| 69 | Wiring and terminal checks | 14 |
| 70 | The same echo task in two modes | 14, 15 |
| 71 | An interrupt storm | 16, 20 |
| 72 | A UART with no visible output | 14, 15, 17, 18 |
| 73 | The event path needs a loss policy | 25 |
| 74 | A combined event monitor | 19 |
| 75 | Questions to check understanding | 01, 20, 23, 18 |
| 76 | More questions for driver work | 04, 10, 18 |
| 77 | What learners should now demonstrate | 19 |
| 78 | Official reference material |  |

## Example 01: Who executes each callback?

**Portable kernel example**

Observe thread context and timer interrupt context without printing in the ISR.

**How it works**

main starts a one-shot timer. The expiry callback records its context and submits a work item. The workqueue thread records its own context and signals main. The semaphore orders the writes before main reads them.

**Expected observation**

main reports 0, timer expiry reports 1, and the work handler reports 0.

**Try this change**

Put breakpoints in all three functions. Identify the active execution context and call stack.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

/* The callback records context. Only main prints the result. */
K_SEM_DEFINE(expired, 0, 1);
static bool callback_was_isr;
static bool work_was_isr;
static void work_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    work_was_isr = k_is_in_isr();
    k_sem_give(&expired); /* Publishes the stored result to main. */
}
K_WORK_DEFINE(job, work_handler);
static void timer_handler(struct k_timer *timer)
{
    ARG_UNUSED(timer);
    callback_was_isr = k_is_in_isr();
    (void)k_work_submit(&job);
}
K_TIMER_DEFINE(timer, timer_handler, NULL);
int main(void)
{
    printk("main ISR context: %d\n", k_is_in_isr());
    k_timer_start(&timer, K_MSEC(100), K_NO_WAIT);
    int ret = k_sem_take(&expired, K_SECONDS(2));
    if (ret != 0) { return ret; }
    printk("timer ISR context: %d, work ISR context: %d\n",
           callback_was_isr, work_was_isr);
    return 0;
}

````


## Example 02: A short ISR wakes a thread

**Portable kernel example**

Use the Day 4 semaphore to connect timer ISR context to thread processing.

**How it works**

The timer expiry gives a token. main waits for it, then processes the notification. A binary semaphore stores at most one pending token.

**Expected observation**

Six worker reports, approximately one every 250 ms under light load.

**Try this change**

Add k_msleep(1000) after each report. Explain why multiple timer expiries can combine into one pending token.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

K_SEM_DEFINE(ready, 0, 1);
static void expired(struct k_timer *timer)
{
    ARG_UNUSED(timer);
    k_sem_give(&ready); /* ISR-safe signal. No blocking operation. */
}
K_TIMER_DEFINE(source, expired, NULL);
int main(void)
{
    k_timer_start(&source, K_MSEC(250), K_MSEC(250));
    for (int i = 0; i < 6; ++i) {
        int ret = k_sem_take(&ready, K_SECONDS(2));
        if (ret != 0) { k_timer_stop(&source); return ret; }
        printk("Worker handles notification %d\n", i + 1);
    }
    k_timer_stop(&source);
    return 0;
}

````


## Example 03: Copied event records and timestamps

**Portable kernel example**

Preserve a sequence and timestamp for each accepted event.

**How it works**

The expiry callback creates a small local record and puts a copy into a message queue with K_NO_WAIT. main receives a copy. The atomic drop count records rejected puts. No pointer to the callback local record escapes.

**Expected observation**

Twenty records with sequence numbers and timestamps. A quiet system usually has no drops.

**Try this change**

Compare the timestamp saved by the callback with main receive time. This interval includes scheduling delay, not external interrupt detection latency.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
/* Synthetic timer events. No external interrupt or GPIO is required. */
#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>
#include <zephyr/sys/printk.h>

#define TIMER_MS 250
#define WORKER_MS 0

struct event {
    uint32_t sequence;
    uint32_t time_ms;
};
K_MSGQ_DEFINE(events, sizeof(struct event), 8, 4);
static atomic_t dropped;
static uint32_t next_sequence; /* Only the timer expiry handler writes this. */

static void expired(struct k_timer *timer)
{
    ARG_UNUSED(timer);
    struct event e = {
        .sequence = ++next_sequence,
        .time_ms = k_uptime_get_32(),
    };
    /* This callback runs in system clock interrupt context. Never wait here. */
    if (k_msgq_put(&events, &e, K_NO_WAIT) != 0) {
        atomic_inc(&dropped);
    }
}
K_TIMER_DEFINE(tick, expired, NULL);

int main(void)
{
    printk("Lab 1: timer events, period=%d ms\n", TIMER_MS);
    k_timer_start(&tick, K_MSEC(TIMER_MS), K_MSEC(TIMER_MS));
    for (int i = 0; i < 20; ++i) {
        struct event e;
        int ret = k_msgq_get(&events, &e, K_SECONDS(5));
        if (ret != 0) {
            printk("No event within timeout: %d\n", ret);
            break;
        }
        uint32_t delay = k_uptime_get_32() - e.time_ms;
        printk("seq=%u time_ms=%u worker_delay_ms=%u dropped=%ld\n",
               e.sequence, e.time_ms, delay, (long)atomic_get(&dropped));
        if (WORKER_MS > 0) {
            k_msleep(WORKER_MS);
        }
    }
    k_timer_stop(&tick);
    printk("Lab finished. dropped=%ld\n", (long)atomic_get(&dropped));
    return 0;
}

````


## Example 04: Offloading with a separate event count

**Portable kernel example**

Separate event counting from a coalescing work item.

**How it works**

Each expiry increments pending and requests the same persistent work item. The handler atomically takes the pending count. Work requests can combine while the counter preserves the number represented by a batch. Keep the system workqueue handler brief.

**Expected observation**

Several batches and zero remaining pending events in the normal single-CPU demonstration.

**Try this change**

Shorten the timer period. Compare work-handler invocations with events per batch. For SMP shutdown, add explicit synchronization with any in-flight producer callback.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

static atomic_t pending;
static atomic_t submit_errors;
static void report(struct k_work *work)
{
    ARG_UNUSED(work);
    /* Exchange takes one snapshot and resets the pending count atomically. */
    long batch = (long)atomic_set(&pending, 0);
    if (batch > 0) { printk("Work handler processes %ld events\n", batch); }
}
K_WORK_DEFINE(report_work, report);
static void expired(struct k_timer *timer)
{
    ARG_UNUSED(timer);
    atomic_inc(&pending);
    if (k_work_submit(&report_work) < 0) { atomic_inc(&submit_errors); }
}
K_TIMER_DEFINE(source, expired, NULL);
int main(void)
{
    k_timer_start(&source, K_MSEC(100), K_MSEC(100));
    k_msleep(1500);
    k_timer_stop(&source);
    /* This teaching example uses one CPU. The source is now stopped. */
    static struct k_work_sync sync;
    (void)k_work_flush(&report_work, &sync);
    printk("Unprocessed=%ld submit_errors=%ld\n",
           (long)atomic_get(&pending), (long)atomic_get(&submit_errors));
    return 0;
}

````


## Example 05: A one-shot timer and status synchronization

**Portable kernel example**

Explain first delay, zero period, and reading the timer expiry count.

**How it works**

main blocks on timer status. One expiry wakes it. A zero period makes the timer stop automatically. Reading timer status consumes the reported expiry count.

**Expected observation**

First count is 1, then the later status read is 0.

**Try this change**

Change the zero period to K_MSEC(200) and compare the behavior.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

/* No expiry function is required when a thread reads timer status. */
K_TIMER_DEFINE(deadline, NULL, NULL);
int main(void)
{
    printk("Start one-shot deadline\n");
    k_timer_start(&deadline, K_MSEC(500), K_NO_WAIT);
    uint32_t expirations = k_timer_status_sync(&deadline);
    printk("One-shot expirations=%u\n", expirations);
    k_msleep(700);
    printk("New expirations=%u\n", k_timer_status_get(&deadline));
    return 0;
}

````


## Example 06: Periodic timers, stop and restart

**Portable kernel example**

Observe the difference between initial duration and repeat period.

**How it works**

The first expiry follows about 100 ms after each start. Later expiries follow the 300 ms period. Stop removes future expiry scheduling. A new start resets status and starts a fresh duration.

**Expected observation**

Two groups of three reports, separated by the stop interval.

**Try this change**

Make printing or processing slower than the timer period. Explain why a status read can report multiple expirations.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

K_TIMER_DEFINE(heartbeat, NULL, NULL);
int main(void)
{
    for (int round = 0; round < 2; ++round) {
        k_timer_start(&heartbeat, K_MSEC(100), K_MSEC(300));
        for (int i = 0; i < 3; ++i) {
            uint32_t n = k_timer_status_sync(&heartbeat);
            printk("round=%d expiry_count=%u uptime=%lld\n", round, n,
                   (long long)k_uptime_get());
        }
        k_timer_stop(&heartbeat);
        printk("Stopped for 500 ms\n");
        k_msleep(500);
    }
    return 0;
}

````


## Example 07: Rescheduling a delayed job

**Portable kernel example**

Show that delayed work runs in a thread and can have its deadline restarted.

**How it works**

main first schedules a one-second delay, then replaces it with a 250 ms delay after a short sleep. The system workqueue executes the handler when it can. A busy workqueue adds delay.

**Expected observation**

One handler call around 350 ms after main begins, plus timing and queue overhead.

**Try this change**

Replace reschedule with schedule. Compare how an already scheduled item responds.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

K_SEM_DEFINE(done, 0, 1);
static void handler(struct k_work *work)
{
    ARG_UNUSED(work);
    printk("Delayed handler runs at %lld ms\n", (long long)k_uptime_get());
    k_sem_give(&done);
}
K_WORK_DELAYABLE_DEFINE(delayed, handler);
int main(void)
{
    int ret = k_work_schedule(&delayed, K_SECONDS(1));
    if (ret < 0) { return ret; }
    k_msleep(100);
    ret = k_work_reschedule(&delayed, K_MSEC(250));
    if (ret < 0) { return ret; }
    /* Work becomes eligible about 250 ms after the reschedule. */
    return k_sem_take(&done, K_SECONDS(2));
}

````


## Example 08: Measuring a software handoff delay

**Portable kernel example**

Measure callback-to-thread delay without claiming physical IRQ latency.

**How it works**

A one-shot producer writes the cycle count and signals. main subtracts using unsigned arithmetic, which handles one 32-bit wrap for a suitably short interval. No second producer can overwrite the timestamp.

**Expected observation**

A target-dependent cycle and microsecond interval. It may round to zero on some counters.

**Try this change**

Add a more urgent worker. Observe the scheduling contribution. Counter frequency changes and long intervals require a more careful measurement method.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

K_SEM_DEFINE(ready, 0, 1);
static uint32_t produced_cycles;
static void expired(struct k_timer *timer)
{
    ARG_UNUSED(timer);
    produced_cycles = k_cycle_get_32();
    k_sem_give(&ready); /* Orders the timestamp before the reader. */
}
K_TIMER_DEFINE(source, expired, NULL);
int main(void)
{
    k_timer_start(&source, K_MSEC(100), K_NO_WAIT);
    int ret = k_sem_take(&ready, K_SECONDS(2));
    if (ret != 0) { return ret; }
    uint32_t received_cycles = k_cycle_get_32();
    uint32_t delta = received_cycles - produced_cycles;
    printk("Handoff cycles=%u approximate_us=%u\n", delta,
           k_cyc_to_us_floor32(delta));
    return 0;
}

````


## Example 09: PRE_KERNEL to APPLICATION ordering

**Portable kernel example**

Observe init levels and priority ordering without using unavailable early services.

**How it works**

The linker arranges init entries. Zephyr executes each according to level and priority. The two POST_KERNEL callbacks demonstrate lower init priority numbers running first within the same level. These are not thread priorities.

**Expected observation**

The marker string is 12PQA. Other drivers and system init routines also run between these markers.

**Try this change**

Swap the two POST_KERNEL priorities. Also run west build -d build/day5-09 -t initlevels.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

#include <zephyr/init.h>
/* Early functions only append bytes. No sleeping, printing or kernel locks. */
static char order[8];
static unsigned int used;
static int pre1(void) { order[used++] = '1'; return 0; }
static int pre2(void) { order[used++] = '2'; return 0; }
static int post_early(void) { order[used++] = 'P'; return 0; }
static int post_later(void) { order[used++] = 'Q'; return 0; }
static int application(void) { order[used++] = 'A'; return 0; }
SYS_INIT(pre1, PRE_KERNEL_1, 90);
SYS_INIT(pre2, PRE_KERNEL_2, 90);
SYS_INIT(post_early, POST_KERNEL, 80);
SYS_INIT(post_later, POST_KERNEL, 81);
SYS_INIT(application, APPLICATION, 90);
int main(void)
{
    order[used] = '\0';
    printk("Our init markers: %s, then main\n", order);
    return 0;
}

````


## Example 10: Device config, data, API and two instances

**Portable kernel example**

Exercise a real device-object definition backed by synthetic RAM state.

**How it works**

The YAML binding validates initial-value. CMake compiles the driver. DT_INST_FOREACH_STATUS_OKAY creates one device per enabled matching node. Each instance owns its const config and mutable data. main checks readiness and calls the private API.

**Expected observation**

demo0 starts at 10 and demo1 at 100. Updating demo0 to 42 leaves demo1 at 100.

**Try this change**

Change one initial-value, inspect zephyr.dts, and place a breakpoint in demo_init. This is a private supervisor API, not a complete hardware driver or userspace subsystem.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)
target_sources(app PRIVATE src/demo_driver.c)
target_include_directories(app PRIVATE include)

````

### app.overlay

````dts
/ {
    demo0: demo0 { compatible = "techdhaba,day5-demo"; initial-value = <10>; status = "okay"; };
    demo1: demo1 { compatible = "techdhaba,day5-demo"; initial-value = <100>; status = "okay"; };
};

````

### dts/bindings/misc/techdhaba,day5-demo.yaml

````yaml
description: Synthetic RAM-backed device for the TechDhaba Day 5 lab
compatible: "techdhaba,day5-demo"
include: base.yaml
properties:
  initial-value:
    type: int
    required: true
    description: Initial value of the synthetic device

````

### include/demo.h

````c
/* SPDX-License-Identifier: Apache-2.0 */
#ifndef TECHDHABA_DEMO_H_
#define TECHDHABA_DEMO_H_
#include <zephyr/device.h>
#include <stdint.h>
/* Private supervisor-only API. This is not a generated userspace subsystem. */
struct demo_api {
    int (*read)(const struct device *dev, uint32_t *value);
    int (*write)(const struct device *dev, uint32_t value);
};
static inline int demo_read(const struct device *dev, uint32_t *value)
{
    const struct demo_api *api = (const struct demo_api *)dev->api;
    return api->read(dev, value);
}
static inline int demo_write(const struct device *dev, uint32_t value)
{
    const struct demo_api *api = (const struct demo_api *)dev->api;
    return api->write(dev, value);
}
#endif

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y

````

### src/demo_driver.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#define DT_DRV_COMPAT techdhaba_day5_demo
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <errno.h>
#include "demo.h"

struct demo_config { uint32_t initial_value; };
struct demo_data {
    struct k_spinlock lock;
    uint32_t value;
};

static int demo_read_impl(const struct device *dev, uint32_t *value)
{
    if (value == NULL) { return -EINVAL; }
    struct demo_data *data = dev->data;
    k_spinlock_key_t key = k_spin_lock(&data->lock);
    *value = data->value;
    k_spin_unlock(&data->lock, key);
    return 0;
}
static int demo_write_impl(const struct device *dev, uint32_t value)
{
    struct demo_data *data = dev->data;
    k_spinlock_key_t key = k_spin_lock(&data->lock);
    data->value = value;
    k_spin_unlock(&data->lock, key);
    return 0;
}
static int demo_init(const struct device *dev)
{
    const struct demo_config *config = dev->config;
    struct demo_data *data = dev->data;
    data->value = config->initial_value;
    return 0;
}
static const struct demo_api demo_api = {
    .read = demo_read_impl,
    .write = demo_write_impl,
};
#define DEMO_DEFINE(inst)                                                   \
    static struct demo_data demo_data_##inst;                              \
    static const struct demo_config demo_config_##inst = {                 \
        .initial_value = DT_INST_PROP(inst, initial_value),                \
    };                                                                    \
    DEVICE_DT_INST_DEFINE(inst, demo_init, NULL, &demo_data_##inst,          \
                          &demo_config_##inst, POST_KERNEL, 80, &demo_api);
DT_INST_FOREACH_STATUS_OKAY(DEMO_DEFINE)

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

#include <zephyr/device.h>
#include "demo.h"
int main(void)
{
    const struct device *a = DEVICE_DT_GET(DT_NODELABEL(demo0));
    const struct device *b = DEVICE_DT_GET(DT_NODELABEL(demo1));
    if (!device_is_ready(a) || !device_is_ready(b)) { return -ENODEV; }
    uint32_t va, vb;
    int ret = demo_read(a, &va);
    if (ret != 0) { return ret; }
    ret = demo_read(b, &vb);
    if (ret != 0) { return ret; }
    printk("Initial: demo0=%u demo1=%u\n", va, vb);
    ret = demo_write(a, 42);
    if (ret != 0) { return ret; }
    ret = demo_read(a, &va);
    if (ret != 0) { return ret; }
    ret = demo_read(b, &vb);
    if (ret != 0) { return ret; }
    printk("Updated: demo0=%u demo1=%u\n", va, vb);
    return (va == 42 && vb == 100) ? 0 : -EIO;
}

````


## Example 11: GPIO output and active-low flags

**Hardware GPIO**

Let devicetree translate logical active state into the correct electrical level.

**How it works**

gpio_pin_set_dt applies the active-low flag in the GPIO specification. Logical 1 requests the LED active state even if the physical pin must go low.

**Expected observation**

The LED follows logical off/on requests. Verify the board LED polarity.

**Try this change**

Compare gpio_pin_get_dt with gpio_pin_get_raw from the API on the actual controller. Do not change DTS polarity unless the schematic supports the change.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y
CONFIG_GPIO=y

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#if !DT_NODE_HAS_STATUS_OKAY(DT_ALIAS(led0))
#error "Define an enabled led0 GPIO alias for this board"
#endif
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
int main(void)
{
    if (!gpio_is_ready_dt(&led)) { return -ENODEV; }
    int ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
    if (ret < 0) { return ret; }
    for (int i = 0; i < 6; ++i) {
        int active = i % 2;
        ret = gpio_pin_set_dt(&led, active);
        if (ret < 0) { return ret; }
        printk("Requested logical active=%d\n", active);
        k_msleep(400);
    }
    return gpio_pin_set_dt(&led, 0);
}

````


## Example 12: A button callback signals a worker

**Hardware GPIO**

Register a persistent GPIO callback before enabling the interrupt source.

**How it works**

The GPIO driver owns its IRQ and invokes the callback. The callback gives a binary semaphore. main handles the signal in thread context. This initial version deliberately has no debounce.

**Expected observation**

Active edges wake the worker. Contact bounce may produce extra observations and some signals may merge.

**Try this change**

Compare active-edge and both-edge modes. Then run Example 13 to add a debounce policy.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y
CONFIG_GPIO=y

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#if !DT_NODE_HAS_STATUS_OKAY(DT_ALIAS(sw0))
#error "Define an enabled sw0 GPIO button alias"
#endif
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios);
static struct gpio_callback cb;
K_SEM_DEFINE(pressed, 0, 1);
static void button_cb(const struct device *port, struct gpio_callback *callback,
                      gpio_port_pins_t pins)
{
    ARG_UNUSED(port); ARG_UNUSED(callback); ARG_UNUSED(pins);
    k_sem_give(&pressed); /* Keep the hardware callback brief. */
}
int main(void)
{
    if (!gpio_is_ready_dt(&button)) { return -ENODEV; }
    int ret = gpio_pin_configure_dt(&button, GPIO_INPUT);
    if (ret < 0) { return ret; }
    gpio_init_callback(&cb, button_cb, BIT(button.pin));
    ret = gpio_add_callback(button.port, &cb);
    if (ret < 0) { return ret; }
    ret = gpio_pin_interrupt_configure_dt(&button, GPIO_INT_EDGE_TO_ACTIVE);
    if (ret < 0) { (void)gpio_remove_callback(button.port, &cb); return ret; }
    while (1) {
        ret = k_sem_take(&pressed, K_FOREVER);
        if (ret == 0) { printk("Worker observed active edge\n"); }
    }
}

````


## Example 13: Delayed-work debounce with an edge-generation check

**Hardware GPIO**

Accept a state only after a quiet interval in the observed callback stream.

**How it works**

Each observed edge stores a timestamp and increments generation under a short spinlock. The delayed handler checks the interval, reads GPIO outside the lock, then rejects its sample if a new edge arrived during the read. Reporting occurs outside the lock. This concerns observed edges, not a proof about unobserved physical transitions.

**Expected observation**

Stable press and release reports with fewer accepted states than raw bounce edges.

**Try this change**

Vary QUIET_MS after measuring the switch. Add a raw edge counter and compare. The generation comparison assumes fewer than 2^32 edges during one check.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y
CONFIG_GPIO=y
CONFIG_SYSTEM_WORKQUEUE_STACK_SIZE=2048

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#if !DT_NODE_HAS_STATUS_OKAY(DT_ALIAS(sw0))
#error "Define an enabled sw0 GPIO button alias"
#endif
#define QUIET_MS 30U
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios);
static struct gpio_callback cb;
static struct k_spinlock state_lock;
static uint32_t last_edge_ms, generation;
static int stable_state; /* Only setup and the workqueue worker update this. */

static void settled(struct k_work *work);
K_WORK_DELAYABLE_DEFINE(debounce, settled);
static void button_cb(const struct device *port, struct gpio_callback *callback,
                      gpio_port_pins_t pins)
{
    ARG_UNUSED(port); ARG_UNUSED(callback); ARG_UNUSED(pins);
    k_spinlock_key_t key = k_spin_lock(&state_lock);
    last_edge_ms = k_uptime_get_32();
    ++generation;
    k_spin_unlock(&state_lock, key);
    (void)k_work_reschedule(&debounce, K_MSEC(QUIET_MS));
}
static void settled(struct k_work *work)
{
    ARG_UNUSED(work);
    k_spinlock_key_t key = k_spin_lock(&state_lock);
    uint32_t stamp = last_edge_ms;
    uint32_t before = generation;
    k_spin_unlock(&state_lock, key);
    uint32_t elapsed = k_uptime_get_32() - stamp;
    if (elapsed < QUIET_MS) {
        (void)k_work_reschedule(&debounce, K_MSEC(QUIET_MS - elapsed));
        return;
    }
    int state = gpio_pin_get_dt(&button); /* Outside the spinlock. */
    if (state < 0) { printk("GPIO read failed: %d\n", state); return; }
    key = k_spin_lock(&state_lock);
    bool unchanged = generation == before;
    bool changed = unchanged && state != stable_state;
    if (changed) { stable_state = state; }
    k_spin_unlock(&state_lock, key);
    if (!unchanged) {
        (void)k_work_reschedule(&debounce, K_MSEC(QUIET_MS));
    } else if (changed) {
        printk("Accepted logical state=%d generation=%u\n", state, before);
    }
}
int main(void)
{
    if (!gpio_is_ready_dt(&button)) { return -ENODEV; }
    int ret = gpio_pin_configure_dt(&button, GPIO_INPUT);
    if (ret < 0) { return ret; }
    stable_state = gpio_pin_get_dt(&button);
    if (stable_state < 0) { return stable_state; }
    last_edge_ms = k_uptime_get_32();
    gpio_init_callback(&cb, button_cb, BIT(button.pin));
    ret = gpio_add_callback(button.port, &cb);
    if (ret < 0) { return ret; }
    ret = gpio_pin_interrupt_configure_dt(&button, GPIO_INT_EDGE_BOTH);
    if (ret < 0) { (void)gpio_remove_callback(button.port, &cb); return ret; }
    (void)k_work_reschedule(&debounce, K_MSEC(QUIET_MS));
    return 0; /* The persistent callback and work objects remain alive. */
}

````


## Example 14: UART polled input and output

**Hardware UART**

Echo bytes using uart_poll_in and uart_poll_out.

**How it works**

The application checks one byte. If none is ready it sleeps briefly. A received byte is echoed with blocking polled output. The provided alias overlay is a template requiring a real controller.

**Expected observation**

A terminal connected to uartlab receives its typed bytes back.

**Try this change**

Disable terminal local echo. Compare slow typing with pasted bursts and explain receive overrun risk.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y
CONFIG_SERIAL=y

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/sys/atomic.h>
#include <zephyr/sys/printk.h>
#include <errno.h>
#define UART_NODE DT_ALIAS(uartlab)
#if !DT_NODE_HAS_STATUS_OKAY(UART_NODE)
#error "Provide a real enabled uartlab alias in your board overlay"
#endif
static const struct device *const uart = DEVICE_DT_GET(UART_NODE);

int main(void)
{
    if (!device_is_ready(uart)) { return -ENODEV; }
    printk("Lab 4: polling echo uses the uartlab controller\n");
    while (1) {
        uint8_t byte;
        int ret = uart_poll_in(uart, &byte);
        if (ret == 0) {
            uart_poll_out(uart, byte); /* Blocking transmit of one byte. */
        } else if (ret == -1) {
            k_msleep(1); /* Avoid an empty busy polling loop. */
        } else {
            printk("uart_poll_in failed: %d\n", ret);
            return ret;
        }
    }
}

````

### uart.overlay.example

````text
/* TEMPLATE ONLY: replace actual_uart_node with the real controller label.
 * Configure its pinctrl and DMA resources using the selected board/SoC DTS.
 * Prefer an available UART separate from the console, shell, and log backend.
 */
/ {
    aliases {
        uartlab = &actual_uart_node;
    };
};
&actual_uart_node {
    status = "okay";
    current-speed = <115200>;
};

````


## Example 15: UART interrupt-driven receive

**Hardware UART**

Drain the RX FIFO in the callback and copy bytes to a thread.

**How it works**

The callback updates IRQ status, drains RX in bounded FIFO chunks, and puts bytes into a fixed-size message queue without waiting. main echoes bytes. Drops appear on a one-second idle timeout.

**Expected observation**

Echoed input with a reported drop count after an idle interval.

**Try this change**

Send a long burst and compare producer throughput with consumer throughput. Configure hardware flow control only if both ends and the driver support it.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y
CONFIG_SERIAL=y
CONFIG_UART_INTERRUPT_DRIVEN=y

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/sys/atomic.h>
#include <zephyr/sys/printk.h>
#include <errno.h>
#define UART_NODE DT_ALIAS(uartlab)
#if !DT_NODE_HAS_STATUS_OKAY(UART_NODE)
#error "Provide a real enabled uartlab alias in your board overlay"
#endif
static const struct device *const uart = DEVICE_DT_GET(UART_NODE);

K_MSGQ_DEFINE(rx_bytes, sizeof(uint8_t), 128, 1);
static atomic_t dropped;

static void uart_isr(const struct device *dev, void *user_data)
{
    ARG_UNUSED(user_data);
    if (!uart_irq_update(dev)) { return; }
    if (uart_irq_rx_ready(dev)) {
        uint8_t buffer[16];
        int n;
        do {
            n = uart_fifo_read(dev, buffer, sizeof(buffer));
            for (int i = 0; i < n; ++i) {
                if (k_msgq_put(&rx_bytes, &buffer[i], K_NO_WAIT) != 0) {
                    atomic_inc(&dropped);
                }
            }
        } while (n == sizeof(buffer)); /* Drain available RX data. */
    }
}

int main(void)
{
    if (!device_is_ready(uart)) { return -ENODEV; }
    int ret = uart_irq_callback_user_data_set(uart, uart_isr, NULL);
    if (ret != 0) {
        printk("IRQ callback setup failed: %d\n", ret);
        return ret;
    }
    uart_irq_rx_enable(uart);
    printk("Lab 5: IRQ RX, thread TX echo\n");
    while (1) {
        uint8_t byte;
        ret = k_msgq_get(&rx_bytes, &byte, K_SECONDS(1));
        if (ret == 0) {
            uart_poll_out(uart, byte);
        } else {
            printk("RX queue drops=%ld\n", (long)atomic_get(&dropped));
        }
    }
}

````

### uart.overlay.example

````text
/* TEMPLATE ONLY: replace actual_uart_node with the real controller label.
 * Configure its pinctrl and DMA resources using the selected board/SoC DTS.
 * Prefer an available UART separate from the console, shell, and log backend.
 */
/ {
    aliases {
        uartlab = &actual_uart_node;
    };
};
&actual_uart_node {
    status = "okay";
    current-speed = <115200>;
};

````


## Example 16: UART TX FIFO progress and interrupt shutdown

**Hardware UART**

Handle a partial uart_fifo_fill result and disable idle TX interrupts.

**How it works**

A static message stays valid. The callback advances offset by the accepted count. It disables TX-ready interrupts when all bytes are accepted or an error occurs. The completion signal means queued to hardware, not a guarantee that the last stop bit has left the pin.

**Expected observation**

One message on the lab UART, with no continuous empty TX-ready interrupt loop.

**Try this change**

Inspect offset in the callback. Do not assume uart_fifo_fill accepts the full message. Extend to a producer queue only after defining buffer ownership.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y
CONFIG_SERIAL=y
CONFIG_UART_INTERRUPT_DRIVEN=y

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#if !DT_NODE_HAS_STATUS_OKAY(DT_ALIAS(uartlab))
#error "Provide a real, enabled uartlab alias in app.overlay"
#endif
static const struct device *const uart = DEVICE_DT_GET(DT_ALIAS(uartlab));

#include <string.h>
static const uint8_t message[] = "TechDhaba interrupt-driven TX\r\n";
K_SEM_DEFINE(queued, 0, 1);
static struct k_spinlock tx_lock;
static size_t offset;
static int tx_result;

static void uart_cb(const struct device *dev, void *user_data)
{
    ARG_UNUSED(user_data);
    if (!uart_irq_update(dev) || !uart_irq_tx_ready(dev)) { return; }
    bool notify = false;
    k_spinlock_key_t key = k_spin_lock(&tx_lock);
    size_t remaining = sizeof(message) - 1U - offset;
    if (remaining > 0U) {
        int n = uart_fifo_fill(dev, &message[offset], (int)remaining);
        if (n > 0) { offset += (size_t)n; }
        else { tx_result = n < 0 ? n : -EIO; notify = true; }
    }
    if (offset == sizeof(message) - 1U) { notify = true; }
    if (notify) { uart_irq_tx_disable(dev); }
    k_spin_unlock(&tx_lock, key);
    if (notify) { k_sem_give(&queued); }
}
int main(void)
{
    if (!device_is_ready(uart)) { return -ENODEV; }
    int ret = uart_irq_callback_user_data_set(uart, uart_cb, NULL);
    if (ret != 0) { return ret; }
    uart_irq_tx_enable(uart);
    ret = k_sem_take(&queued, K_SECONDS(3));
    if (ret != 0) { uart_irq_tx_disable(uart); return ret; }
    printk("Queued %u bytes, result=%d\n", (unsigned int)offset, tx_result);
    /* This means FIFO accepted the bytes, not necessarily wire completion. */
    return tx_result;
}

````

### uart.overlay.example

````text
/* TEMPLATE ONLY: replace actual_uart_node with the real controller label.
 * Configure its pinctrl and DMA resources using the selected board/SoC DTS.
 * Prefer an available UART separate from the console, shell, and log backend.
 */
/ {
    aliases {
        uartlab = &actual_uart_node;
    };
};
&actual_uart_node {
    status = "okay";
    current-speed = <115200>;
};

````


## Example 17: Async TX completion and abort handling

**Hardware UART async**

Keep a transmit buffer valid until the driver reports completion or abort.

**How it works**

main submits one persistent RAM buffer and waits. The callback records the byte count and final status, then signals. On a timeout main requests abort and waits for its event. The buffer remains static even if no terminal event arrives.

**Expected observation**

A TX_DONE event on a supported controller, or a clear setup/transfer/abort error path.

**Try this change**

The buffer is already in static RAM. Verify that its exact RAM region is DMA-accessible for the chosen controller, and check alignment and cache requirements before hardware use.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y
CONFIG_SERIAL=y
CONFIG_UART_ASYNC_API=y

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#if !DT_NODE_HAS_STATUS_OKAY(DT_ALIAS(uartlab))
#error "Provide a real, enabled uartlab alias in app.overlay"
#endif
static const struct device *const uart = DEVICE_DT_GET(DT_ALIAS(uartlab));

/* Keep this persistent RAM buffer unchanged until the driver completes. */
static uint8_t message[] __aligned(4) = "TechDhaba async TX\r\n";
K_SEM_DEFINE(completed, 0, 1);
static atomic_t result;
static atomic_t sent;
static void uart_event(const struct device *dev, struct uart_event *evt, void *user)
{
    ARG_UNUSED(dev); ARG_UNUSED(user);
    if (evt->type == UART_TX_DONE || evt->type == UART_TX_ABORTED) {
        atomic_set(&sent, (atomic_val_t)evt->data.tx.len);
        atomic_set(&result, evt->type == UART_TX_DONE ? 0 : -EIO);
        k_sem_give(&completed);
    }
}
int main(void)
{
    if (!device_is_ready(uart)) { return -ENODEV; }
    int ret = uart_callback_set(uart, uart_event, NULL);
    if (ret != 0) { printk("Async callback setup: %d\n", ret); return ret; }
    ret = uart_tx(uart, message, sizeof(message) - 1U, SYS_FOREVER_US);
    if (ret != 0) { return ret; }
    ret = k_sem_take(&completed, K_SECONDS(3));
    if (ret != 0) {
        int abort_ret = uart_tx_abort(uart);
        printk("TX wait timed out, abort result=%d\n", abort_ret);
        ret = k_sem_take(&completed, K_SECONDS(1));
        if (ret != 0) { return -ETIMEDOUT; }
    }
    printk("Async TX result=%ld bytes=%ld\n",
           (long)atomic_get(&result), (long)atomic_get(&sent));
    return (int)atomic_get(&result);
}

````

### uart.overlay.example

````text
/* TEMPLATE ONLY: replace actual_uart_node with the real controller label.
 * Configure its pinctrl and DMA resources using the selected board/SoC DTS.
 * Prefer an available UART separate from the console, shell, and log backend.
 */
/ {
    aliases {
        uartlab = &actual_uart_node;
    };
};
&actual_uart_node {
    status = "okay";
    current-speed = <115200>;
};

````


## Example 18: Async RX double buffers and copied chunks

**Hardware UART async**

Track driver ownership independently from the worker queue and honor RX offsets.

**How it works**

A protected bit mask tracks two driver-owned buffers. The callback copies the exact RX_RDY range into independent queue records. A buffer becomes reusable only on RX_BUF_RELEASED. RX_BUF_REQUEST receives a claimed free buffer. Calls into the UART driver happen outside the pool lock. RX_DISABLED asks main to restart. The queue can drop bytes under overload and records that loss.

**Expected observation**

Hex output on the separate console for bytes arriving at uartlab. Buffer release and replenishment allow continuous reception when the consumer keeps up.

**Try this change**

Send data spanning more than 256 bytes. Reduce queue depth or delay the consumer. Check drops, released-buffer reuse and chunk boundaries. This example does not add protocol framing, flow control or a universal cache-maintenance policy.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)
target_include_directories(app PRIVATE include)

````

### include/rx_pool.h

````c
/* SPDX-License-Identifier: Apache-2.0 */
#ifndef TECHDHABA_RX_POOL_H_
#define TECHDHABA_RX_POOL_H_
#include <stdbool.h>
#include <stdint.h>
/* Caller serializes all access. One bit means one driver-owned RX buffer. */
struct td_rx_pool { uint32_t busy; };
static inline int td_rx_claim(struct td_rx_pool *pool)
{
    for (int i = 0; i < 2; ++i) {
        uint32_t bit = UINT32_C(1) << i;
        if ((pool->busy & bit) == 0U) { pool->busy |= bit; return i; }
    }
    return -1;
}
static inline bool td_rx_release(struct td_rx_pool *pool, int i)
{
    if (i < 0 || i >= 2) { return false; }
    uint32_t bit = UINT32_C(1) << i;
    if ((pool->busy & bit) == 0U) { return false; }
    pool->busy &= ~bit;
    return true;
}
#endif

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y
CONFIG_SERIAL=y
CONFIG_UART_ASYNC_API=y

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#if !DT_NODE_HAS_STATUS_OKAY(DT_ALIAS(uartlab))
#error "Provide a real, enabled uartlab alias in app.overlay"
#endif
static const struct device *const uart = DEVICE_DT_GET(DT_ALIAS(uartlab));

#include <string.h>
#include "rx_pool.h"
#define DMA_BUFFER_SIZE 128
#define CHUNK_SIZE 32
/* DMA support, accessible RAM and cache coherency remain target contracts. */
static uint8_t rx_buffer[2][DMA_BUFFER_SIZE] __aligned(4);
struct chunk { uint8_t len; uint8_t bytes[CHUNK_SIZE]; };
K_MSGQ_DEFINE(chunks, sizeof(struct chunk), 8, 4);
static struct td_rx_pool pool;
static struct k_spinlock pool_lock;
static atomic_t disabled;
static atomic_t dropped;
static atomic_t errors;

static int claim_buffer(void)
{
    k_spinlock_key_t key = k_spin_lock(&pool_lock);
    int i = td_rx_claim(&pool);
    k_spin_unlock(&pool_lock, key);
    return i;
}
static void release_buffer(int i)
{
    k_spinlock_key_t key = k_spin_lock(&pool_lock);
    bool ok = td_rx_release(&pool, i);
    k_spin_unlock(&pool_lock, key);
    if (!ok) { atomic_inc(&errors); }
}
static void copy_ready_range(const uint8_t *src, size_t length)
{
    while (length > 0U) {
        struct chunk c = {0};
        size_t n = MIN(length, sizeof(c.bytes));
        c.len = (uint8_t)n;
        memcpy(c.bytes, src, n);
        /* The queue owns its copy. It never retains the driver buffer. */
        if (k_msgq_put(&chunks, &c, K_NO_WAIT) != 0) {
            atomic_add(&dropped, (atomic_val_t)n);
        }
        src += n; length -= n;
    }
}
static void uart_event(const struct device *dev, struct uart_event *evt, void *user)
{
    ARG_UNUSED(user);
    switch (evt->type) {
    case UART_RX_RDY:
        copy_ready_range(evt->data.rx.buf + evt->data.rx.offset,
                         evt->data.rx.len);
        break;
    case UART_RX_BUF_REQUEST: {
        int i = claim_buffer();
        if (i >= 0) {
            /* No spinlock is held while calling back into the driver. */
            int ret = uart_rx_buf_rsp(dev, rx_buffer[i], sizeof(rx_buffer[i]));
            if (ret != 0) { release_buffer(i); atomic_inc(&errors); }
        } else { atomic_inc(&errors); }
        break;
    }
    case UART_RX_BUF_RELEASED:
        if (evt->data.rx_buf.buf == rx_buffer[0]) { release_buffer(0); }
        else if (evt->data.rx_buf.buf == rx_buffer[1]) { release_buffer(1); }
        else { atomic_inc(&errors); }
        break;
    case UART_RX_STOPPED:
        atomic_inc(&errors); /* The normal release/disabled sequence follows. */
        break;
    case UART_RX_DISABLED:
        atomic_set(&disabled, 1); /* A thread will attempt to restart RX. */
        break;
    default:
        break;
    }
}
static int start_rx(void)
{
    int i = claim_buffer();
    if (i < 0) { return -ENOMEM; }
    int ret = uart_rx_enable(uart, rx_buffer[i], sizeof(rx_buffer[i]), 50000);
    /* The timeout argument is microseconds, not a K_MSEC timeout object. */
    if (ret != 0) { release_buffer(i); }
    return ret;
}
int main(void)
{
    if (!device_is_ready(uart)) { return -ENODEV; }
    int ret = uart_callback_set(uart, uart_event, NULL);
    if (ret != 0) { return ret; }
    ret = start_rx();
    if (ret != 0) { printk("RX enable failed: %d\n", ret); return ret; }
    while (1) {
        struct chunk c;
        ret = k_msgq_get(&chunks, &c, K_MSEC(100));
        if (ret == 0) {
            printk("RX copied %u bytes:", c.len);
            for (unsigned int i = 0; i < c.len; ++i) { printk(" %02x", c.bytes[i]); }
            printk("\n");
        }
        if (atomic_set(&disabled, 0) != 0) {
            ret = start_rx();
            if (ret != 0) { printk("RX restart failed: %d\n", ret); return ret; }
        }
        if (ret != 0) {
            printk("dropped_bytes=%ld errors=%ld\n",
                   (long)atomic_get(&dropped), (long)atomic_get(&errors));
        }
    }
}

````

### uart.overlay.example

````text
/* TEMPLATE ONLY: replace actual_uart_node with the real controller label.
 * Configure its pinctrl and DMA resources using the selected board/SoC DTS.
 * Prefer an available UART separate from the console, shell, and log backend.
 */
/ {
    aliases {
        uartlab = &actual_uart_node;
    };
};
&actual_uart_node {
    status = "okay";
    current-speed = <115200>;
};

````


## Example 19: Timer and button records reach one worker

**Hardware GPIO, optional sw0**

Combine event producers without performing reporting in the ISR.

**How it works**

Both callback paths send the same fixed-size event type. Each source has its own sequence counter. main is the processing worker. Without sw0 the program runs with timer events only. The raw button input is intentionally not debounced.

**Expected observation**

source 0 reports periodic timer events and source 1 reports active button edges when a supported button exists.

**Try this change**

Use Example 13 to replace raw button events with accepted stable transitions. Keep event producers non-blocking and count rejected records.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y
CONFIG_GPIO=y

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
enum source_id { SOURCE_TIMER, SOURCE_BUTTON };
struct event { uint32_t source; uint32_t sequence; uint32_t ms; };
K_MSGQ_DEFINE(events, sizeof(struct event), 16, 4);
static atomic_t timer_seq, button_seq, dropped;
static void send_event(enum source_id source, atomic_t *counter)
{
    struct event e = { .source = source,
        .sequence = (uint32_t)atomic_inc(counter) + 1U,
        .ms = k_uptime_get_32() };
    if (k_msgq_put(&events, &e, K_NO_WAIT) != 0) { atomic_inc(&dropped); }
}
static void timer_expired(struct k_timer *timer)
{
    ARG_UNUSED(timer); send_event(SOURCE_TIMER, &timer_seq);
}
K_TIMER_DEFINE(timer, timer_expired, NULL);
#if DT_NODE_HAS_STATUS_OKAY(DT_ALIAS(sw0))
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios);
static struct gpio_callback cb;
static void button_cb(const struct device *port, struct gpio_callback *callback,
                      gpio_port_pins_t pins)
{
    ARG_UNUSED(port); ARG_UNUSED(callback); ARG_UNUSED(pins);
    send_event(SOURCE_BUTTON, &button_seq);
}
static int setup_button(void)
{
    if (!gpio_is_ready_dt(&button)) { return -ENODEV; }
    int ret = gpio_pin_configure_dt(&button, GPIO_INPUT);
    if (ret < 0) { return ret; }
    gpio_init_callback(&cb, button_cb, BIT(button.pin));
    ret = gpio_add_callback(button.port, &cb);
    if (ret < 0) { return ret; }
    return gpio_pin_interrupt_configure_dt(&button, GPIO_INT_EDGE_TO_ACTIVE);
}
#else
static int setup_button(void) { return 0; } /* Timer-only mode is useful too. */
#endif
int main(void)
{
    int ret = setup_button();
    if (ret < 0) { return ret; }
    k_timer_start(&timer, K_SECONDS(1), K_SECONDS(1));
    while (1) {
        struct event e;
        ret = k_msgq_get(&events, &e, K_FOREVER);
        if (ret == 0) {
            printk("source=%u sequence=%u delay_ms=%u dropped=%ld\n",
                   e.source, e.sequence, k_uptime_get_32() - e.ms,
                   (long)atomic_get(&dropped));
        }
    }
}

````


## Example 20: Static IRQ_CONNECT and masking

**QEMU Cortex-M3 only**

Show a build-time connection and a software-pended regular interrupt.

**How it works**

IRQ_CONNECT installs static metadata although the macro appears inside main. A normal irq_lock masks this kernel-aware interrupt until unlock. Setting the NVIC pending bit provides a reproducible notification without touching a physical peripheral.

**Expected observation**

The handler gives the token after unlock and main reports result 0.

**Try this change**

Break in the handler and inspect the generated ISR table. For real hardware select and service an actual peripheral source through its driver instead of reusing IRQ 20.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y
CONFIG_PM=n

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

#include <zephyr/irq.h>
#include <zephyr/devicetree.h>
#include <cmsis_core.h>
/* Deliberately restrict these IRQ numbers to the inspected QEMU board tree. */
#if !DT_NODE_HAS_COMPAT(DT_ROOT, ti_lm3s6965evb_qemu)
#error "This example targets only stock Zephyr 4.2 qemu_cortex_m3"
#endif
#define LAB_IRQ 20
BUILD_ASSERT(LAB_IRQ < CONFIG_NUM_IRQS);

K_SEM_DEFINE(done, 0, 1);
static void handler(const void *arg)
{
    ARG_UNUSED(arg);
    k_sem_give(&done); /* Ordinary, kernel-aware IRQ. */
}
int main(void)
{
    IRQ_CONNECT(LAB_IRQ, 2, handler, NULL, 0);
    NVIC_ClearPendingIRQ((IRQn_Type)LAB_IRQ);
    irq_enable(LAB_IRQ);
    unsigned int key = irq_lock();
    NVIC_SetPendingIRQ((IRQn_Type)LAB_IRQ); /* No real peripheral is involved. */
    __DSB(); __ISB();
    irq_unlock(key); /* The regular IRQ can now run and give the token. */
    int ret = k_sem_take(&done, K_SECONDS(1));
    irq_disable(LAB_IRQ);
    printk("Static IRQ result=%d\n", ret);
    return ret;
}

````


## Example 21: Runtime irq_connect_dynamic

**QEMU Cortex-M3 only**

Connect the interrupt handler using a runtime IRQ number.

**How it works**

The architecture must support dynamic interrupts and the option must be enabled. The example disables and clears the source before connection. It does not replace a currently active driver IRQ.

**Expected observation**

One software-pended interrupt wakes main, which reports result 0.

**Try this change**

Compare the generated software ISR table with the static example. Do not disconnect or replace a handler while its source can still run.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y
CONFIG_PM=n
CONFIG_DYNAMIC_INTERRUPTS=y

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

#include <zephyr/irq.h>
#include <zephyr/devicetree.h>
#include <cmsis_core.h>
/* Deliberately restrict these IRQ numbers to the inspected QEMU board tree. */
#if !DT_NODE_HAS_COMPAT(DT_ROOT, ti_lm3s6965evb_qemu)
#error "This example targets only stock Zephyr 4.2 qemu_cortex_m3"
#endif
#define LAB_IRQ 20
BUILD_ASSERT(LAB_IRQ < CONFIG_NUM_IRQS);

K_SEM_DEFINE(done, 0, 1);
static void handler(const void *arg)
{
    ARG_UNUSED(arg); k_sem_give(&done);
}
int main(void)
{
    unsigned int runtime_irq = LAB_IRQ;
    irq_disable(runtime_irq);
    NVIC_ClearPendingIRQ((IRQn_Type)runtime_irq);
    /* The return convention is architecture-specific, not generic errno. */
    (void)irq_connect_dynamic(runtime_irq, 2, handler, NULL, 0);
    irq_enable(runtime_irq);
    NVIC_SetPendingIRQ((IRQn_Type)runtime_irq);
    int ret = k_sem_take(&done, K_SECONDS(1));
    irq_disable(runtime_irq);
    printk("Dynamic IRQ result=%d\n", ret);
    return ret;
}

````


## Example 22: A direct ISR without kernel calls

**QEMU Cortex-M3 only**

Observe a direct interrupt entry separately from zero-latency behavior.

**How it works**

The ISR declaration and connection use the direct macros. The handler changes one aligned word and returns zero. The selected normal priority still follows normal masking. The volatile single-writer observation is Cortex-M-specific, not a general SMP synchronization technique.

**Expected observation**

A count of 1. No semaphore, work submission or printing occurs in the direct handler.

**Try this change**

Compare masking with the next example. Do not conclude that every direct ISR is a zero-latency interrupt.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y
CONFIG_PM=n

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

#include <zephyr/irq.h>
#include <zephyr/devicetree.h>
#include <cmsis_core.h>
/* Deliberately restrict these IRQ numbers to the inspected QEMU board tree. */
#if !DT_NODE_HAS_COMPAT(DT_ROOT, ti_lm3s6965evb_qemu)
#error "This example targets only stock Zephyr 4.2 qemu_cortex_m3"
#endif
#define LAB_IRQ 20
BUILD_ASSERT(LAB_IRQ < CONFIG_NUM_IRQS);

/* Single Cortex-M CPU, aligned word, ISR is the only writer. */
static volatile uint32_t count;
ISR_DIRECT_DECLARE(direct_handler)
{
    ++count;
    return 0; /* No scheduling check is requested by this demonstration. */
}
int main(void)
{
    IRQ_DIRECT_CONNECT(LAB_IRQ, 2, direct_handler, 0);
    NVIC_ClearPendingIRQ((IRQn_Type)LAB_IRQ);
    irq_enable(LAB_IRQ);
    NVIC_SetPendingIRQ((IRQn_Type)LAB_IRQ);
    __DSB(); __ISB();
    k_msleep(1);
    irq_disable(LAB_IRQ);
    printk("Direct handler count=%u\n", count);
    return count == 1U ? 0 : -EIO;
}

````


## Example 23: A zero-latency IRQ while normal IRQs are locked

**QEMU Cortex-M3 only**

Observe the kernel masking distinction without calling kernel services from the handler.

**How it works**

On the supported Cortex-M3 setup, the configured zero-latency priority remains unmasked by ordinary irq_lock. The handler only updates its dedicated word and returns zero. This does not measure physical latency or establish an SMP-safe handoff.

**Expected observation**

The word is already 1 while the normal kernel interrupt lock remains held.

**Try this change**

Compare with Example 20. Never add printk, k_sem_give, k_work_submit or a kernel lock to this handler. A real peripheral still requires its own source-servicing sequence.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y
CONFIG_PM=n
CONFIG_ZERO_LATENCY_IRQS=y

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

#include <zephyr/irq.h>
#include <zephyr/devicetree.h>
#include <cmsis_core.h>
/* Deliberately restrict these IRQ numbers to the inspected QEMU board tree. */
#if !DT_NODE_HAS_COMPAT(DT_ROOT, ti_lm3s6965evb_qemu)
#error "This example targets only stock Zephyr 4.2 qemu_cortex_m3"
#endif
#define LAB_IRQ 20
BUILD_ASSERT(LAB_IRQ < CONFIG_NUM_IRQS);

/* A single aligned word is written only by this ISR on the single CPU. */
static volatile uint32_t count;
ISR_DIRECT_DECLARE(zero_latency_handler)
{
    ++count;
    /* No Zephyr API, scheduler request, heap access or shared kernel state. */
    return 0;
}
int main(void)
{
    IRQ_DIRECT_CONNECT(LAB_IRQ, 0, zero_latency_handler, IRQ_ZERO_LATENCY);
    NVIC_ClearPendingIRQ((IRQn_Type)LAB_IRQ);
    irq_enable(LAB_IRQ);
    unsigned int key = irq_lock();
    NVIC_SetPendingIRQ((IRQn_Type)LAB_IRQ);
    __DSB(); __ISB();
    uint32_t seen_while_locked = count; /* No printing inside the lock. */
    irq_unlock(key);
    irq_disable(LAB_IRQ);
    printk("Zero-latency count while normal IRQs locked=%u\n", seen_while_locked);
    return seen_while_locked == 1U ? 0 : -EIO;
}

````


## Example 24: Interrupt priorities and nesting

**QEMU Cortex-M3 only**

Show that a more urgent hardware interrupt can interrupt an ISR.

**How it works**

The low ISR appends 1, pends a more urgent IRQ, then appends 3. The high handler appends 2 using an atomic slot allocation. The resulting array records actual callback order. Both IRQ priorities are normal kernel-aware priorities. These numbers are unrelated to application thread priorities.

**Expected observation**

The trace is 1, 2, 3 when the high IRQ interrupts the low handler.

**Try this change**

Change the high IRQ to a less urgent priority, such as 4. Expect 1, 3, 2 and the intentionally strict original-order check to return -EIO. Restore priority 1 for the original example.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y
CONFIG_PM=n

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

#include <zephyr/irq.h>
#include <zephyr/devicetree.h>
#include <cmsis_core.h>
/* Deliberately restrict these IRQ numbers to the inspected QEMU board tree. */
#if !DT_NODE_HAS_COMPAT(DT_ROOT, ti_lm3s6965evb_qemu)
#error "This example targets only stock Zephyr 4.2 qemu_cortex_m3"
#endif
#define LAB_IRQ 20
BUILD_ASSERT(LAB_IRQ < CONFIG_NUM_IRQS);

#define HIGH_IRQ 21
BUILD_ASSERT(HIGH_IRQ < CONFIG_NUM_IRQS);
static uint32_t trace[3];
static atomic_t next_slot;
K_SEM_DEFINE(done, 0, 1);
static void high(const void *arg)
{
    ARG_UNUSED(arg); trace[atomic_inc(&next_slot)] = 2;
}
static void low(const void *arg)
{
    ARG_UNUSED(arg);
    trace[atomic_inc(&next_slot)] = 1;
    NVIC_SetPendingIRQ((IRQn_Type)HIGH_IRQ);
    __DSB(); __ISB();
    trace[atomic_inc(&next_slot)] = 3;
    k_sem_give(&done);
}
int main(void)
{
    IRQ_CONNECT(LAB_IRQ, 3, low, NULL, 0);
    IRQ_CONNECT(HIGH_IRQ, 1, high, NULL, 0);
    NVIC_ClearPendingIRQ((IRQn_Type)LAB_IRQ);
    NVIC_ClearPendingIRQ((IRQn_Type)HIGH_IRQ);
    irq_enable(HIGH_IRQ); irq_enable(LAB_IRQ);
    NVIC_SetPendingIRQ((IRQn_Type)LAB_IRQ);
    int ret = k_sem_take(&done, K_SECONDS(1));
    irq_disable(LAB_IRQ); irq_disable(HIGH_IRQ);
    if (ret != 0) { return ret; }
    printk("Trace slots: %u %u %u\n", trace[0], trace[1], trace[2]);
    return (trace[0] == 1U && trace[1] == 2U && trace[2] == 3U) ? 0 : -EIO;
}

````


## Example 25: Queue overflow and a visible loss policy

**Portable kernel example**

Demonstrate a producer that is faster than its consumer.

**How it works**

The producer creates one record every 10 ms. The consumer waits 100 ms after each received record. An eight-record queue fills and records are dropped, which creates visible sequence gaps.

**Expected observation**

A rising drop count and gaps in accepted sequence numbers.

**Try this change**

Increase queue depth, then run longer. Explain why extra space cannot fix a permanent throughput mismatch.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
/* Synthetic timer events. No external interrupt or GPIO is required. */
#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>
#include <zephyr/sys/printk.h>

#define TIMER_MS 10
#define WORKER_MS 100

struct event {
    uint32_t sequence;
    uint32_t time_ms;
};
K_MSGQ_DEFINE(events, sizeof(struct event), 8, 4);
static atomic_t dropped;
static uint32_t next_sequence; /* Only the timer expiry handler writes this. */

static void expired(struct k_timer *timer)
{
    ARG_UNUSED(timer);
    struct event e = {
        .sequence = ++next_sequence,
        .time_ms = k_uptime_get_32(),
    };
    /* This callback runs in system clock interrupt context. Never wait here. */
    if (k_msgq_put(&events, &e, K_NO_WAIT) != 0) {
        atomic_inc(&dropped);
    }
}
K_TIMER_DEFINE(tick, expired, NULL);

int main(void)
{
    printk("Lab 1: timer events, period=%d ms\n", TIMER_MS);
    k_timer_start(&tick, K_MSEC(TIMER_MS), K_MSEC(TIMER_MS));
    for (int i = 0; i < 20; ++i) {
        struct event e;
        int ret = k_msgq_get(&events, &e, K_SECONDS(5));
        if (ret != 0) {
            printk("No event within timeout: %d\n", ret);
            break;
        }
        uint32_t delay = k_uptime_get_32() - e.time_ms;
        printk("seq=%u time_ms=%u worker_delay_ms=%u dropped=%ld\n",
               e.sequence, e.time_ms, delay, (long)atomic_get(&dropped));
        if (WORKER_MS > 0) {
            k_msleep(WORKER_MS);
        }
    }
    k_timer_stop(&tick);
    printk("Lab finished. dropped=%ld\n", (long)atomic_get(&dropped));
    return 0;
}

````


## Example 26: Static threads without an application main

**Portable kernel example**

Connect the earlier no-main question to static thread registration.

**How it works**

K_THREAD_DEFINE creates thread metadata and stack storage. Zephyr initializes these workers during startup and the scheduler runs them. The entry functions are not ordinary calls from application main.

**Expected observation**

Four reports from each worker. Once they return and main has ended, idle work can continue.

**Try this change**

Add int main(void) that prints once and returns. Explain why the registered worker threads still execute.

### CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

### prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y

````

### src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>
#include <errno.h>

/* Zephyr supplies a fallback main. These declarations register the workers. */
static void worker(void *name, void *unused2, void *unused3)
{
    ARG_UNUSED(unused2); ARG_UNUSED(unused3);
    for (int i = 0; i < 4; ++i) {
        printk("Worker %s iteration %d\n", (const char *)name, i);
        k_msleep(100);
    }
}
K_THREAD_DEFINE(worker_a, 2048, worker, "A", NULL, NULL, 5, 0, 0);
K_THREAD_DEFINE(worker_b, 2048, worker, "B", NULL, NULL, 5, 0, 0);
/* No application main() is required for these registered threads. */

````

## Reference URLs

# Official references and source baseline

- [Zephyr 4.2 ISR APIs](https://docs.zephyrproject.org/4.2.0/doxygen/html/group__isr__apis.html)
- [Zephyr interrupt concepts](https://docs.zephyrproject.org/latest/kernel/services/interrupts.html)
- [Timer concepts](https://docs.zephyrproject.org/latest/kernel/services/timing/timers.html)
- [Device model, Zephyr 4.2](https://docs.zephyrproject.org/4.2.0/kernel/drivers/index.html)
- [UART APIs, Zephyr 4.2](https://docs.zephyrproject.org/4.2.0/hardware/peripherals/uart.html)
- [UART async events, Zephyr 4.2](https://docs.zephyrproject.org/4.2.0/doxygen/html/group__uart__async.html)
- [UART interrupt API](https://docs.zephyrproject.org/4.2.0/doxygen/html/group__uart__interrupt.html)
- [GPIO API](https://docs.zephyrproject.org/4.2.0/doxygen/html/group__gpio__interface.html)
- [v4.2.0 QEMU board DTS](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/qemu/cortex_m3/qemu_cortex_m3.dts)
- [v4.2.0 LM3S6965 peripheral IRQ assignments](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/dts/arm/ti/lm3s6965.dtsi)

The two exact-tag DTS files above were inspected while authoring the QEMU examples.
No enabled stock peripheral in that source claims IRQ 20 or 21. Custom overlays,
new drivers, a different release or another board can invalidate that choice.
The snippets in current conceptual documentation can differ from release APIs.
This package deliberately retains the Zephyr 4.2 spellings.

Lesson basis: the current TechDhaba_Zephyr_Day5_Masterclass.md supplied in the
conversation. Code is synthetic training material, not an upstream Zephyr sample.


## Validation

# Checks actually performed

- The 26 example directories contain README.md, src/main.c, CMakeLists.txt and prj.conf.
- Every CMake source path resolves to a supplied file.
- No example enables both UART callback API styles.
- UART overlay templates are not automatically applied as real hardware overlays.
- QEMU IRQ examples contain a target guard and stay separate from peripheral drivers.
- All 78 lesson sections have a topic-map entry.
- The actual RX ownership helper was compiled with GCC C11, -Wall -Wextra -Werror.
- Its host ownership-sequence test passed.

Host test result:

```
PASS: RX ownership claim/release sequence

```

The host test exercises the actual pool helper used in the async RX example. It
does not validate Zephyr APIs, ISR behavior, callbacks, scheduling, DMA or caches.
No Zephyr firmware project was compiled, flashed or run during authoring.
Check the actual target and driver before treating any expected output as observed.

