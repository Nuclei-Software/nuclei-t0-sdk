.. _ctest_t0_cluster2_core1_usart_usart3_receiver_idle_int:

receiver_idle_int
=================

Function description: Configure USART4 for receiver-idle interrupts. USART3 sends one byte, 0xA5.

Test result: The test reports pass after the USART4 idle interrupt handler has executed twice and disabled the interrupt. Otherwise, it continues waiting.
