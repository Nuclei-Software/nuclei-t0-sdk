/*!
    \file  README.TXT
    \brief description of the comp polarity revert test ctest
    \version 2026-11-05, V1.0.0
    \use the comp driver t0_comp.h
*/
Function description:
    Comparator 1 is configured with the output polarity inverted (CR.POLARITY), the
    positive input from COMP1_INP1 (muxed from the COMP1_INP1_OPAMP1_VINP0_ADC_INP<31>
    pad, iomux 85) and the negative input from the 1/2 VREF bridge, no hysteresis. The
    comparator output is routed to the COMP_COMP_OUT_3 pad.
Test result:
    Sweep the positive input pad voltage across 1/2 VREF and observe the comparator
    output toggling with the inverted polarity on the COMP_COMP_OUT_3 pad.
IO connection information:
    COMP1_INP1_OPAMP1_VINP0_ADC_INP<31> input pad (iomux 85), COMP_COMP_OUT_3 output pad.
