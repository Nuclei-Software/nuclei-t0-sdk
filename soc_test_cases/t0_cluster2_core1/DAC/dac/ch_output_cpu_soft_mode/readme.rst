.. _ctest_t0_cluster2_core1_dac_dac_ch_output_cpu_soft_mode:

ch_output_cpu_soft_mode
=======================

:Use: the dac driver t0_dac.h, software trigger mode

Function description
--------------------

Both dac channels work in software trigger mode with the output buffer mode enabled. Cpu loads the 64-point triangle wave (channel 1) and square wave (channel 2) data to the dual 12-bit left aligned holding register DHR12LD, then generates a software trigger, one trigger converts one point. The vrefbuff must be powered up and trimmed before the dac output is valid.

Test result
-----------

Observe the triangle/square wave on both dac channel output pads, the waveform repeats in an infinite loop for interactive measurement.

IO connection information
-------------------------

.. code-block:: text

    DAC channel 1/2 output pads.
