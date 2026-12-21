.. _ctest_t0_cluster1_core0_lgpio_lgpio0_irq_status_interrupt:

irq_status_interrupt
====================

Function description
--------------------

Configure LGPIO0 pin 0 as a high-level hardware interrupt input. The ISR validates the aggregate status returned by LGPIO_GetIRQStatus(), clears the pin interrupt flag, disables the interrupt, and releases the main loop.

Test result
-----------

The test reports pass after the expected IRQ status is observed and handled. If the interrupt does not occur, the current code continues waiting and does not report fail.
