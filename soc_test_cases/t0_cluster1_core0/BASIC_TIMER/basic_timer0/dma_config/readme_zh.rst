.. _ctest_t0_cluster1_core0_basic_timer_basic_timer0_dma_config_zh:

dma_config
==========

功能描述
--------------------

该测试配置 BASIC_TIMER0 更新中断以及由 BASIC_TIMER0 更新事件触发的 HSM UDMA 传输。定时器时钟分频为 100，周期为 0x100，预分频器在仿真时为 0，否则为 2000。

DMA 持续将两个 32 位重载值 400 和 800 传输到 BASIC_TIMER0 自动重载寄存器。DMA 源地址递增，目的地址保持不变，并使能连续模式。

测试结果
-----------

中断处理程序在第三次更新中断后关闭定时器。随后测试报告 "pass"；未实现显式的失败路径。
