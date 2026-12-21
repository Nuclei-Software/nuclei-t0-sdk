# CORDIC0 Hyperbolic Cosine Test

## Function

This test configures CORDIC0 for the hyperbolic cosine function with 24
iterations, scale 1, one input word, and two output words per calculation.

## Test Result

The test validates `exp(2 * x)` against `2 * (cosh(x) + sinh(x))` with a
tolerance of `1e-5`. It reports pass when all results are within the tolerance;
otherwise, it reports fail.
