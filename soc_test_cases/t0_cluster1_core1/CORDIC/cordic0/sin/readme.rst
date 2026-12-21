.. _ctest_t0_cluster1_core1_cordic_cordic0_sin:

sin
===

Function description
--------------------

This test configures CORDIC0 for the sine function with scale 0, two input words, and two output words per calculation. It sends 64 input words for 32 calculations.

Test result
-----------

The test checks all 64 output words against their references using a threshold of ``0x1800``. It reports pass when every result is within the threshold; otherwise, it reports fail.
