# CORDIC0 Hyperbolic Sine Test

## Function

This test configures CORDIC0 for the hyperbolic sine function with 24
iterations, scale 1, one input word, and two output words per calculation.

## Test Result

The test validates `exp(2 * x)` against `2 * (sinh(x) + cosh(x))` with a
tolerance of `1e-5`. It reports pass when all results are within the tolerance;
otherwise, it reports fail.
