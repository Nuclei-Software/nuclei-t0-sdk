.. _ctest_t0_cluster2_core1_filter_filter0_mm2m_a_mul_b_accumulation:

Mm2m_a_mul_b_accumulation
=========================

Function description
--------------------

This demo shows the arithmetic is A\*B Accumulation function, Set the Tx0 & Tx1 channel to linear mode, RX channel to linear mode.

Register Configure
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

Test result
-----------

if the result of software calculation is the same as that of hardware, then printf pass, or printf fail.

IO Configuration
----------------

.. code-block:: text

    None
