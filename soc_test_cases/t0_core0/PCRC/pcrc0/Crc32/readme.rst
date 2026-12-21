.. _ctest_t0_core0_pcrc_pcrc0_crc32:

Crc32
=====

Function description
--------------------

This test configures PCRC0 to calculate 32-bit CRC values for a 63-byte test data array. It runs the CRC32 (with byte reversal and result XOR) and CRC32MPEG variants in sequence using the polynomial ``0x04C11DB7``. For each variant the test checks that the IDR register is reset to 0xFFFFFFFF, compares the hardware result with the software reference ``pcrc_checksum32``, and writes the IDR value back as the INIT value to check that the hardware reproduces the result.

Test result
-----------

The test prints the calculated and reference values for each variant. It reports pass when all hardware results match the software reference and the IDR-based recalculation; otherwise, it reports fail.
