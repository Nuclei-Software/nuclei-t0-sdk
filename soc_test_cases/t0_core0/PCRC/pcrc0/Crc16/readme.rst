.. _ctest_t0_core0_pcrc_pcrc0_crc16:

Crc16
=====

Function description
--------------------

This test configures PCRC0 to calculate 16-bit CRC values for a 63-byte test data array. It runs the CRC16-IBM, CRC16-MAXIM, CRC16-USB, CRC16-MODBUS, CRC16-CCITT, CRC16-CCITT-FALSE, CRC16-X25, CRC16-XMODEM, and CRC16-DNP variants in sequence, each with its own initial value, input/output reversal, and result XOR settings. For each variant the test checks that the IDR register is reset to 0xFFFF, compares the hardware result with the software reference ``pcrc_checksum16``, and writes the IDR value back as the INIT value to check that the hardware reproduces the result.

Test result
-----------

The test prints the calculated and reference values for each variant. It reports pass when all hardware results match the software reference and the IDR-based recalculation; otherwise, it reports fail.
