.. _ctest_t0_cluster2_core0_usart_usart3_autobaudrate_zh:

autobaudrate
============

功能描述：USART4 以 115200 波特率发送以 0x55 开头的训练数据。USART3 使用 0x55 自动波特率模式测量输入的波特率。

测试结果：当测得的波特率与 115200 的偏差小于 5% 时，测试报告 pass；否则报告 fail。
