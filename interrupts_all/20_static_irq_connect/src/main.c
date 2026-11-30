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
