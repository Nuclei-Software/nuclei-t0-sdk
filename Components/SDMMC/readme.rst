.. _design_components_sdmmc:

SDMMC
=====

``Components/SDMMC`` 在 SoC SDIO 控制器和 SDIO 延迟模块（DLYB）之上提供
SD/MMC 卡协议层：``sdmmc.c`` / ``sdmmc.h`` 以及 ``dlyb.c`` / ``dlyb.h``。
底层 SDIO 控制器驱动（``t0_sdio.h``）位于 SoC 驱动目录树中，不在本组件内。
``build.mk`` 将该组件目录添加到 ``C_SRCDIRS`` 和 ``INCDIRS``。

卡 API（返回 ``HAL_SDMMCStatusTypeDef``：``HAL_SDMMC_OK``、
``HAL_SDMMC_ERR``、``HAL_SDMMC_BUSY``、``HAL_SDMMC_TIMEOUT``；详细错误位在
``hsd->ErrorCode`` 中）：

* ``HAL_SDMMCStatusTypeDef sdmmc_init(SDMMC_HandleTypeDef *hsd)`` — 上电
  （CMD0/CMD8/ACMD41）、卡初始化、读取 CID/CSD 并配置总线宽度。
* ``void sdmmc_get_card_info(SDMMC_HandleTypeDef hsd, SDMMC_CardInfoTypeDef *CardInfo)``
  — 获取卡类型、RCA、块数量/大小、逻辑块数量/大小及速率。注意该句柄为按值
  传递。
* ``HAL_SDMMCStatusTypeDef sdmmc_get_card_status(SDMMC_HandleTypeDef *hsd, HAL_SD_CardStatusTypeDef *pStatus)``
* ``HAL_SDMMCStatusTypeDef sdmmc_get_card_csd(SDMMC_HandleTypeDef *hsd, HAL_SDMMC_CardCSDTypeDef *pCSD)``
* ``HAL_SDMMCStatusTypeDef sdmmc_get_card_cid(SDMMC_HandleTypeDef *hsd, HAL_SDMMC_CardCIDTypeDef *pCID)``
* ``uint32_t sdmmc_config_wide_bus_operation(SDMMC_HandleTypeDef *hsd)``
* ``HAL_SDMMCStatusTypeDef sdmmc_read_blocks(SDMMC_HandleTypeDef *hsd, uint8_t *pData, uint32_t BlockAdd, uint32_t NumberOfBlocks)``
* ``HAL_SDMMCStatusTypeDef sdmmc_write_blocks(SDMMC_HandleTypeDef *hsd, uint8_t *pData, uint32_t BlockAdd, uint32_t NumberOfBlocks)``
* ``HAL_SDMMCStatusTypeDef sdmmc_erase(SDMMC_HandleTypeDef *hsd, uint32_t BlockStartAdd, uint32_t BlockEndAdd)``
* ``HAL_SDMMCStatusTypeDef sdmmc_read_disk(SDMMC_HandleTypeDef *hsd, uint8_t *buf, uint32_t sector, uint32_t cnt)``
* ``HAL_SDMMCStatusTypeDef sdmmc_write_disk(SDMMC_HandleTypeDef *hsd, uint8_t *buf, uint32_t sector, uint32_t cnt)``

DLYB API（返回 ``DLYB_StatusTypeDef``：``HAL_DLYB_OK``、
``HAL_DLYB_TIMEOUT``、``HAL_DLYB_ERROR``）：

* ``DLYB_StatusTypeDef dlyb_enable(HS_SDIO_DLYB_CFG_TypeDef *DLYBx)``
* ``DLYB_StatusTypeDef dlyb_disable(HS_SDIO_DLYB_CFG_TypeDef *DLYBx)``
* ``DLYB_StatusTypeDef dlyb_configure(HS_SDIO_DLYB_CFG_TypeDef *DLYBx, uint32_t PhaseSel, uint32_t Units)``
  — ``Units`` 上限为 ``DLYB_MAX_UNIT`` （128），``PhaseSel`` 上限为
  ``DLYB_MAX_SELECT`` （12）。

组件 README 中的使用步骤：

1. 使能 SDIO 时钟并复位控制器（``sdio0_clk_en``、``sdio0_set_rst``）。
2. 配置 SDCLK、SDCMD 和 SDDATA0..7 的 IOMUX。
3. 填充句柄：``sdio_struct_init(&hsd.Sdio_init)``、``hsd.Instance = SDIO0``，
   在 ``Sdio_init`` 中设置分频和选项，并设置 ``Sdio_cfg.BusMode`` /
   ``BusWidth`` / ``DeviceMode`` / ``CardType``。
4. 调用 ``sdmmc_init(&hsd)`` 直至返回 ``HAL_SDMMC_OK``，然后调用
   ``sdmmc_get_card_info()``。
5. 使用 ``sdmmc_write_disk()`` / ``sdmmc_read_disk()`` 进行扇区访问；如需
   更改总线宽度，设置 ``Sdio_cfg.BusWidth`` 后再次调用 ``sdmmc_init()``。

注意事项：

* 块大小固定为 512 字节（``sdmmc.h`` 中的 ``BLOCKSIZE``）。
* 该驱动为阻塞式。块传输遵循 ``Sdio_cfg.DeviceMode`` （轮询或
  ``SDIO_DMA_MODE``）；DMA 路径在忙循环中等待 DMA 中断状态，且没有超时。
* 时钟/复位/引脚配置以及底层 SDIO 驱动位于本组件之外。
* 已知问题：``sdmmc_erase()`` 中写成 ``errorstate == SDMMC_SendStatus(hsd)``
  而不是赋值，导致状态结果被丢弃，擦除路径总是看到
  ``HAL_SDMMC_ERROR_NONE``。

参考测试用例：``soc_test_cases/t0_core0/SDIO/sdio0/sdio_sdcard_cpu``
（以及 ``sdio_sdcard_dma``、``sdio_sdcard_multiblk_cpu``、与 ``FATFS`` 组合
的 ``sdcard_copy``）；``soc_test_cases/t0_core0/HS_SDIO/hs_sdio0/`` 下包含
eMMC 用例，例如 ``sdio_emmc_cpu``、``sdio_emmc_dma``、``sdio_emmc_dlyb``
和 ``emmc_copy``。它们使用 ``MIDDLEWARE := SDMMC`` 或
``MIDDLEWARE := FATFS SDMMC``。
