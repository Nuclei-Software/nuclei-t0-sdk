/*!
    \file  README.TXT
    \brief description of the USART LIN test
    \version 2022-5-14, V1.0.1
*/
    Function description:
    Configure USART3 and USART4 for LIN operation at 115200 baud, 8 data bits,
    no parity, and 2 stop bits. USART3 sends a break, 0x55 synchronization byte,
    protected identifier, eight data bytes, and checksum. USART4 parses the
    frame through receive interrupts.

    Test result:
    The test reports pass when the checksum and all eight received data bytes
    match the transmitted frame; otherwise, it reports fail.
