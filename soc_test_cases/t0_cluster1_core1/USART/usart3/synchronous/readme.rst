.. _ctest_t0_cluster1_core1_usart_usart3_synchronous:

synchronous
===========

Function description: Configure USART3 as a synchronous master and QSPI6 as a slave at 115200 baud with 8 data bits, no parity, and 1 stop bit. Polling transfers 11 bytes from USART3 TX to QSPI6 RX and 11 bytes from QSPI6 TX to USART3 RX.

Test result: The test reports pass only when both received buffers match the data sent in the opposite direction; otherwise, it reports fail.
