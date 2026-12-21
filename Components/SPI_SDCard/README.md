# SPI_SDCard

SD / MMC card driver in SPI mode, driven by a QSPI instance configured as SPI master.

## FILES
- `spi_sdcard.c` / `spi_sdcard.h`: card init, CID / CSD, data block transfer, sector read / write and the QSPI byte / speed helpers.
- `build.mk`: adds `$(NUCLEI_SDK_MIDDLEWARE)/SPI_SDCard` to `C_SRCDIRS` and `INCDIRS`.

## API
The functions return 0 on success and a non-zero value on failure, unless noted otherwise.

- `uint8_t sd_init(QSPI_TypeDef *QSPIx)`: card init (CMD0 / CMD8 / CMD55 + CMD41 / CMD58), detects MMC, SD V1, SD V2 and SD V2HC and stores the result in the global `SD_TYPE`; the clock runs at `/64` during init and is switched to `/8` afterwards.
- `void sd_cs(QSPI_TypeDef *QSPIx, uint8_t p)`: drive the chip select, 0 asserts it and 1 releases it.
- `uint32_t sd_get_sector_count(QSPI_TypeDef *QSPIx)`: number of 512-byte sectors.
- `uint8_t sd_get_cid(QSPI_TypeDef *QSPIx, uint8_t *cid_data)`: 16-byte CID register.
- `uint8_t sd_get_csd(QSPI_TypeDef *QSPIx, uint8_t *csd_data)`: 16-byte CSD register.
- `int msd0_get_card_info(QSPI_TypeDef *QSPIx, PMSD_CARDINFO g_sd_card_info)`: capacity information into a `MSD_CARDINFO` structure; the driver also keeps a global `g_sd_card_info`.
- `uint8_t sd_receive_data(QSPI_TypeDef *QSPIx, uint8_t *data, uint16_t len)`
- `uint8_t sd_send_block(QSPI_TypeDef *QSPIx, uint8_t *buf, uint8_t cmd)`
- `uint8_t sd_read_disk(QSPI_TypeDef *QSPIx, uint8_t *buf, uint32_t sector, uint8_t cnt)`: CMD17 / CMD18.
- `uint8_t sd_write_disk(QSPI_TypeDef *QSPIx, uint8_t *buf, uint32_t sector, uint8_t cnt)`: CMD24 / CMD25.
- `void spi_set_speed(QSPI_TypeDef *QSPIx, uint8_t speed)`: QSPI clock divider.
- `uint8_t spi_readwrite(QSPI_TypeDef *QSPIx, uint8_t Txdata)`: exchange one byte, returns the received byte.
- `int sd_send_cmd(QSPI_TypeDef *QSPIx, uint8_t cmd, uint32_t arg, uint8_t crc)`: returns the R1 response, a negative value on timeout.

## USAGE
1. Configure the IOMUX of the QSPI pins: SCK to card CLK, CS to card CS, DQ0 to MOSI, DQ1 to MISO.
2. Initialize the QSPI as master: single line protocol, 8-bit data, CPOL low, CPHA edge 1, MSB first, hardware SSM, and set `QSPI_CSMODE_MODE_HOLD`.
3. Call `sd_init(QSPIx)`; it returns 0 when a card is detected.
4. Access the card with `sd_read_disk()` / `sd_write_disk()`, or expose them through the FatFs diskio layer (`disk_initialize`, `disk_read`, `disk_write`).

Reference test case: `soc_test_cases/t0_core0/SPI/qspi3/spi_sdcard_fatfs`.

## NOTE
- the block size is fixed to 512 bytes (`MSD_BLOCKSIZE`).
- the chip select is hardcoded to QSPI CS0 in `sd_cs()`; another CS line requires a change there.
- `sector` is a byte address for MMC / SD V1 / SD V2 and a block address for SD V2HC; the driver scales it internally.
- `cnt` is a `uint8_t`, so at most 255 sectors can be transferred per call.
- the driver is blocking and polling; there is no DMA or interrupt path and the waits are busy loops.
- the QSPI and pin setup lives outside this component.
