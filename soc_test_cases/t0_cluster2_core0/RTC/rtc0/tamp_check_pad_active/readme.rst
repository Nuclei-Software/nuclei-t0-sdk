.. _ctest_t0_cluster2_core0_rtc_rtc0_tamp_check_pad_active:

tamp_check_pad_active
=====================

Example Name: RTC Active Tamper Interrupt Test

Test Purpose
------------

Configure RTC0 active tamper detection and filtering, then wait for an RTC0 interrupt.

Test Result
-----------

The current interrupt handler does not inspect the interrupt source or tamper status. Any RTC0 interrupt clears the waiting state and causes the test to report pass. Therefore, the current code does not prove that pass was caused specifically by an open-loop tamper event.

Note
----

The source does not configure or identify the board-level tamper pins.
