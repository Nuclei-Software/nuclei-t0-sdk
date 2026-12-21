.. _ctest_t0_cluster2_core0_spi_qspi_xip1_spi_xip_psram_zh:

spi_xip_psram
=============

:日期: 2026-11-10

功能描述
--------------------

.. code-block:: text

    该示例用于测试 QSPI_XIP1 上的 APS12808L-OBMx（Xccela 八线 DDR）
    PSRAM，包含两种访问模式：
    1. XIP 模式   - 通过直接映射窗口进行模式寄存器以及阵列的读写
                   （引擎帧：0x00 读 / 0x80 写，0x40 / 0xC0 寄存器，
                   八线 DDR）。
    2. FIFO 模式  - 寄存器 ID 检查，通过 PSRAM 组件驱动进行 32B 和
                   256B 的写入/读取比较
                   （Components/PSRAM，SCK 速度需足够快以满足 tCEM）。

测试结果
-----------

测试结果通过 USART 打印输出 PASS/FAIL/TODO。

IO 连接信息
-------------------------

.. code-block:: text

    将 QSPI_XIP1SCK 连接到 psram SCK。
    将 QSPI_XIP1CS 连接到 psram CS。
    将 QSPI_XIP1DQS 连接到 psram DQS。
    将 QSPI_XIP1DQ0 连接到 psram DQ0。
    将 QSPI_XIP1DQ1 连接到 psram DQ1。
    将 QSPI_XIP1DQ2 连接到 psram DQ2。
    将 QSPI_XIP1DQ3 连接到 psram DQ3。
    将 QSPI_XIP1DQ4 连接到 psram DQ4。
    将 QSPI_XIP1DQ5 连接到 psram DQ5。
    将 QSPI_XIP1DQ6 连接到 psram DQ6。
    将 QSPI_XIP1DQ7 连接到 psram DQ7。
