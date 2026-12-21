.. _ctest_t0_cluster2_core0_adc_adc_dma_mode_zh:

dma_mode
========

:用途: 使用 adc 驱动 t0_adc.h，由 udma 搬运转换数据

功能描述
--------------------

Adc 0 工作在扫描模式，序列为 vbat(33) -> vrefint(36) -> tempsensor(37)，并使能了 dma 请求（CFGR.DMAEN）。Udma1 以连续模式将一个序列的 3 个转换结果从 ADC DMADATA0 寄存器搬运到内存缓冲区，因此数据采集无需 cpu 读取数据寄存器。vbat/vrefint/tempsensor 内部路径已使能。

测试结果
-----------

vbat/vrefint/tempsensor 的值从监控寄存器打印，同时打印 udma 内存缓冲区以进行比较，两者应当一致。

IO 连接信息
-------------------------

.. code-block:: text

    无，内部 vbat/vrefint/tempsensor 通道。
