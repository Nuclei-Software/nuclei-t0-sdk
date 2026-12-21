.. _ctest_t0_cluster1_core0_spdifrx_spdifrx0_autotest_zh:

autotest
========

功能描述
--------------------

该示例展示 SAI0 子块 A 作为 SPDIF 发送器、SPDIFRX0 作为接收器工作。SAI0 A 与 SPDIFRX0 通过外部回环连接，参见 IO 连接信息。系统时钟为 98.304MHz（main.simargs 中 SYS_CLK_PERIOD=10.17ns）。

SAI0 A 配置为使用 SPDIF 协议的主机发送（异步、单声道模式、LSB 优先、帧长 32 位且 FS 有效宽度 16 位、32 位时隙、24 位数据、无 MCLK 输出、MCKDIV=32），SAI0 S0 接口时钟分频为 0，SPDIFRX0 接口时钟分频为 2。在 FIFO 填充水平（INT_STATUS[10:8]）未超过 3/4（0~3）时，CPU 持续将模式 0x01~0x08,0x08~0x02（15 个字）写入 SAI0 A 发送 FIFO。

SPDIFRX0 工作在立体声模式（RXSTEO），采用 LSB 数据格式（DRFMT=LSB），通道状态取自通道 B（CHSEL），NBTR=3，并使能“wait for activity”。其数据寄存器（FMT0_DR）由 UDMA PA2M 通道（SPDIFRX0_SPDIFRX_DAT_DMA）以普通模式传输：200 个字（800 字节）至地址 0xF8800000+0x10000-0x200 处的 ACC SRAM 缓冲区。当传输完成中断（FTRANS）置起时，将这 200 个字复制到 g_spdifrx0_receive_buffer，然后搜索数据对 0x01,0x02。将该数据对之后的 15 个字（与 0x0FFFFFFF 掩码后）与 SAI0 A 发送的模式进行比较。

测试结果
-----------

如果 SPDIFRX0 接收到的 15 个字与 SAI0 A 发送的 15 个字相等，则打印 "pass"，否则打印 "fail"。

IO 连接信息
-------------------------

.. code-block:: text

    将 SAI0_A_SD0（P0_05，iomux SAI0_SAI0_A_SD0，输出）连接到 SPDIFRX0 数据输入
    （P0_04，iomux SPDIFRX0_SPDIFRX_IN1，SPDIFRX_CR.INSEL = SPDIFRX_IN0，输入）。
    仿真使用的回环为 "sai0_spdifrx0_connect"
    （main.simargs 中的 TEST_LOOPBACK）。
