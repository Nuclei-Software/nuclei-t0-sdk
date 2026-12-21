/*!
    \file  README.TXT
    \brief description of the ddr4 ctest for p0_evb
    \version 2026-11-13, V1.0.0
*/
Function description:
    This demo includes ddr4 init function and ddr test function using DMA to write and read SDRAM.
	The ddr4 init function is compatible for both bare metal test and linux driver (copy ddr4_init.c/ddr4_1600_basic.h).
Test result:
    If data checher has error, print the error data and related information for debug use.
IO connection information:
    None