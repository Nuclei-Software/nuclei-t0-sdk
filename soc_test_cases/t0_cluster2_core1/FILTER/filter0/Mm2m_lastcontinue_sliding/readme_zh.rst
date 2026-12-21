.. _ctest_t0_cluster2_core1_filter_filter0_mm2m_lastcontinue_sliding_zh:

Mm2m_lastcontinue_sliding
=========================

功能描述
--------------------

本示例演示最后一次连续传输（last continue transfer）功能，运算方式为 A + B：将 Tx0 和 Tx1 通道设置为 sliding 模式，将 RX 通道设置为 linear 模式。

寄存器配置
------------------

.. code-block:: text

    1. TX0 channel:
        DataSize:     8bit
        Mode:         sliding
        Kernel_Len:   3
        Package_Len:  5
        Distance_Len: 0
    2. TX1 channel:
        DataSize:     8bit
        Mode:         sliding
        Kernel_Len:   3
        Package_Len:  5
        Distance_Len: 0
    3. RX  channel:
        DataSize:     8bit
        Mode:         linear
        Kernel_Len:   9
        Package_Len:  1
        Distance_Len: 0
    4. Arithmetic:
        Signed:       Signed
        ByPass:       NotByPass
        Mode:         A+B

测试结果
-----------

如果软件计算的结果在最后一次传输前后均与硬件的结果相同，则打印 pass，否则打印 fail。

IO 配置
----------------

.. code-block:: text

    None
