.. _ctest_t0_core0_dfsdm_dfsdm0_cpu_turn_zh:

cpu_turn
========

功能描述
--------------------

该测试将 DFSDM0 配置为单通道 PDM 到 PCM 转换，使用 CPU 数据注入和 ``DATPACK_INTERLEAVED`` 数据打包模式。在交错模式下，对 DATAINR 寄存器的每次 32 位写入包含同一通道的两个连续 16 位 PDM 值：bit[15:0] 为第 N 个采样，bit[31:16] 为第 N+1 个采样。仅左通道（Filter0/Channel1）处于活动状态。滤波器使用 3 阶 sinc（FORD=2）、64 倍过采样（FOSR=64）、右移 0 位，采用软件触发，数据源为 CPU/DMA。

测试结果
-----------

向 DFSDM 通道数据输入寄存器写入 400 个交错 PDM 数据字（每个 32 位字包含两个连续的 16 位采样）。DMA 将滤波结果传输到 ``LeftRecBuff``，缓冲区大小为 5 个采样。输出与 ``DFSDM0_buffer_Ref[5]`` 比较。若所有结果一致则报告 pass，否则报告 fail。
