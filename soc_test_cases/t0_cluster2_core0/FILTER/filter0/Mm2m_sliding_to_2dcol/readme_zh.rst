.. _ctest_t0_cluster2_core0_filter_filter0_mm2m_sliding_to_2dcol_zh:

Mm2m_sliding_to_2dcol
=====================

功能描述
--------------------

本示例演示从 Sliding 到 2Dcol 的处理功能：将 Tx0 和 Tx1 通道设置为 Sliding 模式，将 RX 通道设置为 2DCol 模式，运算方式为 A + B。

寄存器配置
------------------

.. code-block:: text

    1. TX0 channel:
        DataSize:     8bit
        Mode:         Sliding
        Kernel_Len:   3
        Package_Len:  12
        Distance_Len: 0
    2. TX1 channel:
        DataSize:     8bit
        Mode:         Sliding
        Kernel_Len:   3
        Package_Len:  12
        Distance_Len: 0
    3. RX  channel:
        DataSize:     8bit
        Mode:         2Dcol
        Kernel_Len:   6
        Package_Len:  5
        Distance_Len: 5
    4. Arithmetic:
        Signed:       Signed
        ByPass:       NotByPass
        Mode:         A+B

测试结果
-----------

如果软件计算的结果与硬件的结果相同，则打印 pass，否则打印 fail。

IO 配置
----------------

.. code-block:: text

    None
