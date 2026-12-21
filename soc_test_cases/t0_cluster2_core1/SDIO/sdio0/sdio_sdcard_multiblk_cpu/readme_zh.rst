.. _ctest_t0_cluster2_core1_sdio_sdio0_sdio_sdcard_multiblk_cpu_zh:

sdio_sdcard_multiblk_cpu
========================

功能描述
--------------------

SDIO0 初始化 SDCard，以 4 线总线宽度在 CPU（轮询）模式下向连续扇区写入 12 个数据块（12 x 512 字节）的 pattern data，然后将其读回并比较数据。该测试用于验证 SDIO 的多块传输能力。

测试结果
-----------

如果读回的数据与写入的数据相等，终端将打印 "sdio read write multi-block successfully with 4 line cpu mode"，否则打印失败信息。

IO 连接信息
-------------------------

.. code-block:: text

    连接 SDIO0_SDCLK      到 SDCard_CLK
    连接 SDIO0_SDCMD      到 SDCard_CMD
    连接 SDIO0_SDDATA0    到 SDCard_DAT0
    连接 SDIO0_SDDATA1    到 SDCard_DAT1
    连接 SDIO0_SDDATA2    到 SDCard_DAT2
    连接 SDIO0_SDDATA3    到 SDCard_DAT3
