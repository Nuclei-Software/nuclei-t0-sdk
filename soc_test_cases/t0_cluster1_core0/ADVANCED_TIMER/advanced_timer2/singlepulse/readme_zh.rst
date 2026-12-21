.. _ctest_t0_cluster1_core0_advanced_timer_advanced_timer2_singlepulse_zh:

singlepulse
===========

功能描述
--------------------

该示例将 ADVANCED_TIMER2 配置为单脉冲模式。选择通道 1 上的下降沿通过 TI1FP1 作为触发，通道 2 以 PWM2 模式输出单脉冲。

在 8 MHz 系统时钟下，预分频器为 8，计数器时钟为 1 MHz。在仿真环境下，预分频器设为 0。

单脉冲宽度 = (周期 - 比较值) / 计数器时钟 = (1500 - 500) / 1 MHz = 1 ms。
