# CORDIC0 Cosine Read-One Test

## Function

This test configures CORDIC0 for the cosine function with scale 0, two Q1.31
input words, and one output word per calculation. It performs 64 calculations
and reads one result at a time.

## Test Result

Each result is compared with its reference using a threshold of `0x1800`.
Mismatches are printed, but the current implementation still reports pass and
has no active mismatch-based fail path.
