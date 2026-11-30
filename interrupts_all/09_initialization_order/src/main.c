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
