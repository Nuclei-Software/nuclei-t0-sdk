.. _ctest_t0_core0_dfsdm_dfsdm0_cpu_turn:

cpu_turn
========

Function description
--------------------

This test configures DFSDM0 for single-channel PDM to PCM conversion using CPU data injection with ``DATPACK_INTERLEAVED`` data packing. In interleaved mode, each 32-bit write to the DATAINR register contains two consecutive 16-bit PDM values from the same channel: bit[15:0] is sample N and bit[31:16] is sample N+1. Only the left channel (Filter0/Channel1) is active. The filter uses sinc order 3 (FORD=2), oversampling 64 (FOSR=64), and right bit shift 0, with software trigger and CPU/DMA as the data source.

Test result
-----------

400 interleaved PDM data words (two 16-bit consecutive samples per 32-bit word) are written to the DFSDM channel data input register. DMA transfers the filtered results to ``LeftRecBuff`` with a buffer size of 5 samples. The output is compared with ``DFSDM0_buffer_Ref[5]``. The test reports pass when all results match; otherwise, it reports fail.
