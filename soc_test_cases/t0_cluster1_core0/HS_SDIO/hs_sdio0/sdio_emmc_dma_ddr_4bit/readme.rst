.. _ctest_t0_cluster1_core0_hs_sdio_hs_sdio0_sdio_emmc_dma_ddr_4bit:

sdio_emmc_dma_ddr_4bit
======================

Function description
--------------------

HS_SDIO0 initializes the eMMC in DDR bus mode with 4-line width and RX/TX FIFO threshold interrupts enabled, writes one 512-byte block of pattern data in DMA mode, reads it back and compares the data. It validates the double data rate DMA transfer path.

Test result
-----------

If the data read back equals the data written, the terminal prints "hs_sdio read write successfully with 4 line ddr dma mode", otherwise the fail one.

IO Connection information
-------------------------

.. code-block:: text

    Connect SDIO0_SDCLK      to EMMC_CLK
    Connect SDIO0_SDCMD      to EMMC_CMD
    Connect SDIO0_SDDATA0    to EMMC_DAT0
    Connect SDIO0_SDDATA1    to EMMC_DAT1
    Connect SDIO0_SDDATA2    to EMMC_DAT2
    Connect SDIO0_SDDATA3    to EMMC_DAT3
    Connect SDIO0_SDDATA4    to EMMC_DAT4
    Connect SDIO0_SDDATA5    to EMMC_DAT5
    Connect SDIO0_SDDATA6    to EMMC_DAT6
    Connect SDIO0_SDDATA7    to EMMC_DAT7
