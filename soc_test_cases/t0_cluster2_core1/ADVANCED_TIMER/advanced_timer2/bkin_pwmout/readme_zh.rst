.. _ctest_t0_cluster2_core1_advanced_timer_advanced_timer2_bkin_pwmout_zh:

bkin_pwmout
===========

功能描述
--------------------

该示例配置 ADVANCED_TIMER2 刹车中断并生成四路 PWM 输出。PWM 周期为 100 个定时器计数，通道 1 至通道 4 的比较值分别为 10、20、30 和 40 个定时器计数。

测试结果
-----------

在 hart 0 上，检测并处理完 BKIN 和 BKIN2 两个刹车中断后，测试打印 "pass"；否则测试继续等待。其他 hart 不运行定时器测试，直接打印 "pass"。
