/*!
    \file  README.TXT
    \brief description of the USART ctest
    \version 2022-5-14, V1.0.1
*/
    Function description:
    This demo show USART3 with USART4 in Half-Duplex mode.
    
    Test result:
    If the data written to USART3 TX is same to data read form USART4 RX,
    and the data written to USART4 TX is same to data read form USART3 RX, 
    print "pass", if not, print "fail".
    
    note:
    The USART can be configured to follow a single-wire half-duplex protocol. In single-wire half-duplex mode, the TX
    and RX pins are connected internally. The selection between half and full-duplex communication is made with a control
    bit HDSEL in USART_SETUP.

    IO Connection information:
    connect USART3_Tx to USART4_Tx
