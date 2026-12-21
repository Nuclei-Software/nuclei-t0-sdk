.. _ctest_t0_cluster1_core1_comp_comp_common_test_zh:

common_test
===========

:用途: 使用 comp 驱动 t0_comp.h

功能描述
--------------------

比较器 1 的正输入来自 COMP1_INP1，负输入来自 1/2 VREF 桥（使能 BRGEN/SCALEN），无迟滞，正常极性。比较器输出路由到 COMP_COMP_OUT_4 pad。在 1/2 VREF 负输入有效之前，必须先为 vref 上电并进行修调。

测试结果
-----------

使 COMP1_INP1 输入电压在 1/2 VREF 附近扫描，观察 COMP_COMP_OUT_4 pad 上比较器输出电平的翻转。

IO 连接信息
-------------------------

.. code-block:: text

 COMP1_INP1 输入 pad，COMP_COMP_OUT_4 输出 pad。
