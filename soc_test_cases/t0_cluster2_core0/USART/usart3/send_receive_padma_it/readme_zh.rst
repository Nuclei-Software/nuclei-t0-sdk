.. _ctest_t0_cluster2_core0_usart_usart3_send_receive_padma_it_zh:

send_receive_padma_it
=====================

功能描述：将 USART3 TX 和 USART4 RX 配置为 32 位 PA-DMA 操作。DMA 传输长度为 40 字节，主循环等待 RX DMA 完成中断。

测试结果：RX 完成后，当前代码比较接收缓冲区与发送缓冲区的前 10 个字节。若数据匹配则报告 pass；否则测试报告 fail。
