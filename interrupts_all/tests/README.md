# Host-side ownership check

Run from this package root:

```sh
gcc -std=c11 -Wall -Wextra -Werror tests/rx_pool_test.c -o /tmp/td_rx_pool_test
/tmp/td_rx_pool_test
```

This checks the buffer ownership helper used by Example 18. It does not exercise
the UART driver, Zephyr scheduling, DMA, callback timing or cache coherency.
