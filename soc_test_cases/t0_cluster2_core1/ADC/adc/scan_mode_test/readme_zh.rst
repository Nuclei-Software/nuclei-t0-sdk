.. _ctest_t0_cluster2_core1_adc_adc_scan_mode_test_zh:

scan_mode_test
==============

:用途: 使用 adc 驱动 t0_adc.h

功能描述
--------------------

Adc 1 工作在扫描模式，一个序列转换内部通道 vbat(33) -> vrefint(36) -> tempsensor(37)。序列长度为 3（SQR0.L = 2），SQ1 由驱动 API ADC_ChannelChoose 写入，SQ2/SQ3 直接写入 SQR0 寄存器。vbat/vrefint/tempsensor 内部路径已使能，一次软件触发即可转换整个序列。

测试结果
-----------

vbat、vrefint 和温度值从监控寄存器重复打印，温度按 (mV - 1258.29) / 4.152 + 25 计算。

IO 连接信息
-------------------------

.. code-block:: text

    无，内部 vbat/vrefint/tempsensor 通道。
