.. _ctest_t0_cluster2_core0_sdio_sdio0_sdcard_copy:

sdcard_copy
===========

Function description
--------------------

This demo shows the FatFs level operation on SDCard via SDIO0: mount the card (format it if mount fails), create the file hello.txt with test data, then copy it to hello_cp.txt, all in 4-line DMA mode.

.. code-block:: text

    NOTE:
    1.An SDCard in FAT32 format should be prepared first.
    2.The source file hello.txt is created by the demo itself.

Test result
-----------

If the terminal displays the desired print and the file is successfully copied as hello_cp.txt, the execution is considered successful, otherwise it fails.

IO Connection information
-------------------------

.. code-block:: text

    Connect SDIO0_SDCLK      to SDCard_CLK
    Connect SDIO0_SDCMD      to SDCard_CMD
    Connect SDIO0_SDDATA0    to SDCard_DAT0
    Connect SDIO0_SDDATA1    to SDCard_DAT1
    Connect SDIO0_SDDATA2    to SDCard_DAT2
    Connect SDIO0_SDDATA3    to SDCard_DAT3
