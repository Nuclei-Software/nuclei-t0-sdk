.. _ctest_t0_cluster2_core1_usart_usart3_send_receive_padma_all:

send_receive_padma_all
======================

Function description: Configure USART3 and USART4 TX and RX paths for bidirectional PA-DMA transfers. Data is transferred from USART3 TX to USART4 RX and from USART4 TX to USART3 RX.

Test result: The test reports pass only when both received buffers match their corresponding transmitted buffers; otherwise, it reports fail.
