.. _ctest_t0_cluster2_core1_hs_sdio_hs_sdio0_sdio_emmc_cpu_ddr_8bit_zh:

sdio_emmc_cpu_ddr_8bit
======================

功能描述
--------------------

HS_SDIO0 以 8 线宽度的 DDR 总线模式初始化 eMMC，在 CPU（轮询）模式下写入一个 512 字节块的 pattern data，然后将其读回并比较数据。该测试用于验证双倍数据速率传输路径。

测试结果
-----------

如果读回的数据与写入的数据相等，终端将打印 "hs_sdio read write successfully with 8 line ddr cpu mode"，否则打印失败信息。

IO 连接信息
-------------------------

.. code-block:: text

    连接 SDIO0_SDCLK      到 EMMC_CLK
    连接 SDIO0_SDCMD      到 EMMC_CMD
    连接 SDIO0_SDDATA0    到 EMMC_DAT0
    连接 SDIO0_SDDATA1    到 EMMC_DAT1
    连接 SDIO0_SDDATA2    到 EMMC_DAT2
    连接 SDIO0_SDDATA3    到 EMMC_DAT3
    连接 SDIO0_SDDATA4    到 EMMC_DAT4
    连接 SDIO0_SDDATA5    到 EMMC_DAT5
    连接 SDIO0_SDDATA6    到 EMMC_DAT6
    连接 SDIO0_SDDATA7    到 EMMC_DAT7
