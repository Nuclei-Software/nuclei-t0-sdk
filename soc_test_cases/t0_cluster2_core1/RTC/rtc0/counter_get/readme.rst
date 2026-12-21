.. _ctest_t0_cluster2_core1_rtc_rtc0_counter_get:

counter_get
===========

Function description
--------------------

Configure RTC0 second and counter-overflow interrupts. The interrupt handler reads the counter on each second interrupt and records both interrupt types. The current code does not print the value returned by RTC_CounterGet().

Test result
-----------

The test reports pass only after both the second interrupt and the counter overflow interrupt have occurred. Otherwise, it continues waiting without a timeout-based fail path.
