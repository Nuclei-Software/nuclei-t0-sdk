.. _ctest_t0_cluster2_core1_xec_gen2_xec_gen21_xec_mac_loopback_cmb_zh:

Xec_mac_loopback_cmb
====================

功能描述
--------------------

该示例演示命令字管理（Command Word Management，cmb）功能：cmb 通过 DMAW 操作将 TPD 消费者索引上传到主机内存，因此软件驱动无需再通过 APB 轮询 tpd_cons_idx，而是可以直接从主机内存中读取该值。

测试结果
-----------

每个数据包被 DMAR 到主机内存时，CMB 都会通过 CMB DMAW 将 TPD 消费者索引上传到 CMB_BASE_ADDR，如果满足则打印 pass，否则打印 fail。
