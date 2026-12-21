.. _ctest_t0_cluster2_core1_hs_sdio_hs_sdio0_sdio_emmc_dlyb_zh:

sdio_emmc_dlyb
==============

功能描述
--------------------

本示例首先选择 HS_SDIO0 的 DLYB 时钟源（DLYB_SDIO 宏选择输出时钟，否则选择输入时钟），然后以 8 线 CPU（轮询）模式向 EMMC 写入一个 512 字节块的 pattern data，将其读回并比较数据。该测试用于验证插入延迟链时 eMMC 的数据路径。

.. code-block:: text

    注意：
    1.1 线和 4 线的测试部分目前在代码中已被禁用。

测试结果
-----------

如果读回的数据与写入的数据相等，终端将打印 "hs_sdio read write successfully with 8 line cpu mode"，否则打印失败信息。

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
