.. _ctest_t0_core0_dfsdm_dfsdm0_cpu_double_zh:

cpu_double
==========

功能描述
--------------------

该测试将 DFSDM0 配置为双通道 PDM 到 PCM 转换，使用 CPU 数据注入和 ``DATPACK_DUAL`` 数据打包模式。在双通道模式下，对 DATAINR 寄存器的一次 32 位写入同时包含两个通道的 PDM 数据：bit[15:0] 为左通道 PDM 数据，bit[31:16] 为右通道 PDM 数据。Filter0 使用 Channel1 并采用标准打包，Filter1 使用 Channel0 并采用双通道打包。两个滤波器均使用 3 阶 sinc（FORD=2）、64 倍过采样（FOSR=64）、右移 0 位。左滤波器使用软件触发，右滤波器使用同步触发，两者的数据源均为 CPU/DMA。

测试结果
-----------

写入 400 个 32 位字，每个字同时包含并行打包的左右通道 PDM 数据。DMA 将滤波结果传输到 ``LeftRecBuff`` 和 ``RightRecBuff``，每个通道缓冲区大小为 5 个采样。左右输出交错写入 ``PlayBuff``，并与 ``DFSDM0_buffer_Ref[10]`` 比较。若所有结果一致则报告 pass，否则报告 fail。
