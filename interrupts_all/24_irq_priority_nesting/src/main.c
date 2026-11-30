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
