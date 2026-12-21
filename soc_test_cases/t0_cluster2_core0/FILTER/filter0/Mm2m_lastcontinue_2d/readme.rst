.. _ctest_t0_cluster2_core0_filter_filter0_mm2m_lastcontinue_2d:

Mm2m_lastcontinue_2d
====================

Function description
--------------------

This demo shows to last continue transfer, the arithmetic is A\*B Accumulation, Set the Tx0 & Tx1 channel to 2D mode, RX channel to linear mode.

Register Configure
------------------

.. code-block:: text

    1. TX0 channel:
        DataSize:     32bit
        Mode:         2D
        Kernel_Len:   3
        Package_Len:  0x12
        Distance_Len: 4
    2. TX1 channel:
        DataSize:     32bit
        Mode:         2D
        Kernel_Len:   3
        Package_Len:  0x12
        Distance_Len: 4
    3. RX  channel:
        DataSize:     32bit
        Mode:         linear
        Kernel_Len:   4
        Package_Len:  0
        Distance_Len: 0
    4. Arithmetic:
        Signed:       NotSigned
        ByPass:       NotByPass
        Mode:         A*B Accumulation

Test result
-----------

if the result of software calculation is the same as that of hardware before and after last transfer, then printf pass, or printf fail.

IO Configuration
----------------

.. code-block:: text

    None
