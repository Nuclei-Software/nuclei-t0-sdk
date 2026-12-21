/*!
    \file  README.TXT
    \brief description of the opamp standalone mode ctest
    \version 2026-11-05, V1.0.0
    \use the opamp driver t0_opamp.h
*/
Function description:
    Opamp 1 works in standalone mode (VM_SEL = 0x0), both the inverting and non-inverting
    inputs come from the external pads and no internal gain network is used. The
    positive input is selected from the external vp pad via the OPAMP1_VP register,
    then the opamp is enabled.
Test result:
    Sweep the vp input pad voltage and observe the high gain open loop output
    toggling near the vm pad voltage.
IO connection information:
    Opamp 1 vp/vm input pads, opamp 1 output pad.
