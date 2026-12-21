# SDMMC

SD / MMC card driver on top of the SoC SDIO controller, plus the SDIO delay block (DLYB).

## FILES
- `sdmmc.c` / `sdmmc.h`: card protocol layer (power on, card init, CID / CSD, block read / write, erase, disk read / write).
- `dlyb.c` / `dlyb.h`: SDIO delay block, used to tune the clock phase / delay line.
- `build.mk`: adds `$(NUCLEI_SDK_MIDDLEWARE)/SDMMC` to `C_SRCDIRS` and `INCDIRS`.

## API
The card APIs return `HAL_SDMMCStatusTypeDef` (`HAL_SDMMC_OK`, `HAL_SDMMC_ERR`, `HAL_SDMMC_BUSY`, `HAL_SDMMC_TIMEOUT`), and the detailed error bits are reported in `hsd->ErrorCode` (`HAL_SDMMC_ERROR_*`).

- `HAL_SDMMCStatusTypeDef sdmmc_init(SDMMC_HandleTypeDef *hsd)`: power on (CMD0 / CMD8 / ACMD41), card init, read CID / CSD and configure the bus width.
- `void sdmmc_get_card_info(SDMMC_HandleTypeDef hsd, HAL_SDMMC_CardInfoTypeDef *CardInfo)`: card type, RCA, block number / size, logical block number / size, speed. The handle is passed by value.
- `HAL_SDMMCStatusTypeDef sdmmc_get_card_status(SDMMC_HandleTypeDef *hsd, HAL_SD_CardStatusTypeDef *pStatus)`
- `HAL_SDMMCStatusTypeDef sdmmc_get_card_csd(SDMMC_HandleTypeDef *hsd, HAL_SD_CardCSDTypeDef *pCSD)`
- `HAL_SDMMCStatusTypeDef sdmmc_get_card_cid(SDMMC_HandleTypeDef *hsd, HAL_SD_CardCIDTypeDef *pCID)`
- `uint32_t sdmmc_config_wide_bus_operation(SDMMC_HandleTypeDef *hsd)`
- `HAL_SDMMCStatusTypeDef sdmmc_read_blocks(SDMMC_HandleTypeDef *hsd, uint8_t *pData, uint32_t BlockAdd, uint32_t NumberOfBlocks)`
- `HAL_SDMMCStatusTypeDef sdmmc_write_blocks(SDMMC_HandleTypeDef *hsd, uint8_t *pData, uint32_t BlockAdd, uint32_t NumberOfBlocks)`
- `HAL_SDMMCStatusTypeDef sdmmc_erase(SDMMC_HandleTypeDef *hsd, uint32_t BlockStartAdd, uint32_t BlockEndAdd)`
- `HAL_SDMMCStatusTypeDef sdmmc_read_disk(SDMMC_HandleTypeDef *hsd, uint8_t *buf, uint32_t sector, uint32_t cnt)`
- `HAL_SDMMCStatusTypeDef sdmmc_write_disk(SDMMC_HandleTypeDef *hsd, uint8_t *buf, uint32_t sector, uint32_t cnt)`

The DLYB API returns `DLYB_StatusTypeDef` (`HAL_DLYB_OK`, `HAL_DLYB_TIMEOUT`, `HAL_DLYB_ERROR`):

- `DLYB_StatusTypeDef dlyb_enable(HS_SDIO_DLYB_CFG_TypeDef *DLYBx)`
- `DLYB_StatusTypeDef dlyb_disable(HS_SDIO_DLYB_CFG_TypeDef *DLYBx)`
- `DLYB_StatusTypeDef dlyb_configure(HS_SDIO_DLYB_CFG_TypeDef *DLYBx, uint32_t PhaseSel, uint32_t Units)`: `Units` is limited to `DLYB_MAX_UNIT` (128) and `PhaseSel` to `DLYB_MAX_SELECT` (12).

## USAGE
1. Enable the SDIO clock and reset the controller (`sdio0_clk_en`, `sdio0_set_rst`).
2. Configure the IOMUX of SDCLK, SDCMD and SDDATA0..7.
3. Fill the handle: `sdio_struct_init(&hsd.Sdio_init)`, `hsd.Instance = SDIO0`, the clock divider and the options in `Sdio_init`, then `Sdio_cfg.BusMode` / `BusWidth` / `DeviceMode` / `CardType`.
4. Call `sdmmc_init(&hsd)` until it returns `HAL_SDMMC_OK`, then `sdmmc_get_card_info()`.
5. Use `sdmmc_write_disk()` / `sdmmc_read_disk()` for sector access. To change the bus width, set `Sdio_cfg.BusWidth` and call `sdmmc_init()` again.

Reference test case: `soc_test_cases/t0_cluster1_core0/SDIO/sdio0/sdio_sdcard_cpu`.

## NOTE
- the block size is fixed to 512 bytes (`BLOCKSIZE` in `sdmmc.h`).
- the driver is blocking; the block transfers follow `Sdio_cfg.DeviceMode` (polling or `SDIO_DMA_MODE`), and the DMA path waits for the DMA interrupt status in a busy loop without timeout.
- the clock, reset and pin setup, and the low level SDIO driver (`t0_sdio.h`), live outside this component.
- known issue: `sdmmc_erase()` uses `errorstate == SDMMC_SendStatus(hsd)` instead of an assignment, so the status is discarded and the erase path always sees `HAL_SDMMC_ERROR_NONE`.
