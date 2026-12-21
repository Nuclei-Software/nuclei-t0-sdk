/*!
    \file  README.TXT
    \brief description of the USART multiprocessor test
    \version 2022-5-18, V1.0.1
*/
    Function description:
    Configure USART3 and USART4 for 9-bit multiprocessor communication. USART4
    uses address-mark wakeup with 7-bit address 0x02. USART3 sends ten 9-bit
    values beginning with the address frame 0x102.

    Test result:
    The current test reports pass when the first three received values are
    0x102, 0x11, and 0x22; otherwise, it reports fail.
