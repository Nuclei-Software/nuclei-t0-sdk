.. _ctest_t0_cluster2_core1_cordic_cordic0_modulus:

modulus
=======

Function description
--------------------

This test configures CORDIC0 for the modulus function with 16 iterations, two input words, and two output words per calculation. It processes 24 input vectors.

Test result
-----------

The test checks the saturated modulus and ``atan2(y, x) / pi`` phase results with a tolerance of 2^-15. It reports pass when all results are within the tolerance; otherwise, it reports fail.
