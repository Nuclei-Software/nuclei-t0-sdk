.. _ctest_t0_cluster1_core0_basic_timer_basic_timer0_opm_zh:

opm
===

功能描述
--------------------

该测试将 BASIC_TIMER0 配置为单脉冲模式并使其产生更新中断。定时器时钟分频为 100，周期为 0x500，预分频器在仿真时为 0，否则为 200000。

测试结果
-----------

测试等待 BASIC_TIMER0 更新中断，然后报告 "pass"。未实现基于超时的失败路径。
