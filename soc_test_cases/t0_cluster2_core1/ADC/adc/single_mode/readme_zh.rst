.. _ctest_t0_cluster2_core1_adc_adc_single_mode_zh:

single_mode
===========

:用途: 使用 adc 驱动 t0_adc.h

功能描述
--------------------

3 个 adc 实例均工作在单次转换模式，每个实例监控一个内部通道：adc 0 转换 vbat 通道 33，adc 1 转换 vrefint 通道 36，adc 2 转换 tempsensor 通道 37。vbat/vrefint/tempsensor 内部路径已使能，每个实例都监控所有这些路径。在第一次转换之前执行一次校准和失调补偿。

测试结果
-----------

Vbat/4 电压、VrefInt 电压和温度从 3 个实例的监控寄存器重复打印。

IO 连接信息
-------------------------

.. code-block:: text

    无，内部 vbat/vrefint/tempsensor 通道。
