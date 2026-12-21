.. _ctest_t0_cluster2_core1_usart_usart3_send_receive_padma_continuous:

send_receive_padma_continuous
=============================

Function description: Configure USART3 TX and USART4 RX for continuous PA-DMA operation. The test waits until both TX and RX DMA completion interrupts have occurred at least three times, then stops continuous operation.

Test result: The received data is compared once with the transmitted data. Matching data reports pass; otherwise, the test reports fail.
