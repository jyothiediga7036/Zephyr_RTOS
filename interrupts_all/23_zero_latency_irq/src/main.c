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
