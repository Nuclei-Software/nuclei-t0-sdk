.. _ctest_t0_core0_pcrc_pcrc0_crc8:

Crc8
====

Function description
--------------------

This test configures PCRC0 to calculate 8-bit CRC values for a 63-byte test data array. It runs the CRC8, CRC8-ITU, CRC8-ROHC, and CRC8-MAXIM variants in sequence, each with its own initial value, input/output reversal, and polynomial. For each variant the test checks that the IDR register is reset to 0xFF, compares the hardware result with the software reference ``pcrc_checksum8``, and writes the IDR value back as the INIT value to check that the hardware reproduces the result.

Test result
-----------

The test prints the calculated, reference, and IDR values for each variant. It reports pass when all hardware results match the software reference and the IDR-based recalculation; otherwise, it reports fail.
