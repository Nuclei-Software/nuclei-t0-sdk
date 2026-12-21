.. _ctest_t0_cluster1_core1_opamp_opamp_pga_mode_zh:

PGA_mode
========

:用途: opamp 驱动 t0_opamp.h

功能描述
--------------------

运放 1 工作在 PGA 模式（VM_SEL = 0x2，使用内部可编程增益反馈网络），增益设置为 9（PGA_GAIN = 0x9）。通过 OPAMP1_VP 寄存器从外部 vp pad 选择正输入，然后使能运放。

测试结果
-----------

扫描 vp 输入 pad 电压，观察运放输出被编程增益放大。

IO 连接信息
-------------------------

.. code-block:: text

 运放 1 vp 输入 pad，运放 1 输出 pad。
