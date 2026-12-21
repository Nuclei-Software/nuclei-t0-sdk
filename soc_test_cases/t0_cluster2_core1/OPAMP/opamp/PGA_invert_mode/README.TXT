/*!
    \file  README.TXT
    \brief description of the opamp PGA invert mode ctest
    \version 2026-11-05, V1.0.0
    \use the opamp driver t0_opamp.h
*/
Function description:
    Opamp 1 works in PGA inverting configuration (VM_SEL = 0x2, PGA_GAIN = 0), the
    positive input is selected from the external vp pad via the OPAMP1_VP register,
    then the opamp is enabled.
Test result:
    Sweep the vp input pad voltage and observe the inverting opamp output on the
    output pad.
IO connection information:
    Opamp 1 vp input pad, opamp 1 output pad.
