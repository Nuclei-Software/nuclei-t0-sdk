/*!
    \file  README.TXT
    \brief description of the lpddr4 ctest for t0_evb
    \version 2026-11-13, V1.0.0
*/
Function description:
    This demo includes lpddr4 init function and ddr test function using DMA to write and read SDRAM.
	PHY retrain is disabled(phymstr_en=0) for DISP module.
	The lpddr4 init function is compatible for both bare metal test and linux driver (copy lpddr4_init.c/lpddr4_1600_basic_dq_odt_en.h/lpddr4_1600_basic_dq_odt_dis.h).
Test result:    
    If data checher has error, print the error data and related information for debug use.
IO connection information:
    None