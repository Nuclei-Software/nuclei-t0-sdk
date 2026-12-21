/*!
    \file  README.TXT
    \brief description of the USART ctest
    \version 2022-5-18, V1.0.1
*/
    Function description:
    This demo show USART3 with USART4 in normal mode transmitter.
    Configure USART_RXTX_Size is a value. When the transmitted data reaches this value, 
    the USART_RXTX_Size flag will be generated, and the received and transmitted data will 
    be compared at the same time.

    Test result:
    If the data written to USART3 TX is same to data read form USART4 RX,
    and the data written to USART4 TX is same to data read form USART3 RX, 
    print "pass", if not, print "fail".

    IO Connection information:
    connect USART3 TX to USART4 RX 
    connect USART3 RX to USART4 TX 
