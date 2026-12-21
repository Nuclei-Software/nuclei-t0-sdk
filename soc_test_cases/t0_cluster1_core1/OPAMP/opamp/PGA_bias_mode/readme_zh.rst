.. _ctest_t0_cluster1_core1_opamp_opamp_pga_bias_mode_zh:

PGA_bias_mode
=============

:用途: opamp 驱动 t0_opamp.h

功能描述
--------------------

运放 1 工作在 PGA 模式（VM_SEL = 0x2），使用内部偏置网络且不额外增益（PGA_GAIN = 0）。通过 OPAMP1_VP 寄存器从外部 vp pad 选择正输入，然后使能运放。

测试结果
-----------

扫描 vp 输入 pad 电压，观察内部偏置网络配置下的运放输出。

IO 连接信息
-------------------------

.. code-block:: text

 运放 1 vp 输入 pad，运放 1 输出 pad。
