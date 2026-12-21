/*!
    \file  README.TXT
    \brief description of the SPDIFRX0 to I2S (AK4619 codec) demo in dma mode
    \version 2023-11-2, V1.0.0
*/

Function description:
    This demo shows the SPDIF data received by SPDIFRX0 being forwarded to SAI0 B, which
    outputs it in I2S format to the AK4619 codec. The system clock is 98.304MHz
    (SYS_CLK_PERIOD=10.17ns in main.simargs).

    SPDIFRX0 works in stereo mode (RXSTEO) with LSB data format, parity and parity-time
    error masked, NBTR=3 and "wait for activity" enabled. Its data register (FMT0_DR) is
    transferred by UDMA PA2M channel (SPDIFRX0_SPDIFRX_DAT_DMA) in continuous mode:
    100 words (400 bytes) to g_spdifrx0_receive_buffer[200]. The SPDIFRX0 interface clock
    divider is 2.
    After SPDIFRX0 synchronization is done (SR.SYNCD), SPDIFRX_CR.SPDIFRXEN is switched
    from SYNC to ENABLE.

    In the UDMA half transfer interrupt (PA2M_HTRANS), a second PA2M channel
    (SAI0_SAI_0_B_TX_DMA) is started to copy the 100 words from g_spdifrx0_receive_buffer
    to the SAI0 B tx FIFO in continuous mode.
    SAI0 B is configured as slave tx with free protocol used as I2S (stereo, MSB first,
    frame length 64 bits with 32 bits FS active, 32-bit slot, 24-bit data, MCLK divider 4)
    and drives SAI0 B SD0 to the codec.
    SAI0 A is configured as master rx (free protocol used as I2S, frame length 64 bits with
    32 bits FS active, MCLK divider 4, SYNCOUT enabled): it generates MCLK/SCK/FS for the
    codec, receives the codec data on SAI0 A SD0, and provides the synchronization source
    (SYNCIN_1) of SAI0 B. The SAI0 S0 interface clock divider is 3.
    I2C2 SCL/SDA pads are muxed for the AK4619 codec control interface
    (codec_ak4619.c), but main() does not initialize I2C2 and does not call ak4619_init(),
    so the codec configuration has to be done outside this demo.

Test result:
    This demo does not print "pass"/"fail", the result is checked on the waveform: the I2S
    data output by SAI0 B must carry the SPDIF data received by SPDIFRX0.

IO Connection information:
    Connect the SPDIF source to the SPDIFRX0 data input
    (P0_03, iomux SPDIFRX0_SPDIFRX_IN1, SPDIFRX_CR.INSEL = SPDIFRX_IN0, input).
    Connect SAI0_A_MCLK (P0_18), SAI0_A_SCK (P0_17), SAI0_A_FS (P0_16) to the codec
    MCLK/BICK/LRCK, SAI0_A_SD0 (P0_12, input) to the codec SDTO and SAI0_B_SD0 (P0_34,
    output) to the codec SDTI.
    I2C2_SCL (P0_78) and I2C2_SDA (P0_79) are muxed for the codec control interface.
    The loopback declared in main.simargs is "sai0_spdifrx0_connect" (TEST_LOOPBACK).
