/*!
    \file  README.TXT
    \brief description of the USART auto ctest
    \version 2022-5-14, V1.0.1
*/
    Function description:
    This demo is cpu_send_cpu_receive,Use the same group of USART for testing,
    and configure and connect the RX and TX of this group.
    
    Test result:
    This demo show the USART3 in 9bit mode auto test.If the data written 
    to USART3 TX is same to data read form USART3 RX, print "pass", 
    if not, print "fail".

    IO Connection information:
    connect USART3 TX to USART3 RX.