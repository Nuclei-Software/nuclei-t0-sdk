.. _ctest_t0_cluster1_core1_filter_filter0_mm2m_a_mul_b_accumulation_zh:

Mm2m_a_mul_b_accumulation
=========================

功能描述
--------------------

本示例演示运算方式为 A\*B 累加的功能：将 Tx0 和 Tx1 通道设置为 linear 模式，将 RX 通道设置为 linear 模式。

寄存器配置
------------------

.. code-block:: text

    1. TX0 channel:
        DataSize:     8bit
        Mode:         linear
        Kernel_Len:   8
        Package_Len:  1
        Distance_Len: 0
    2. TX1 channel:
        DataSize:     8bit
        Mode:         linear
        Kernel_Len:   8
        Package_Len:  1
        Distance_Len: 0
    3. RX  channel:
        DataSize:     8bit
        Mode:         linear
        Kernel_Len:   1
        Package_Len:  1
        Distance_Len: 0
    4. Arithmetic:
        Signed:       Signed
        ByPass:       NotByPass
        Mode:         A*B Accumulation

测试结果
-----------

如果软件计算的结果与硬件的结果相同，则打印 pass，否则打印 fail。

IO 配置
----------------

.. code-block:: text

    None
