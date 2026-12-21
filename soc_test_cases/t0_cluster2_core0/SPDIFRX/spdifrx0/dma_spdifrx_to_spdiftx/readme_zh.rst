.. _ctest_t0_cluster2_core0_spdifrx_spdifrx0_dma_spdifrx_to_spdiftx_zh:

dma_spdifrx_to_spdiftx
======================

功能描述
--------------------

该示例展示 SPDIFRX0 接收到的 SPDIF 数据被转发到 SAI0 A，再由 SAI0 A 作为 SPDIF 重新发送。SPDIFRX0 输入与 SAI0 A SD0 输出通过外部回环连接，参见 IO 连接信息。系统时钟为 98.304MHz（main.simargs 中 SYS_CLK_PERIOD=10.17ns）。

SPDIFRX0 工作在立体声模式（RXSTEO），采用 LSB 数据格式，奇偶校验及奇偶校验时间错误均被屏蔽，NBTR=3，并使能“wait for activity”，其数据寄存器（FMT0_DR）由 UDMA PA2M 通道（SPDIFRX0_SPDIFRX_DAT_DMA）以连续模式传输：100 个字（400 字节）至 g_spdifrx0_receive_buffer[200]。SPDIFRX0 接口时钟分频为 2。在 SPDIFRX0 同步完成（SR.SYNCD）后，SPDIFRX_CR.SPDIFRXEN 从 SYNC 切换为 ENABLE。

在 UDMA 半传输中断（PA2M_HTRANS）中，启动第二个 PA2M 通道（SAI0_SAI_0_A_TX_DMA），以连续模式将 100 个字从 g_spdifrx0_receive_buffer 复制到 SAI0 A 发送 FIFO，使 SAI0 A 持续发送接收到的数据。SAI0 A 配置为使用 SPDIF 协议的主机发送（内同步、立体声、LSB 优先、帧长 32 位且 FS 有效宽度 16 位、32 位时隙、24 位数据、无 MCLK 输出、MCKDIV=32）。SAI0 B 配置为 free protocol 的从机接收（帧长 64 位且 FS 有效宽度 32 位、MSB 优先、MCLK 分频 4），在本示例中不用作数据通路。SAI0 S0 接口时钟分频为 0。

测试结果
-----------

本示例不打印 "pass"/"fail"，结果通过波形检查：SAI0 A 的 SPDIF 输出（回环至 SPDIFRX0）必须与接收到的 SPDIF 输入数据一致。

IO 连接信息
-------------------------

.. code-block:: text

    将 SAI0_A_SD0（P0_02，iomux SAI0_SAI0_A_SD0，输出）连接到 SPDIFRX0 数据输入
    （P0_03，iomux SPDIFRX0_SPDIFRX_IN1，SPDIFRX_CR.INSEL = SPDIFRX_IN0，输入）。
    仿真使用的回环为 "sai0_spdifrx0_connect"
    （main.simargs 中的 TEST_LOOPBACK）。
