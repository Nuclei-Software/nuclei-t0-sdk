.. _ctest_t0_cluster1_core1_mdios_mdios0_interrupt_test_zh:

interrupt_test
==============

功能描述
--------------------

该示例用于验证 MAC 与 PHY 之间的 MDIO 接口。MAC 作为 MDIO 主机读写 PHY 的寄存器，先写入 PHY 寄存器，然后读出并与原始写入值进行比较。

测试结果
-----------

如果数据相同则 PASS，否则 fail。
