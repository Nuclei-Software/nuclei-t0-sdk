.. _ctest_t0_cluster2_core0_xec_gen2_xec_gen21_xec_mac_loopback_auto_pad_zh:

Xec_mac_loopback_auto_pad
=========================

功能描述
--------------------

该示例演示：如果使能 MAC_CTRL_REG 中的 CRCE 位，则对小于 64 字节的发送数据包自动填充 0 的功能。

测试结果
-----------

传输结束时，如果接收到的数据包长度为 64 字节，则打印 pass，否则打印 fail。
