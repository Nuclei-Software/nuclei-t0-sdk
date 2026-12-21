.. _ctest_t0_cluster1_core1_rtc_rtc0_alarm_int_zh:

alarm_int
=========

功能描述
--------------------

配置 RTC0 闹钟操作并使能闹钟中断。

测试结果
-----------

在闹钟中断发生后，测试报告 pass。若中断未产生，当前代码会继续等待，而不会报告 fail。
