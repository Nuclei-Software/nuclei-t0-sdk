/*!
    \file  README.TXT
    \brief description of the dac noise and triangle wave hardware generation ctest
    \version 2026-11-05, V1.0.0
    \use the dac driver t0_dac.h, hardware wave generation
*/
Function description:
    Both dac channels work in software trigger mode with the output buffer mode enabled.
    Channel 1 generates the noise wave and channel 2 generates the triangle wave by the
    hardware wave generator (WAVE/MAMP fields of the CR register, amplitude 0xd), the
    wave is added on the base data loaded to the dual 12-bit left aligned holding
    register DHR12LD. The vrefbuff must be powered up and trimmed before the dac output
    is valid.
Test result:
    Observe the noise wave on the channel 1 output pad and the triangle wave on the
    channel 2 output pad, the waveform repeats in an infinite loop for interactive
    measurement.
IO connection information:
    DAC channel 1/2 output pads.
