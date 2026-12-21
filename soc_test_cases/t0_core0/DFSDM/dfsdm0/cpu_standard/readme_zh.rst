.. _ctest_t0_core0_dfsdm_dfsdm0_cpu_standard_zh:

cpu_standard
============

功能描述
--------------------

该测试将 DFSDM0 配置为单通道 PDM 到 PCM 转换，使用 CPU 数据注入和 ``DATPACK_STANDARD`` 数据打包模式。在标准模式下，对通道 DATAINR 寄存器的每次 32 位写入仅包含 bit[15:0] 处的单个 16 位 PDM 值。仅左通道（Filter0/Channel1）处于活动状态。滤波器使用 5 阶 sinc（FORD=4）、32 倍过采样（FOSR=32）、右移 12 位，采用软件触发，数据源为 CPU/DMA。

测试结果
-----------

向通道 DATAINR 寄存器逐个写入 800 个 16 位 PDM 值。DMA 将滤波结果传输到 ``LeftRecBuff``，缓冲区大小为 10 个采样。输出右移 8 位后与 ``DFSDM0_buffer_Ref[10]`` 比较。若所有结果一致则报告 pass，否则报告 fail。
