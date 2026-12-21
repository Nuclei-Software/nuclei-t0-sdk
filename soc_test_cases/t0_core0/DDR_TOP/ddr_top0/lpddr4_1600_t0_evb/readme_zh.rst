.. _ctest_t0_core0_ddr_top_ddr_top0_lpddr4_1600_t0_evb_zh:

lpddr4_1600_t0_evb
==================

功能描述
--------------------

该示例包含 lpddr4 初始化函数以及使用 DMA 读写 SDRAM 的 ddr 测试函数。对于 DISP 模块，PHY 重训练（retrain）被禁用（phymstr_en=0）。lpddr4 初始化函数同时兼容裸机测试和 linux 驱动（复制 lpddr4_init.c/lpddr4_1600_basic_dq_odt_en.h/lpddr4_1600_basic_dq_odt_dis.h）。

测试结果
-----------

如果数据校验（data checker）出错，会打印错误数据及相关信息，用于调试。

IO 连接信息
-------------------------

.. code-block:: text

    无
