.. _ctest_t0_cluster1_core0_usart_usart3_send_receive_padma_all_zh:

send_receive_padma_all
======================

功能描述：将 USART3 和 USART4 的 TX 与 RX 通路配置为双向 PA-DMA 传输。数据从 USART3 TX 传输到 USART4 RX，并从 USART4 TX 传输到 USART3 RX。

测试结果：仅当两个接收缓冲区分别与其对应的发送缓冲区匹配时，测试报告 pass；否则报告 fail。
