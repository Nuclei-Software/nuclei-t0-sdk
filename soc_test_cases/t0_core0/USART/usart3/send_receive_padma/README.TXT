/*!
    \file  README.TXT
    \brief description of the USART PA-DMA test
    \version 2022-5-19, V1.0.0
*/
    Function description:
    Configure USART3 TX and USART4 RX for PA-DMA transfer. USART3 transmits data
    through its TX DMA channel and USART4 receives it through its RX DMA channel.

    Test result:
    The received data is compared with the transmitted data. Matching data
    reports pass; otherwise, the test reports fail.
