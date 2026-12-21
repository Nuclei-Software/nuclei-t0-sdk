.. _ctest_t0_cluster1_core0_spdifrx_spdifrx0_dma_spdifrx_to_i2s_zh:

dma_spdifrx_to_i2s
==================

功能描述
--------------------

该示例展示 SPDIFRX0 接收到的 SPDIF 数据被转发到 SAI0 B，由 SAI0 B 以 I2S 格式输出到 AK4619 codec。系统时钟为 98.304MHz（main.simargs 中 SYS_CLK_PERIOD=10.17ns）。

SPDIFRX0 工作在立体声模式（RXSTEO），采用 LSB 数据格式，奇偶校验及奇偶校验时间错误均被屏蔽，NBTR=3，并使能“wait for activity”。其数据寄存器（FMT0_DR）由 UDMA PA2M 通道（SPDIFRX0_SPDIFRX_DAT_DMA）以连续模式传输：100 个字（400 字节）至 g_spdifrx0_receive_buffer[200]。SPDIFRX0 接口时钟分频为 2。在 SPDIFRX0 同步完成（SR.SYNCD）后，SPDIFRX_CR.SPDIFRXEN 从 SYNC 切换为 ENABLE。

在 UDMA 半传输中断（PA2M_HTRANS）中，启动第二个 PA2M 通道（SAI0_SAI_0_B_TX_DMA），以连续模式将 100 个字从 g_spdifrx0_receive_buffer 复制到 SAI0 B 发送 FIFO。SAI0 B 配置为 free protocol 用作 I2S 的从机发送（立体声、MSB 优先、帧长 64 位且 FS 有效宽度 32 位、32 位时隙、24 位数据、MCLK 分频 4），并将 SAI0 B SD0 驱动到 codec。SAI0 A 配置为主机接收（free protocol 用作 I2S，帧长 64 位且 FS 有效宽度 32 位、MCLK 分频 4、使能 SYNCOUT）：它为 codec 生成 MCLK/SCK/FS，在 SAI0 A SD0 上接收 codec 数据，并提供 SAI0 B 的同步源（SYNCIN_1）。SAI0 S0 接口时钟分频为 3。I2C2 SCL/SDA pad 复用为 AK4619 codec 控制接口（codec_ak4619.c），但 main() 未初始化 I2C2，也未调用 ak4619_init()，因此 codec 配置需在本示例之外完成。

测试结果
-----------

本示例不打印 "pass"/"fail"，结果通过波形检查：SAI0 B 输出的 I2S 数据必须承载 SPDIFRX0 接收到的 SPDIF 数据。

IO 连接信息
-------------------------

.. code-block:: text

    将 SPDIF 源连接到 SPDIFRX0 数据输入
    （P0_03，iomux SPDIFRX0_SPDIFRX_IN1，SPDIFRX_CR.INSEL = SPDIFRX_IN0，输入）。
 将 SAI0_A_MCLK（P0_18）、SAI0_A_SCK（P0_17）、SAI0_A_FS（P0_16）连接到 codec
 MCLK/BICK/LRCK，SAI0_A_SD0（P0_12，输入）连接到 codec SDTO，
 SAI0_B_SD0（P0_34，输出）连接到 codec SDTI。
 I2C2_SCL（P0_78）和 I2C2_SDA（P0_79）复用为 codec 控制接口。
    main.simargs 中声明的回环为 "sai0_spdifrx0_connect"（TEST_LOOPBACK）。
