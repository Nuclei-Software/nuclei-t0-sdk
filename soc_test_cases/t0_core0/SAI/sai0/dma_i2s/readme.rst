.. _ctest_t0_core0_sai_sai0_dma_i2s:

dma_i2s
=======

Function description
--------------------

This test configures SAI0 S0 A as master RX and S0 B as slave TX. Both blocks use free protocol with I2S-style stereo framing, 32-bit data, 32-bit slots, and two slots per frame. The AK4619 codec is initialized before transfer.

S0 A RX and S0 B TX use 32-bit continuous PA-DMA buffers containing 4096 words (16384 bytes). The S0 A RX half-transfer interrupt starts the S0 B TX path.

Test result
-----------

The program runs continuously. It does not compare the transferred data and does not call the simulation pass or fail functions.
