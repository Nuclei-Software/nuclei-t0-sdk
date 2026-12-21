.. _ctest_t0_cluster1_core1_sdio_sdio0_sdio_sdcard_dma:

sdio_sdcard_dma
===============

Function description
--------------------

SDIO0 initializes the SDCard with RX/TX FIFO threshold interrupts enabled, writes one 512-byte block of pattern data in DMA mode, reads it back and compares the data. The test runs sequentially in 1-line and 4-line bus width.

Test result
-----------

If the data read back equals the data written, the terminal prints "sdio read write successfully with 1/4 line dma mode", otherwise the fail one.

IO Connection information
-------------------------

.. code-block:: text

    Connect SDIO0_SDCLK      to SDCard_CLK
    Connect SDIO0_SDCMD      to SDCard_CMD
    Connect SDIO0_SDDATA0    to SDCard_DAT0
    Connect SDIO0_SDDATA1    to SDCard_DAT1
    Connect SDIO0_SDDATA2    to SDCard_DAT2
    Connect SDIO0_SDDATA3    to SDCard_DAT3
