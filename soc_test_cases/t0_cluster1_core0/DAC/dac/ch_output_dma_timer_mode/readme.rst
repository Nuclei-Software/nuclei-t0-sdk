.. _ctest_t0_cluster1_core0_dac_dac_ch_output_dma_timer_mode:

ch_output_dma_timer_mode
========================

:Use: the dac driver t0_dac.h, hardware trigger and dma mode

Function description
--------------------

Both dac channels are triggered by the ADVANCED_TIMER0 TRGO event, with the output buffer mode and the dma request of both channels enabled. Udma0 channel 2 moves the 64-word dual channel wave data to the dual 12-bit right aligned holding register DHR12RD circularly in continuous mode, so the wave output is fully autonomous with no cpu involved. The vrefbuff must be powered up and trimmed before the dac output is valid.

Test result
-----------

Observe the continuous waveform on both dac channel output pads, the advanced timer keeps the trigger running, the udma keeps the data refreshed.

IO connection information
-------------------------

.. code-block:: text

    DAC channel 1/2 output pads.
