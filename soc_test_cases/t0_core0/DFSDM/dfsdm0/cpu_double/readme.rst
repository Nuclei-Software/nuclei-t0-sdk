.. _ctest_t0_core0_dfsdm_dfsdm0_cpu_double:

cpu_double
==========

Function description
--------------------

This test configures DFSDM0 for dual-channel PDM to PCM conversion using CPU data injection with ``DATPACK_DUAL`` data packing. In dual mode, a single 32-bit write to the DATAINR register contains PDM data for two channels simultaneously: bit[15:0] is the left channel PDM data and bit[31:16] is the right channel PDM data. Filter0 uses Channel1 with standard packing and Filter1 uses Channel0 with dual packing. Both filters use sinc order 3 (FORD=2), oversampling 64 (FOSR=64), and right bit shift 0. The left filter uses software trigger and the right filter uses synchronous trigger, both with CPU/DMA as the data source.

Test result
-----------

400 32-bit words are written, each containing both left and right PDM data in parallel packing. DMA transfers the filtered results to ``LeftRecBuff`` and ``RightRecBuff`` with a buffer size of 5 samples per channel. The left and right outputs are interleaved into ``PlayBuff`` and compared with ``DFSDM0_buffer_Ref[10]``. The test reports pass when all results match; otherwise, it reports fail.
