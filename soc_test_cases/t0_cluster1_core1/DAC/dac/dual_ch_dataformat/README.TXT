/*!
    \file  README.TXT
    \brief description of the dac dual channel data format ctest
    \version 2026-11-05, V1.0.0
    \use the dac driver t0_dac.h, dual 8 bit right aligned data format
*/
Function description:
    Both dac channels work in software trigger mode with the dual 8-bit right aligned
    data format DHR8RD and the triangle wave generation enabled (amplitude 0x1). 10
    groups of channel data are loaded and converted one by one, the DOR output of each
    conversion is checked against the software triangle wave reference model of the
    driver (DAC_Triangle_Cnt1/2).
Test result:
    If all DOR readback values match the reference model then print pass, otherwise
    print the mismatch of each channel and print fail.
IO connection information:
    None, register readback self-check.
