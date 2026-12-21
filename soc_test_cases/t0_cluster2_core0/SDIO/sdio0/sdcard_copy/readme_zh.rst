.. _ctest_t0_cluster2_core0_sdio_sdio0_sdcard_copy_zh:

sdcard_copy
===========

功能描述
--------------------

本示例演示通过 SDIO0 对 SDCard 进行 FatFs 层面的操作：挂载卡（若挂载失败则对其进行格式化），创建带测试数据的文件 hello.txt，然后将其复制为 hello_cp.txt，全程使用 4 线 DMA 模式。

.. code-block:: text

    注意：
    1.需要预先准备一个 FAT32 格式的 SDCard。
    2.源文件 hello.txt 由本示例自行创建。

测试结果
-----------

如果终端打印出预期的信息，并且文件被成功复制为 hello_cp.txt，则认为执行成功，否则失败。

IO 连接信息
-------------------------

.. code-block:: text

    连接 SDIO0_SDCLK      到 SDCard_CLK
    连接 SDIO0_SDCMD      到 SDCard_CMD
    连接 SDIO0_SDDATA0    到 SDCard_DAT0
    连接 SDIO0_SDDATA1    到 SDCard_DAT1
    连接 SDIO0_SDDATA2    到 SDCard_DAT2
    连接 SDIO0_SDDATA3    到 SDCard_DAT3
