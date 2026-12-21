.. _ctest_t0_cluster1_core1_sdio_sdio0_sdio_sdcard_multiblk_cpu:

sdio_sdcard_multiblk_cpu
========================

Function description
--------------------

SDIO0 initializes the SDCard, writes 12 blocks (12 x 512 bytes) of pattern data to consecutive sectors in CPU (polling) mode with 4-line bus width, reads them back and compares the data. It validates the multi-block transfer capability of SDIO.

Test result
-----------

If the data read back equals the data written, the terminal prints "sdio read write multi-block successfully with 4 line cpu mode", otherwise the fail one.

IO Connection information
-------------------------

.. code-block:: text

    Connect SDIO0_SDCLK      to SDCard_CLK
    Connect SDIO0_SDCMD      to SDCard_CMD
    Connect SDIO0_SDDATA0    to SDCard_DAT0
    Connect SDIO0_SDDATA1    to SDCard_DAT1
    Connect SDIO0_SDDATA2    to SDCard_DAT2
    Connect SDIO0_SDDATA3    to SDCard_DAT3
