.. _ctest_t0_core0_dfsdm_dfsdm0_dma_standard_zh:

dma_standard
============

功能描述
--------------------

该测试将 DFSDM0 配置为单通道 PDM 到 PCM 转换，使用 M2M DMA 提供 PDM 数据。PDM 数据通过 UDMA 以存储器到存储器模式从内存传输到 DFSDM 通道数据输入寄存器（使用 ACC_UDMA0_M2M_CH0），滤波后的 PCM 输出通过外设到存储器 DMA 传输到内存。滤波器使用 5 阶 sinc（FORD=4）、32 倍过采样（FOSR=32）、右移 12 位，采用标准数据打包、软件触发，数据源为 CPU/DMA。

测试结果
-----------

当前代码从 ``uint16_t[800]`` 源数组配置一次 3200 字节的 M2M 传输，源和目的位宽均为 32 位。滤波结果传输到 ``LeftRecBuff``（缓冲区大小为 10 个采样），右移 8 位后与 ``DFSDM0_buffer_Ref[10]`` 比较。M2M 的位宽和长度与源数组大小不匹配，本测试仅记录当前配置，不推断预期的采样数。若所有结果一致则报告 pass，否则报告 fail。
