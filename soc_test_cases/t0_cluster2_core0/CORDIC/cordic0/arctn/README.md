# CORDIC0 Arctangent Test

## Function

This test configures CORDIC0 for the arctangent function with 12 iterations,
scale 0, one Q1.31 input word, and one Q1.31 output word per calculation.

## Test Result

The test checks 15 results against `atan(x) / pi`. It reports pass when every
result is within a tolerance of 2^-11; otherwise, it reports fail.
