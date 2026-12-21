.. _ctest_t0_cluster1_core1_usart_usart3_smartcard_transmitter_receiver_zh:

smartcard_transmitter_receiver
==============================

.. code-block:: text

    功能描述：
    将 USART3 和 USART4 配置为智能卡模式。在仿真环境下波特率为 115200，否则为 9600。
    两个接口均使用 8 个数据位、校验位和 1.5 个停止位。每侧通过轮询方式发送和
    接收十个字节。

测试结果：仅当两个接收缓冲区分别与对向发送的数据匹配时，测试报告 pass；否则报告 fail。
