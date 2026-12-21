.. _ctest_t0_cluster1_core0_adc_adc_scan_mode_test:

scan_mode_test
==============

:Use: the adc driver t0_adc.h

Function description
--------------------

Adc 1 works in scan mode, one sequence converts the internal channels vbat(33) -> vrefint(36) -> tempsensor(37). The sequence length is 3 (SQR0.L = 2), SQ1 is written by the driver API ADC_ChannelChoose, SQ2/SQ3 are written to the SQR0 register directly. The vbat/vrefint/tempsensor internal paths are enabled, one software trigger converts the whole sequence.

Test result
-----------

The vbat, vrefint and temperature values are printed repeatedly from the monitor registers, the temperature is calculated as (mV - 1258.29) / 4.152 + 25.

IO connection information
-------------------------

.. code-block:: text

    None, internal vbat/vrefint/tempsensor channels.
