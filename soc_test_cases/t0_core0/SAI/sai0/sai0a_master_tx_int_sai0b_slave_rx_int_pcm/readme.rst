.. _ctest_t0_core0_sai_sai0_sai0a_master_tx_int_sai0b_slave_rx_int_pcm:

sai0a_master_tx_int_sai0b_slave_rx_int_pcm
==========================================

Function description
--------------------

This test configures SAI0 SAI2 A as master TX and SAI1 B as slave RX in PCM format. Frame synchronization is one bit long, frame definition is disabled, and the first-bit offset is enabled. Both blocks use 8-bit data and two slots per frame with 16-byte buffers. Transmit data is loaded into the FIFO before start. SAI FIFO-frequency and overrun/underrun interrupts are enabled, and the receive ISR reads data byte by byte.

Test result
-----------

The receive buffer is aligned from the first ``0x12`` value and compared with the corresponding transmit data. Matching data reports pass; otherwise, the test reports fail.
