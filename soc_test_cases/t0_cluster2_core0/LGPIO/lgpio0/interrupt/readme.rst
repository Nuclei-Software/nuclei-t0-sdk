.. _ctest_t0_cluster2_core0_lgpio_lgpio0_interrupt:

interrupt
=========

Function description
--------------------

Configure LGPIO0 pin 0 as a high-level hardware interrupt input. The ISR checks the pin interrupt status, clears the flag, disables the interrupt, and releases the main loop.

Test result
-----------

The test reports pass after the expected interrupt is handled. If the interrupt does not occur, the current code continues waiting and does not report fail.
