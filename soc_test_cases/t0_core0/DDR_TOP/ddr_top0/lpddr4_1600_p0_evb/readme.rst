.. _ctest_t0_core0_ddr_top_ddr_top0_lpddr4_1600_p0_evb:

lpddr4_1600_p0_evb
==================

Function description
--------------------

This demo includes lpddr4 init function and ddr test function using DMA to write and read SDRAM. PHY retrain is disabled(phymstr_en=0) for DISP module. The lpddr4 init function is compatible for both bare metal test and linux driver (copy lpddr4_init.c/lpddr4_1600_basic_dq_odt_en.h/lpddr4_1600_basic_dq_odt_dis.h).

Test result
-----------

If data checher has error, print the error data and related information for debug use.

IO connection information
-------------------------

.. code-block:: text

    None
