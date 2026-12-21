.. _ctest_t0_cluster1_core0_opamp_opamp_calibration_mode_zh:

calibration_mode
================

:用途: opamp 驱动 t0_opamp.h

功能描述
--------------------

运放 1 通过驱动函数 OPAMP_CalConfig 执行自校准；启用用户 trim 模式后，对 OTR 寄存器的 n 和 p mosfet 偏置 trim 字段执行二分扫描，trim 结果保存在 OTR 中。在校准前后分别打印 OTR 值。随后将运放配置为增益 9 的 PGA 模式以正常工作。

测试结果
-----------

校准后打印的 OTR 值是 n 和 p mosfet 的 trim 偏置对，此后运放在 PGA 模式下使用经 trim 的偏置工作。

IO 连接信息
-------------------------

.. code-block:: text

 运放 1 vp 输入 pad，运放 1 输出 pad。
