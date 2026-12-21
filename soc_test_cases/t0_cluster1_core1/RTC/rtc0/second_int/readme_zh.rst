.. _ctest_t0_cluster1_core1_rtc_rtc0_second_int_zh:

second_int
==========

功能描述
--------------------

配置 RTC0 并使能秒中断。

测试结果
-----------

在秒中断发生后，测试报告 pass。若中断未产生，当前代码会继续等待，而不会报告 fail。
