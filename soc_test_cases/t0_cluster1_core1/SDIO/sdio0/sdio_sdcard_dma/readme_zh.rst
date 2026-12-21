.. _ctest_t0_cluster1_core1_sdio_sdio0_sdio_sdcard_dma_zh:

sdio_sdcard_dma
===============

功能描述
--------------------

SDIO0 初始化 SDCard 并使能 RX/TX FIFO 阈值中断，在 DMA 模式下写入一个 512 字节块的 pattern data，然后将其读回并比较数据。该测试依次以 1 线和 4 线总线宽度运行。

测试结果
-----------

如果读回的数据与写入的数据相等，终端将打印 "sdio read write successfully with 1/4 line dma mode"，否则打印失败信息。

IO 连接信息
-------------------------

.. code-block:: text

    连接 SDIO0_SDCLK      到 SDCard_CLK
    连接 SDIO0_SDCMD      到 SDCard_CMD
    连接 SDIO0_SDDATA0    到 SDCard_DAT0
    连接 SDIO0_SDDATA1    到 SDCard_DAT1
    连接 SDIO0_SDDATA2    到 SDCard_DAT2
    连接 SDIO0_SDDATA3    到 SDCard_DAT3
