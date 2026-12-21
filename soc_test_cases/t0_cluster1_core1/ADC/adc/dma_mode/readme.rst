.. _ctest_t0_cluster1_core1_adc_adc_dma_mode:

dma_mode
========

:Use: the adc driver t0_adc.h, udma moves the convert data

Function description
--------------------

Adc 0 works in scan mode with the sequence vbat(33) -> vrefint(36) -> tempsensor(37) and the dma request enabled (CFGR.DMAEN). Udma1 moves the 3 convert results of one sequence from the ADC DMADATA0 register to the memory buffer in continuous mode, so the data collection needs no cpu read of the data register. The vbat/vrefint/ tempsensor internal paths are enabled.

Test result
-----------

The vbat/vrefint/tempsensor values are printed from the monitor registers and the udma memory buffer is printed for comparison, both should match.

IO connection information
-------------------------

.. code-block:: text

    None, internal vbat/vrefint/tempsensor channels.
