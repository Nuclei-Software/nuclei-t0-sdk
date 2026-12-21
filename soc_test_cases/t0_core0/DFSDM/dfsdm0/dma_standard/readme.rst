.. _ctest_t0_core0_dfsdm_dfsdm0_dma_standard:

dma_standard
============

Function description
--------------------

This test configures DFSDM0 for single-channel PDM to PCM conversion using M2M DMA to feed the PDM data. PDM data is transferred from memory to the DFSDM channel data input register via UDMA in memory-to-memory mode on ACC_UDMA0_M2M_CH0, and the filtered PCM output is transferred to memory via peripheral-to-memory DMA. The filter uses sinc order 5 (FORD=4), oversampling 32 (FOSR=32), and right bit shift 12, with standard data packing, software trigger, and CPU/DMA as the data source.

Test result
-----------

The current code configures a 3200-byte M2M transfer with 32-bit source and destination widths from a ``uint16_t[800]`` source array. The filtered results are transferred to ``LeftRecBuff`` with a buffer size of 10 samples and compared with ``DFSDM0_buffer_Ref[10]`` after right-shifting by 8 bits. The M2M width and length do not match the source array size; this test records the current configuration without inferring the intended sample count. The test reports pass when all results match; otherwise, it reports fail.
