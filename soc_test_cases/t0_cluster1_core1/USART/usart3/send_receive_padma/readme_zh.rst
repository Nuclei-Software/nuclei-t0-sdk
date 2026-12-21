.. _ctest_t0_cluster1_core1_usart_usart3_send_receive_padma_zh:

send_receive_padma
==================

功能描述：将 USART3 TX 和 USART4 RX 配置为 PA-DMA 传输。USART3 通过其 TX DMA 通道发送数据，USART4 通过其 RX DMA 通道接收数据。

测试结果：将接收数据与发送数据进行比较。若数据匹配则报告 pass；否则测试报告 fail。
