/*!
    \file  README.TXT
    \brief description of the comp common test ctest
    \version 2026-11-05, V1.0.0
    \use the comp driver t0_comp.h
*/
Function description:
    Comparator 1 is configured with the positive input from COMP1_INP1 and the negative
    input from the 1/2 VREF bridge (BRGEN/SCALEN enabled), no hysteresis, normal
    polarity. The comparator output is routed to the COMP_COMP_OUT_4 pad. The vref must
    be powered up and trimmed before the 1/2 VREF negative input is valid.
Test result:
    Sweep the COMP1_INP1 input voltage across 1/2 VREF and observe the comparator
    output level toggling on the COMP_COMP_OUT_4 pad.
IO connection information:
    COMP1_INP1 input pad, COMP_COMP_OUT_4 output pad.
