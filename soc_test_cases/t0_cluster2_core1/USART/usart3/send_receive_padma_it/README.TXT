/*!
    \file  README.TXT
    \brief description of the USART PA-DMA interrupt test
    \version 2022-5-19, V1.0.0
*/
    Function description:
    Configure USART3 TX and USART4 RX for 32-bit PA-DMA operation. The DMA
    transfer length is 40 bytes, and the main loop waits for the RX DMA
    completion interrupt.

    Test result:
    After RX completion, the current code compares the first 10 bytes of the
    received and transmitted buffers. Matching data reports pass; otherwise, the
    test reports fail.
