/*!
    \file  README.TXT
    \brief description of the USART ctest
    \version 2022-5-18, V1.0.1
*/
    Function description:
    Connect two groups of USARTs according to the connection mode,Configure 
    wordlength to 9 bits, send data through USART3_TX, USART4_RX 
    receives data and stores it in USART4_buffer.Similarly, USART4_TX 
    sends data, USART3_RX receives data and stores it in USART3_buffer.
    
    Test result:
    If the data written to USART3 TX is same to data read form USART4 RX,
    and the data written to USART4 TX is same to data read form USART3 RX, 
    print "pass", if not, print "fail".

    IO Connection information:
    connect USART3 TX to USART4 RX 
    connect USART3 RX to USART4 TX 