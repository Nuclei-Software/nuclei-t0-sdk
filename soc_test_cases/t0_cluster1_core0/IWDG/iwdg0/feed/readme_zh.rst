.. _ctest_t0_cluster1_core0_iwdg_iwdg0_feed_zh:

feed
====

功能描述
--------------------

该示例展示如何按固定周期重载 IWDG 计数器。配置 wiwdgkr 寄存器写入 0x5555 以使能 iwdg\_PR 和 iwdg\_RLR 寄存器的访问权限，配置 iwdgpr 进行预分频，配置 RLR 寄存器的加载值，向 Kr 寄存器写入 0xaaaa 进行加载，然后写入 0xcccc 启动。

测试结果
-----------

连续喂狗 5 次，成功则打印 pass，失败则系统复位。
