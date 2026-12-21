/*!
    \file  README.TXT
    \brief description of the opamp PGA mode ctest
    \version 2026-11-05, V1.0.0
    \use the opamp driver t0_opamp.h
*/
Function description:
    Opamp 1 works in PGA mode (VM_SEL = 0x2, the internal programmable gain feedback
    network is used) with the gain setting 9 (PGA_GAIN = 0x9). The positive input is
    selected from the external vp pad via the OPAMP1_VP register, then the opamp is
    enabled.
Test result:
    Sweep the vp input pad voltage and observe the opamp output amplified by the
    programmed gain.
IO connection information:
    Opamp 1 vp input pad, opamp 1 output pad.
