.. _ctest_t0_cluster2_core1_spi_qspi3_spi_flash_fatfs:

spi_flash_fatfs
===============

Function description
--------------------

This demo is used to test SPI write/read flash and mount fatfs test.

Test result
-----------

If the terminal displays the desired print and the file is successfully copied as filename cp.txt, the execution is considered successful, otherwise it fails.

IO Connection information
-------------------------

.. code-block:: text

    Connect QSPI3SCK    to flash CLK .
    Connect QSPI3CS     to flash CS  .
    Connect QSPI3DQ0    to flash MOSI .
    Connect QSPI3DQ1    to flash MISO .
