.. _design_components_psram:

PSRAM
=====

``Components/PSRAM`` 提供 **APM APS12808L-OBMx Xccela Octal DDR PSRAM**
（128 Mb）驱动（``psram.c``、``psram.h``），依据 APM Octal PSRAM 数据手册
Rev 3.4。该驱动使用 SoC QSPI_XIP 控制器的 FIFO 模式，并暴露 FIFO 模式 API。
``build.mk`` 将该组件目录添加到 ``C_SRCDIRS`` 和 ``INCDIRS``。

``psram.h`` 中的关键命令和寄存器定义：

* 命令：``PSRAM_CMD_READ`` （0x00）、``PSRAM_CMD_WRITE`` （0x80）、
  ``PSRAM_CMD_REG_READ`` （0x40）、``PSRAM_CMD_REG_WRITE`` （0xC0）、
  ``PSRAM_CMD_GLOBAL_RESET`` （0xF0）。
* 模式寄存器：``PSRAM_MR0`` .. ``PSRAM_MR8``；厂商 ID ``PSRAM_VENDOR_ID_APM``
  （0x0D），容量 ``PSRAM_DENSITY_128MB`` （0x05）。
* Burst 设置：``PSRAM_MR8_HYBRID_WRAP32`` （0x05）、
  ``PSRAM_MR8_WRAP_1K`` （0x03）。
* 时序/分段常量：``PSRAM_READ_DUMMY_CLK`` （4）、
  ``PSRAM_WRITE_DUMMY_CLK`` （4）、``PSRAM_BURST_SEG`` （32）、
  ``PSRAM_RX_TIMEOUT`` （10000000）。

API：

* ``void psram_init(QSPI_XIP_TypeDef *QSPIx)`` — 将 QSPI_XIP 控制器初始化
  为 FIFO 模式访问（SCK = PCLK/4，octol 协议，使能 DQS）。
* ``void psram_reset(QSPI_XIP_TypeDef *QSPIx)`` — 全局复位 F0h，恢复默认
  寄存器值。
* ``uint8_t psram_reg_read(QSPI_XIP_TypeDef *QSPIx, uint8_t ma)``
* ``uint32_t psram_reg_read_raw(QSPI_XIP_TypeDef *QSPIx, uint8_t ma)``
* ``void psram_reg_write(QSPI_XIP_TypeDef *QSPIx, uint8_t ma, uint8_t val)``
* ``void psram_write(QSPI_XIP_TypeDef *QSPIx, uint32_t addr, const uint8_t *buf, uint32_t len)``
  — ``addr`` 必须为 4 的倍数，``len`` 必须为 ``PSRAM_BURST_SEG`` （32 字节）
  的倍数；每个 32 字节分段对应一次 CS 拉低事务。
* ``void psram_read(QSPI_XIP_TypeDef *QSPIx, uint32_t addr, uint8_t *buf, uint32_t len)``
  — 对齐和长度要求同上。
* ``int psram_check_id(QSPI_XIP_TypeDef *QSPIx)`` — 检查 MR1 厂商 APM 和
  MR2 容量 128 Mb；通过返回 0，失败返回 -1。

头文件中记录了协议细节：INST 为 SDR（1 个时钟），CA 和数据为 DDR，默认
LC/WL = 5（4 个 dummy 时钟），寄存器读取返回 16 位数据对，FIFO TX/RX 字为
对称小端格式（不做字节交换），RX 线上的第一个字节落在 bits[7:0]，CA 字段将
MA 或 A[23:16] 放在 bits[31:24]。

.. note::

   ``Components/PSRAM/README.md`` 中还描述了名为 ``psram_xip_init``、
   ``psram_xip_set_write``、``psram_xip_set_read`` 和 ``psram_xip_enable``
   的 XIP 引擎辅助 API。这些函数在当前 ``psram.h`` 中未声明，在 ``psram.c``
   中也未定义；该组件目前仅提供上述 FIFO 模式 API。参考测试用例在其测试代码
   中直接访问 XIP 窗口。

参考测试用例：
``soc_test_cases/t0_core0/SPI/qspi_xip1/spi_xip_psram`` 和
``spi_xip_psram_wr`` （``MIDDLEWARE := PSRAM``）。
