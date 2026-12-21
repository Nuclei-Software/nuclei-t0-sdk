.. _ctest_t0_cluster1_core1_spi_qspi_xip1_spi_xip_psram:

spi_xip_psram
=============

:Date: 2026-11-10

Function description
--------------------

.. code-block:: text

    This demo is used to test the APS12808L-OBMx (Xccela octal DDR)
    PSRAM on QSPI_XIP1, in two access modes:
    1. XIP mode   - mode-register and array read/write through the
                    direct-mapped window (engine frames: 0x00 read /
                    0x80 write, 0x40 / 0xC0 register, octal DDR).
    2. FIFO mode  - register ID check, 32B and 256B write/read
                    compare through the PSRAM component driver
                    (Components/PSRAM, SCK fast enough for tCEM).

Test result
-----------

the test results are printed out via USART PASS/FAIL/TODO.

IO Connection information
-------------------------

.. code-block:: text

    Connect QSPI_XIP1SCK    to psram SCK .
    Connect QSPI_XIP1CS     to psram CS  .
    Connect QSPI_XIP1DQS    to psram DQS .
    Connect QSPI_XIP1DQ0    to psram DQ0 .
    Connect QSPI_XIP1DQ1    to psram DQ1 .
    Connect QSPI_XIP1DQ2    to psram DQ2 .
    Connect QSPI_XIP1DQ3    to psram DQ3 .
    Connect QSPI_XIP1DQ4    to psram DQ4 .
    Connect QSPI_XIP1DQ5    to psram DQ5 .
    Connect QSPI_XIP1DQ6    to psram DQ6 .
    Connect QSPI_XIP1DQ7    to psram DQ7 .
