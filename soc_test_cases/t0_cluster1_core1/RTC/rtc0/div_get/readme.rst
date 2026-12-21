.. _ctest_t0_cluster1_core1_rtc_rtc0_div_get:

div_get
=======

Function description
--------------------

Configure RTC0 with a prescaler value of 0xFFF and enable the second interrupt. The current code prints the counter and alarm values; it does not read or print the configured divider value.

Test result
-----------

The test reports pass after the second interrupt occurs. It does not enable or wait for a counter-overflow interrupt.
