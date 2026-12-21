.. _ctest_t0_cluster1_core0_rtc_rtc0_tamp_overwrite:

tamp_overwrite
==============

Example Name: RTC Tamper Channel 1 Status Verification

Test Purpose
------------

Configure RTC0 tamper channel 1 with rising-edge filtering and initialize the counter to 0xFFFFFFFFFFFFFF00. The RTC handler reads the tamper status.

Test Result
-----------

A tamper status value of 0x0C releases the waiting loop and reports pass. Other status values leave the program waiting. The current code does not enable the RTC counter-overflow interrupt, so overflow is not the interrupt source verified by this test.

Note
----

The source does not configure or identify the board-level tamper pin.
