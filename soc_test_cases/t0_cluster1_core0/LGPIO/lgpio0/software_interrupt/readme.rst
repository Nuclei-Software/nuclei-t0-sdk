.. _ctest_t0_cluster1_core0_lgpio_lgpio0_software_interrupt:

software_interrupt
==================

Function description
--------------------

Configure LGPIO0 pin 0 for high-level interrupt operation, then set its software-interrupt flag. The ISR checks and clears the flag, disables the interrupt, and releases the main loop.

Test result
-----------

The test reports pass after the software interrupt is handled. If the interrupt does not occur, the current code continues waiting and does not report fail.
