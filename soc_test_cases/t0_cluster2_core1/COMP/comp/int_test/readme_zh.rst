.. _ctest_t0_cluster2_core1_comp_comp_int_test_zh:

int_test
========

:用途: 使用 comp 驱动 t0_comp.h

功能描述
--------------------

比较器 1 的正输入来自 COMP1_INP1，负输入来自 1/2 VREF 桥，并使能比较器输出中断（CR.ITEN）。该中断以电平触发方式注册到 ECLIC，处理程序在每次比较器输出事件时打印状态寄存器 SR。

测试结果
-----------

使 COMP1_INP1 输入电压在 1/2 VREF 附近扫描，中断服务程序在每次输出电平变化时打印 SR 寄存器值。

IO 连接信息
-------------------------

.. code-block:: text

 COMP1_INP1 输入 pad。
