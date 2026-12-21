.. _ctest_t0_core0_sai_sai0_sai0a_master_tx_dma_sai0b_slave_rx_dma_left:

sai0a_master_tx_dma_sai0b_slave_rx_dma_left
===========================================

Function description
--------------------

This test configures SAI0 SAI2 A as master TX and SAI1 B as slave RX in left-justified format. Frame synchronization is active high with no first-bit offset. Both blocks use 8-bit data and two slots per frame. TX and RX use 8-bit normal PA-DMA transfers for 32-byte buffers, and the RX completion interrupt releases the main loop.

Test result
-----------

The receive buffer is aligned from the first ``0x12`` value and compared with the corresponding transmit data. Matching data reports pass; otherwise, the test reports fail.
