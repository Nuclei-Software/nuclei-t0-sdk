.. _ctest_t0_cluster2_core0_basic_timer_basic_timer0_cpu_config:

cpu_config
==========

Function description: This test configures BASIC_TIMER0 for update interrupts. The timer clock divider is 100, the period is 0x500, and the prescaler is 0 in simulation or 200000 otherwise.

Test result: The test waits for a BASIC_TIMER0 update interrupt and then reports "pass". No timeout-based fail path is implemented.
