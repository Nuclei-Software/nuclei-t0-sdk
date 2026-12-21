.. _ctest_t0_core0_dfsdm_dfsdm0_cpu_standard:

cpu_standard
============

Function description
--------------------

This test configures DFSDM0 for single-channel PDM to PCM conversion using CPU data injection with ``DATPACK_STANDARD`` data packing. In standard mode, each 32-bit write to the channel DATAINR register contains a single 16-bit PDM value at bit[15:0]. Only the left channel (Filter0/Channel1) is active. The filter uses sinc order 5 (FORD=4), oversampling 32 (FOSR=32), and right bit shift 12, with software trigger and CPU/DMA as the data source.

Test result
-----------

800 16-bit PDM values are written individually to the channel DATAINR register. DMA transfers the filtered results to ``LeftRecBuff`` with a buffer size of 10 samples. The output is compared with ``DFSDM0_buffer_Ref[10]`` after right-shifting by 8 bits. The test reports pass when all results match; otherwise, it reports fail.
