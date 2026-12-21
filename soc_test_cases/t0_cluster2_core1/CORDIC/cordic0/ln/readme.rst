.. _ctest_t0_cluster2_core1_cordic_cordic0_ln:

ln
==

Function description
--------------------

This test configures CORDIC0 for the natural logarithm function with 24 iterations and scale 1. It sends ``x / 2`` as the input and interprets the output as ``ln(x) / 4``.

Test result
-----------

The test checks 46 inputs with a tolerance of 2^-18. It reports pass when all results are within the tolerance; otherwise, it reports fail.
