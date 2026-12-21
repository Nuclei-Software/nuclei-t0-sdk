# CORDIC0 Natural Logarithm Test

## Function

This test configures CORDIC0 for the natural logarithm function with 24
iterations and scale 1. It sends `x / 2` as the input and interprets the output
as `ln(x) / 4`.

## Test Result

The test checks 46 inputs with a tolerance of 2^-18. It reports pass when all
results are within the tolerance; otherwise, it reports fail.
