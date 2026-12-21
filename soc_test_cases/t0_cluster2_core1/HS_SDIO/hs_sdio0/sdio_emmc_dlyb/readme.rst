.. _ctest_t0_cluster2_core1_hs_sdio_hs_sdio0_sdio_emmc_dlyb:

sdio_emmc_dlyb
==============

Function description
--------------------

The demo selects the DLYB clock source of HS_SDIO0 first (the DLYB_SDIO macro selects the output clock, otherwise the input clock), then writes one 512-byte block of pattern data to EMMC, reads it back and compares the data in 8-line CPU (polling) mode. It is used to validate the eMMC data path when the delay chain is inserted.

.. code-block:: text

    NOTE:
    1.The 1-line and 4-line sections are currently disabled in code.

Test result
-----------

If the data read back equals the data written, the terminal prints "hs_sdio read write successfully with 8 line cpu mode", otherwise the fail one.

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
