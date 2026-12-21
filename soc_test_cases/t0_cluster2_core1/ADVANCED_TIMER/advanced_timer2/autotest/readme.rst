.. _ctest_t0_cluster2_core1_advanced_timer_advanced_timer2_autotest:

autotest
========

Function description: This demo configures ADVANCED_TIMER2 channel 1 in PWM2 mode and enables the complementary channel 1N output. The channel 1N signal is looped back to channels 2 and 4 for input capture.

Test result: The test reads the channel 2 and channel 4 capture registers. It prints "pass" when the difference between the captured values is 500 timer counts; otherwise, it prints "fail".

IO connection information: ADVANCED_TIMER2_CH1N -> ADVANCED_TIMER2_CH2 ADVANCED_TIMER2_CH1N -> ADVANCED_TIMER2_CH4
