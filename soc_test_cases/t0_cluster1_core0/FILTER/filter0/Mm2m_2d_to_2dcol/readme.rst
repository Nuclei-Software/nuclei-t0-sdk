.. _ctest_t0_cluster1_core0_filter_filter0_mm2m_2d_to_2dcol:

Mm2m_2d_to_2dcol
================

Function description
--------------------

This demo shows the processing frome 2D to 2dcol function, set the Tx0 & Tx1 channel to 2D mode, RX channel to 2DCol mode, the arithmetic is A + B.

Register Configure
------------------

.. code-block:: text

    1. TX0 channel:
        DataSize:     8bit
        Mode:         2D
        Kernel_Len:   3
        Package_Len:  12
        Distance_Len: 4
    2. TX1 channel:
        DataSize:     8bit
        Mode:         2D
        Kernel_Len:   3
        Package_Len:  12
        Distance_Len: 4
    3. RX  channel:
        DataSize:     8bit
        Mode:         2Dcol
        Kernel_Len:   3
        Package_Len:  3
        Distance_Len: 3
    4. Arithmetic:
        Signed:       Signed
        ByPass:       NotByPass
        Mode:         A+B

Test result
-----------

if the result of software calculation is the same as that of hardware, then printf pass, or printf fail.

IO Configuration
----------------

.. code-block:: text

    None
