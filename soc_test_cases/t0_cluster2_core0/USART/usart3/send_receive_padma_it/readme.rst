.. _ctest_t0_cluster2_core0_usart_usart3_send_receive_padma_it:

send_receive_padma_it
=====================

Function description: Configure USART3 TX and USART4 RX for 32-bit PA-DMA operation. The DMA transfer length is 40 bytes, and the main loop waits for the RX DMA completion interrupt.

Test result: After RX completion, the current code compares the first 10 bytes of the received and transmitted buffers. Matching data reports pass; otherwise, the test reports fail.
