.. _ctest_t0_cluster2_core1_dac_dac_noise_wave_triangle_hard_zh:

noise_wave_triangle_hard
========================

:用途: 使用 dac 驱动 t0_dac.h，硬件波形生成

功能描述
--------------------

两个 dac 通道均工作在软件触发模式，并使能输出缓冲模式。通道 1 通过硬件波形发生器生成噪声波，通道 2 生成三角波（CR 寄存器的 WAVE/MAMP 字段，幅度 0xd），波形叠加在加载到双 12 位左对齐保持寄存器 DHR12LD 的基础数据上。在 dac 输出有效之前，必须先为 vrefbuff 上电并进行修调。

测试结果
-----------

在通道 1 输出 pad 上观察噪声波，在通道 2 输出 pad 上观察三角波，波形以无限循环方式重复，便于交互式测量。

IO 连接信息
-------------------------

.. code-block:: text

 DAC 通道 1/2 输出 pad。
