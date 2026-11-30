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
