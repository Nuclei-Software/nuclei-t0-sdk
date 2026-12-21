.. _ctest_t0_cluster2_core0_rtc_rtc0_overwrite_int:

overwrite_int
=============

Function description
--------------------

Configure RTC0 near the counter limit and enable the counter-overflow interrupt.

Test result
-----------

The test reports pass after the overflow interrupt occurs. If the interrupt is not generated, the current code continues waiting and does not report fail.
