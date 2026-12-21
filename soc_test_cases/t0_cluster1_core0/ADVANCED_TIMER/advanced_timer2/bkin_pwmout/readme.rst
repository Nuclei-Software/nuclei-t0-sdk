.. _ctest_t0_cluster1_core0_advanced_timer_advanced_timer2_bkin_pwmout:

bkin_pwmout
===========

Function description: This demo configures ADVANCED_TIMER2 break interrupts and generates four PWM outputs. The PWM period is 100 timer counts, and the channel 1 through channel 4 compare values are 10, 20, 30, and 40 timer counts, respectively.

Test result: On hart 0, the test prints "pass" after both the BKIN and BKIN2 break interrupts have been detected and handled. Otherwise, the test continues waiting. Other harts do not run the timer test and print "pass" immediately.
