.. _ctest_t0_cluster2_core0_usart_usart3_receiver_parity_error_int:

receiver_parity_error_int
=========================

Function description: Configure USART3 with even parity and USART4 with odd parity. USART3 sends ten bytes, causing USART4 parity-error interrupts.

Test result: The test reports pass after the USART4 parity-error interrupt handler has executed ten times and disabled the interrupt. Otherwise, it continues waiting.
