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
