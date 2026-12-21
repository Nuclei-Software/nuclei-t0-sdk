.. _ctest_t0_cluster2_core0_cordic_cordic0_arctnh:

arctnh
======

Function description
--------------------

This test configures CORDIC0 for the hyperbolic arctangent function with 12 iterations, scale 1, one Q1.31 input word, and one Q1.31 output word per calculation. The input is scaled as ``x / 2``, and the output represents ``atanh(x) / 2``.

Test result
-----------

The test checks 15 results with a tolerance of 2^-10. It reports pass when all results are within the tolerance; otherwise, it reports fail.
