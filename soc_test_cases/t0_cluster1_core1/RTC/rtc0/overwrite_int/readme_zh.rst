.. _ctest_t0_cluster1_core1_rtc_rtc0_overwrite_int_zh:

overwrite_int
=============

功能描述
--------------------

将 RTC0 配置在接近计数器上限的位置，并使能计数器溢出中断。

测试结果
-----------

在溢出中断发生后，测试报告 pass。若中断未产生，当前代码会继续等待，而不会报告 fail。
