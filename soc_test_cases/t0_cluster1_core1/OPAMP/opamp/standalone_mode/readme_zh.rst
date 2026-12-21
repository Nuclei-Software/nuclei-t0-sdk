.. _ctest_t0_cluster1_core1_opamp_opamp_standalone_mode_zh:

standalone_mode
===============

:用途: opamp 驱动 t0_opamp.h

功能描述
--------------------

运放 1 工作在独立模式（VM_SEL = 0x0），反相和非反相输入均来自外部 pad，不使用内部增益网络。通过 OPAMP1_VP 寄存器从外部 vp pad 选择正输入，然后使能运放。

测试结果
-----------

扫描 vp 输入 pad 电压，观察高增益开环输出在 vm pad 电压附近翻转。

IO 连接信息
-------------------------

.. code-block:: text

 运放 1 vp/vm 输入 pad，运放 1 输出 pad。
