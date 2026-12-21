.. _ctest_t0_cluster2_core0_comp_comp_hyst_test_zh:

hyst_test
=========

:用途: 使用 comp 驱动 t0_comp.h

功能描述
--------------------

比较器 1 的正输入来自 COMP1_INP1（由 COMP1_INP1_OPAMP1_VINP0_ADC_INP<31> pad 经 iomux 85 复用而来），负输入来自 1/2 VREF 桥，无迟滞，正常极性。比较器输出路由到 COMP_COMP_OUT_3 pad。该用例旨在配合外部斜坡输入，用于观察比较器的迟滞窗口。

测试结果
-----------

用斜坡电压扫描正输入 pad，观察 COMP_COMP_OUT_3 pad 上比较器输出的翻转。

IO 连接信息
-------------------------

.. code-block:: text

 COMP1_INP1_OPAMP1_VINP0_ADC_INP<31> 输入 pad （iomux 85），COMP_COMP_OUT_3 输出 pad。
