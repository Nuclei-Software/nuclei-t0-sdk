.. _ctest_t0_cluster1_core1_adc_adc_single_mode:

single_mode
===========

:Use: the adc driver t0_adc.h

Function description
--------------------

The 3 adc instances all work in single convert mode, each one monitors one internal channel : adc 0 converts the vbat channel 33, adc 1 converts the vrefint channel 36, adc 2 converts the tempsensor channel 37. The vbat/vrefint/ tempsensor internal paths are enabled and every instance monitors all of them. Before the first conversion the calibration and the offset compensation are applied once.

Test result
-----------

The Vbat/4 voltage, the VrefInt voltage and the temperature are printed repeatedly from the monitor registers of the 3 instances.

IO connection information
-------------------------

.. code-block:: text

    None, internal vbat/vrefint/tempsensor channels.
