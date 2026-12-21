.. _ctest_t0_cluster2_core0_opamp_opamp_foller_mode_zh:

foller_mode
===========

:用途: opamp 驱动 t0_opamp.h

功能描述
--------------------

运放 1 工作在跟随器模式（VM_SEL = 0x3，反相输入在内部连接到运放输出），不使用增益网络。通过 OPAMP1_VP 寄存器从外部 vp pad 选择正输入，然后使能运放。在运放偏置有效之前，vref 必须上电并完成 trim。

测试结果
-----------

扫描 vp 输入 pad 电压，观察运放输出以增益 1 跟随输入。

IO 连接信息
-------------------------

.. code-block:: text

 运放 1 vp 输入 pad，运放 1 输出 pad。
