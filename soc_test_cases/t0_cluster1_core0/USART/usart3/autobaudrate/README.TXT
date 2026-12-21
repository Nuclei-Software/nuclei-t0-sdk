/*!
    \file  README.TXT
    \brief description of the USART automatic-baudrate test
    \version 2022-5-18, V1.0.1
*/
    Function description:
    USART4 transmits training data beginning with 0x55 at 115200 baud. USART3
    uses the 0x55 automatic-baudrate mode to measure the incoming baudrate.

    Test result:
    The test reports pass when the measured baudrate differs from 115200 by less
    than 5 percent; otherwise, it reports fail.
