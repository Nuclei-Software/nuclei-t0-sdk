.. _ctest_t0_cluster2_core1_usart_usart3_transmitter_receiver_int:

transmitter_receiver_int
========================

Function description: Configure USART3 and USART4 TX watermark depth to 1 and RX watermark depth to 0. TX interrupts feed the transmit FIFOs and RX interrupts collect eight bytes in each direction.

Test result: The test reports pass only when both received buffers match the data sent in the opposite direction; otherwise, it reports fail.
