.. _ctest_t0_core0_ddr_top_ddr_top0_ddr4_1600_p0_evb_zh:

ddr4_1600_p0_evb
================

功能描述
--------------------

该示例包含 ddr4 初始化函数以及使用 DMA 读写 SDRAM 的 ddr 测试函数。ddr4 初始化函数同时兼容裸机测试和 linux 驱动（复制 ddr4_init.c/ddr4_1600_basic.h）。

测试结果
-----------

如果数据校验（data checker）出错，会打印错误数据及相关信息，用于调试。

IO 连接信息
-------------------------

.. code-block:: text

    无
