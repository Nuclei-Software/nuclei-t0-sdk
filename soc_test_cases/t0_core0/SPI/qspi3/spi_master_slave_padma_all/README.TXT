/*!
    \file  README.TXT
    \brief description of the SPI ctest
    \version 2021-3-18, v1.0.1
*/

Function description:
    This demo shows master send slave receive and master receive slave send data use UDMA mode.

Test result:
    if receive data is equal to send data,printf pass, if not printf fail.

IO Connection information:
    Connect QSPI3 SCK    to QSPI4 SCK .
    Connect QSPI3 CS     to QSPI4 CS  .
    Connect QSPI3 DQ0    to QSPI4 DQ0 .
    Connect QSPI3 DQ1    to QSPI4 DQ1 .
