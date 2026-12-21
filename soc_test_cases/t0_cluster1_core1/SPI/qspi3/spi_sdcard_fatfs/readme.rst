.. _ctest_t0_cluster1_core1_spi_qspi3_spi_sdcard_fatfs:

spi_sdcard_fatfs
================

Function description
--------------------

This demo is used to test SPI write/read sdcard and mount fatfs test.

Test result
-----------

If the terminal displays the desired print and the file is successfully copied as filename cp.txt, the execution is considered successful, otherwise it fails.

IO Connection information
-------------------------

.. code-block:: text

    Connect QSPI3SCK    to sdcard CLK .
    Connect QSPI3CS     to sdcard CS  .
    Connect QSPI3DQ0    to sdcard MOSI .
    Connect QSPI3DQ1    to sdcard MISO .
