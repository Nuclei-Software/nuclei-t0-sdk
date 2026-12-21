/*!
    \file  README.TXT
    \brief description of the SPDIFRX0 auto ctest (SAI0 A SPDIF tx loopback to SPDIFRX0 rx, DMA compare)
    \version 2023-11-2, V1.0.0
*/

Function description:
    This demo shows SAI0 sub-block A working as SPDIF transmitter and SPDIFRX0 as receiver.
    SAI0 A and SPDIFRX0 are connected by an external loopback, see IO Connection information.
    The system clock is 98.304MHz (SYS_CLK_PERIOD=10.17ns in main.simargs).

    SAI0 A is configured as master tx with SPDIF protocol (asynchronous, mono mode, LSB first,
    frame length 32 bits with 16 bits FS active, 32-bit slot, 24-bit data, no MCLK output,
    MCKDIV=32), the SAI0 S0 interface clock divider is 0 and the SPDIFRX0 interface clock
    divider is 2.
    The CPU keeps writing the pattern 0x01~0x08,0x08~0x02 (15 words) into the SAI0 A tx FIFO
    while the FIFO fill level (INT_STATUS[10:8]) is not over 3/4 (0~3).

    SPDIFRX0 works in stereo mode (RXSTEO) with LSB data format (DRFMT=LSB), channel status
    taken from channel B (CHSEL), NBTR=3 and "wait for activity" enabled. Its data register
    (FMT0_DR) is transferred by UDMA PA2M channel (SPDIFRX0_SPDIFRX_DAT_DMA) in normal mode:
    200 words (800 bytes) to the ACC SRAM buffer at 0xF8800000+0x10000-0x200.
    When the full transfer interrupt (FTRANS) is asserted, the 200 words are copied to
    g_spdifrx0_receive_buffer, then the data pair 0x01,0x02 is searched. The 15 words that
    follow this pair are compared (after masking with 0x0FFFFFFF) with the pattern sent
    by SAI0 A.

Test result:
    If the 15 words received by SPDIFRX0 are equal to the 15 words sent by SAI0 A,
    print "pass", if not, print "fail".

IO Connection information:
    Connect SAI0_A_SD0 (P0_05, iomux SAI0_SAI0_A_SD0, output) to the SPDIFRX0 data input
    (P0_04, iomux SPDIFRX0_SPDIFRX_IN1, SPDIFRX_CR.INSEL = SPDIFRX_IN0, input).
    The loopback used by the simulation is "sai0_spdifrx0_connect"
    (TEST_LOOPBACK in main.simargs).
