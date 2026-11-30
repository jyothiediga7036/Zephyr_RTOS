/* Host test for the ownership helper actually used by Example 18. */
#include <assert.h>
#include <stdio.h>
#include "../18_uart_async_receive/include/rx_pool.h"
int main(void)
{
    struct td_rx_pool pool = {0};
    int first = td_rx_claim(&pool);
    int second = td_rx_claim(&pool);
    assert(first == 0 && second == 1);
    assert(td_rx_claim(&pool) == -1); /* Neither owned buffer can be reused. */
    assert(!td_rx_release(&pool, -1));
    assert(!td_rx_release(&pool, 2));
    assert(td_rx_release(&pool, first));
    assert(!td_rx_release(&pool, first)); /* A duplicate release is rejected. */
    assert(td_rx_claim(&pool) == first);
    assert(td_rx_claim(&pool) == -1); /* The second buffer stayed owned. */
    assert(td_rx_release(&pool, second));
    assert(td_rx_claim(&pool) == second);
    puts("PASS: RX ownership claim/release sequence");
    return 0;
}
