    
/*!
    \file  README.TXT
    \brief description of the USART ctest
    \version 2022-5-16, V1.0.1
*/
    Function description:
    This demo show USART3 with USART4 in hardware flow control mode.
    When CTSE=1, the status bit (CTS_RISE_FLAG and CTS_FALL_FLAG) is automatically set by hardware as soon
    as the CTS input toggles. It indicates when the receiver becomes ready or not ready for communication.

    Test result:
    If the data written to USART3 TX is same to data read form USART4 RX,
    and the data written to USART4 TX is same to data read form USART3 RX print "pass", if not, 
    print "fail".
    
    IO Connection information:
    connect USART3 TX to USART4 RX 
    connect USART3 RX to USART4 TX 
    connect USART3 CTS to USART4 RTS 
    connect USART3 RTS to USART4 CTS 