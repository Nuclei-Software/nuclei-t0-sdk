.. _ctest_t0_cluster2_core0_spi_qspi3_spi_master_slave_padma_all:

spi_master_slave_padma_all
==========================

Function description
--------------------

This demo shows master send slave receive and master receive slave send data use UDMA mode.

Test result
-----------

if receive data is equal to send data,printf pass, if not printf fail.

IO Connection information
-------------------------

.. code-block:: text

    Connect QSPI3 SCK    to QSPI4 SCK .
    Connect QSPI3 CS     to QSPI4 CS  .
    Connect QSPI3 DQ0    to QSPI4 DQ0 .
    Connect QSPI3 DQ1    to QSPI4 DQ1 .
