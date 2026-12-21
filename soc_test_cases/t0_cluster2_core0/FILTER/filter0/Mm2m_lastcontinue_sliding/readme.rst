.. _ctest_t0_cluster2_core0_filter_filter0_mm2m_lastcontinue_sliding:

Mm2m_lastcontinue_sliding
=========================

Function description
--------------------

This demo shows to last continue transfer, the arithmetic is A + B function, Set the Tx0 & Tx1 channel to sliding mode, RX channel to linear mode.

Register Configure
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

Test result
-----------

if the result of software calculation is the same as that of hardware before and after last transfer, then printf pass, or printf fail.

IO Configuration
----------------

.. code-block:: text

    None
