.. _ctest_t0_cluster2_core1_xec_gen2_xec_gen21_xec_mac_loopback_hash_table_zh:

Xec_mac_loopback_hash_table
===========================

功能描述
--------------------

该示例说明了如何使用 XEC 发送以太网帧和接收以太网帧，本用例工作在 MAC 回环模式，并使能哈希表对接收数据包进行过滤：只有命中哈希表的 MAC 目的地址才能成功接收，否则 MAC_RX_ADDR_ERR 寄存器会统计目的地址错误的数据包。

测试结果
-----------

只有命中哈希表的 MAC 目的地址才能成功接收，并会比较源 buffer 与目的 buffer 以确认所有数据均已正确传输。如果满足则打印 pass，否则打印 fail。
