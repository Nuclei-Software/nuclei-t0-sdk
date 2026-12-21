.. _ctest_t0_core0_pcrc_pcrc0_crc7:

Crc7
====

Function description
--------------------

This test configures PCRC0 to calculate a 7-bit CRC value for a 63-byte test data array in CRC7/MMC format. The polynomial is ``0x09`` with 7-bit polynomial size, initial value 0, no input/output reversal, and no result XOR. The test checks that the IDR register is reset to 0xFF, compares the hardware result with the software reference ``pcrc_checksum7``, and writes the IDR value back as the INIT value to check that the hardware reproduces the result.

Test result
-----------

The test prints the calculated, reference, and IDR values. It reports pass when the hardware result matches the software reference and the IDR-based recalculation; otherwise, it reports fail.
