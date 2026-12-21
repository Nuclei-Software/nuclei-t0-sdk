.. _ctest_t0_core0_flt_macc_flt_macc0_iir_test:

IIR_TEST
========

Function description
--------------------

This test configures FLT_MACC0 in IIR mode with seven feed-forward coefficients and six feedback coefficients. The configured parameters are ``P = 7``, ``Q = 6``, and ``R = 0``. Output clipping is controlled by the ``CLIP_ENABLED`` build option.

The test provides 121 Q1.15 input values and preloads six zero output-history values. It requests 169 results. Input access is configured for interrupts and output access for polling; the interrupt handler checks both read and write interrupt sources.

Test result
-----------

The current test compares the first 116 calculated results with the reference array. Any mismatch reports fail; otherwise, the test reports pass. Initialization errors are printed but do not stop execution, and the completion wait has no timeout.
