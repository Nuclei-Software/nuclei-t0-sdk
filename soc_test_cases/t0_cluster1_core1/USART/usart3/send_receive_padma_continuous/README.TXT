/*!
    \file  README.TXT
    \brief description of the continuous USART PA-DMA test
    \version 2022-5-19, V1.0.0
*/
    Function description:
    Configure USART3 TX and USART4 RX for continuous PA-DMA operation. The test
    waits until both TX and RX DMA completion interrupts have occurred at least
    three times, then stops continuous operation.

    Test result:
    The received data is compared once with the transmitted data. Matching data
    reports pass; otherwise, the test reports fail.
