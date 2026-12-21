/*!
    \file  README.TXT
    \brief description of the USART receiver-idle interrupt test
    \version 2022-5-17, V1.0.1
*/
    Function description:
    Configure USART4 for receiver-idle interrupts. USART3 sends one byte, 0xA5.

    Test result:
    The test reports pass after the USART4 idle interrupt handler has executed
    twice and disabled the interrupt. Otherwise, it continues waiting.
