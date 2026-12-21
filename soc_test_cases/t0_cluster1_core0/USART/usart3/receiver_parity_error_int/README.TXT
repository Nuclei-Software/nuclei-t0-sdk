/*!
    \file  README.TXT
    \brief description of the USART parity-error interrupt test
    \version 2022-5-17, V1.0.1
*/
    Function description:
    Configure USART3 with even parity and USART4 with odd parity. USART3 sends
    ten bytes, causing USART4 parity-error interrupts.

    Test result:
    The test reports pass after the USART4 parity-error interrupt handler has
    executed ten times and disabled the interrupt. Otherwise, it continues
    waiting.
