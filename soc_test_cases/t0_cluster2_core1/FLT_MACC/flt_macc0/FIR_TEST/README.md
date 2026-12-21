# FLT_MACC0 FIR Test

## Function

This test configures FLT_MACC0 in FIR mode with five feed-forward coefficients
`{2212, 8848, 13272, 8848, 2212}` and no feedback coefficients. The configured
parameters are `P = 5`, `Q = 0`, and `R = 1`. Output clipping is controlled by
the `CLIP_ENABLED` build option.

The test loads 100 Q1.15 input values into the X1 buffer. Input access uses
polling, while output access uses interrupts. The interrupt handler reads 96
results from `RDATA`, resets FLT_MACC0 after the final result, and releases the
main loop.

## Test Result

All 96 calculated results are compared with the reference array. Any mismatch
reports fail; otherwise, the test reports pass. Initialization errors are
printed but do not stop execution, and the interrupt wait has no timeout.
