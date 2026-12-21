.. _ctest_t0_cluster2_core0_hs_sdio_hs_sdio0_emmc_copy:

emmc_copy
=========

Function description
--------------------

This demo shows the FatFs level operation on EMMC via HS_SDIO0: mount the card (format it if mount fails), create the file hello.txt with test data, then copy it to hello_cp.txt, all in 8-line DMA mode.

.. code-block:: text

    NOTE:
    1.An EMMC in FAT32 format should be prepared first.
    2.The source file hello.txt is created by the demo itself.

Test result
-----------

If the terminal displays the desired print and the file is successfully copied as hello_cp.txt, the execution is considered successful, otherwise it fails.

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
