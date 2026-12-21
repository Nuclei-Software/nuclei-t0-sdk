.. _ctest_t0_cluster2_core0_comp_comp_revert_test_zh:

revert_test
===========

:用途: 使用 comp 驱动 t0_comp.h

功能描述
--------------------

比较器 1 配置为输出极性反转（CR.POLARITY），正输入来自 COMP1_INP1（由 COMP1_INP1_OPAMP1_VINP0_ADC_INP<31> pad 经 iomux 85 复用而来），负输入来自 1/2 VREF 桥，无迟滞。比较器输出路由到 COMP_COMP_OUT_3 pad。

测试结果
-----------

使正输入 pad 电压在 1/2 VREF 附近扫描，观察 COMP_COMP_OUT_3 pad 上比较器输出以反转极性翻转。

IO 连接信息
-------------------------

.. code-block:: text

 COMP1_INP1_OPAMP1_VINP0_ADC_INP<31> 输入 pad （iomux 85），COMP_COMP_OUT_3 输出 pad。
