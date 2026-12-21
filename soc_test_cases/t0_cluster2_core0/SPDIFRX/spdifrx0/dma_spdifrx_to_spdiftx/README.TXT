/*!
    \file  README.TXT
    \brief description of the SPDIFRX0 to SAI0 A SPDIF tx demo in dma mode
    \version 2023-11-2, V1.0.0
*/

Function description:
    This demo shows the SPDIF data received by SPDIFRX0 being forwarded to SAI0 A, which
    transmits it again as SPDIF. SPDIFRX0 input and SAI0 A SD0 output are connected by an
    external loopback, see IO Connection information.
    The system clock is 98.304MHz (SYS_CLK_PERIOD=10.17ns in main.simargs).

    SPDIFRX0 works in stereo mode (RXSTEO) with LSB data format, parity and parity-time
    error masked, NBTR=3 and "wait for activity" enabled, its data register (FMT0_DR) is
    transferred by UDMA PA2M channel (SPDIFRX0_SPDIFRX_DAT_DMA) in continuous mode:
    100 words (400 bytes) to g_spdifrx0_receive_buffer[200]. The SPDIFRX0 interface clock
    divider is 2.
    After SPDIFRX0 synchronization is done (SR.SYNCD), SPDIFRX_CR.SPDIFRXEN is switched
    from SYNC to ENABLE.

    In the UDMA half transfer interrupt (PA2M_HTRANS), a second PA2M channel
    (SAI0_SAI_0_A_TX_DMA) is started to copy the 100 words from g_spdifrx0_receive_buffer
    to the SAI0 A tx FIFO in continuous mode, so SAI0 A keeps transmitting the received data.
    SAI0 A is configured as master tx with SPDIF protocol (inner synchronous, stereo,
    LSB first, frame length 32 bits with 16 bits FS active, 32-bit slot, 24-bit data,
    no MCLK output, MCKDIV=32). SAI0 B is configured as slave rx with free protocol
    (frame length 64 bits with 32 bits FS active, MSB first, MCLK divider 4) and is not
    used as a data path in this demo. The SAI0 S0 interface clock divider is 0.

Test result:
    This demo does not print "pass"/"fail", the result is checked on the waveform: the SPDIF
    output of SAI0 A (which is looped back into SPDIFRX0) must be identical to the received
    SPDIF input data.

IO Connection information:
    Connect SAI0_A_SD0 (P0_02, iomux SAI0_SAI0_A_SD0, output) to the SPDIFRX0 data input
    (P0_03, iomux SPDIFRX0_SPDIFRX_IN1, SPDIFRX_CR.INSEL = SPDIFRX_IN0, input).
    The loopback used by the simulation is "sai0_spdifrx0_connect"
    (TEST_LOOPBACK in main.simargs).
