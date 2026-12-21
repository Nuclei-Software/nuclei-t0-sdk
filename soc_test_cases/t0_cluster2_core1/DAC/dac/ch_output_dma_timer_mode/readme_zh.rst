.. _ctest_t0_cluster2_core1_dac_dac_ch_output_dma_timer_mode_zh:

ch_output_dma_timer_mode
========================

:用途: 使用 dac 驱动 t0_dac.h，硬件触发和 dma 模式

功能描述
--------------------

两个 dac 通道均由 ADVANCED_TIMER0 TRGO 事件触发，并使能输出缓冲模式以及两个通道的 dma 请求。Udma0 通道 2 以连续模式循环地将 64 字双通道波形数据搬运到双 12 位右对齐保持寄存器 DHR12RD，因此波形输出完全自主运行，无需 cpu 参与。在 dac 输出有效之前，必须先为 vrefbuff 上电并进行修调。

测试结果
-----------

在两个 dac 通道输出 pad 上观察连续波形，advanced timer 持续产生触发，udma 持续刷新数据。

IO 连接信息
-------------------------

.. code-block:: text

 DAC 通道 1/2 输出 pad。
