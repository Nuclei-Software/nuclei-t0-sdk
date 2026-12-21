.. _ctest_t0_cluster2_core1_lgpio_lgpio0_lgpio_evasion_mode_zh:

lgpio_evasion_mode
==================

功能描述
--------------------

将 LGPIO0 pin 0 配置为上升沿中断输入，pin 1 配置为输出。测试先将 pin 1 拉低再拉高，同时统计 pin 0 的中断次数。

测试结果
-----------

当前代码不读取或比较输入与输出电平。仅当中断计数等于 2 时报告 fail；计数为 0、1 或大于 2 时均报告 pass。

注意
----

源代码未建立或验证 pin 0 与 pin 1 之间的物理连接。
