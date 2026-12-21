# CORDIC0 Square Root Test

## Function

This test configures CORDIC0 for the square-root function with 12 iterations,
scale 0, one Q1.31 input word, and one Q1.31 output word per calculation.

## Test Result

The test checks 15 results against Q1.31 square-root references using a
threshold of `0x1000`. It reports pass when every result is within the threshold;
otherwise, it reports fail.
