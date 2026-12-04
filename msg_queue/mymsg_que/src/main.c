
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024
#define BUF_SIZE 10
#define PRIORITY 5
#define INACTIVE -1

K_MSGQ_DEFINE(my_msgq, sizeof(int), BUF_SIZE, 4);

void decrement_thread(void *arg1, void *arg2, void *arg3)
{
    int received;

    while (1)
    {
        if (k_msgq_get(&my_msgq, &received, K_FOREVER) == 0)
        {
            printk("[Consumer] Received: %d\n", received);

            received--;

            printk("[Consumer] Sending back: %d\n", received);

            k_msgq_put(&my_msgq, &received, K_FOREVER);
        }
    }
}

K_THREAD_DEFINE(consumer_thread,STACK_SIZE,decrement_thread,NULL, NULL, NULL,PRIORITY,0,INACTIVE);


void increment_thread(void *arg1, void *arg2, void *arg3)
{
    int count = 0;
    int received;

    while (1)
    {
        count++;

        printk("[Producer] Sending: %d\n", count);

        k_msgq_put(&my_msgq, &count, K_FOREVER);

        if (k_msgq_get(&my_msgq, &received, K_FOREVER) == 0)
        {
            printk("[Producer] Received back: %d\n", received);

            count = received;
        }

        k_sleep(K_SECONDS(1));
    }
}
K_THREAD_DEFINE(producer_thread,STACK_SIZE,increment_thread,NULL, NULL, NULL, PRIORITY,0,0);
   

int main(void)
{
    printk("Producer Consumer Example Started\n");
    k_thread_start(consumer_thread);

    return 0;
}
