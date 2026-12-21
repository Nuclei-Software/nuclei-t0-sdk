# PSRAM (APS12808L-OBMx Xccela Octal DDR)

QSPI_XIP FIFO-mode driver and XIP-engine frame helpers for the APM
APS12808L-OBMx octal PSRAM (128Mb). Reference: APM Octal PSRAM
Datasheet Rev 3.4.

## Usage

Add `MIDDLEWARE := PSRAM` to the application Makefile and include
`psram.h`:

```c
#include "psram.h"

psram_init(QSPI_XIP1);              /* FIFO mode, SCK = PCLK/4  */
psram_reset(QSPI_XIP1);             /* F0h, registers -> default */
if (0 != psram_check_id(QSPI_XIP1)) { /* vendor APM + 128Mb */ }
psram_write(QSPI_XIP1, addr, buf, len);   /* len = n * 32 */
psram_read(QSPI_XIP1, addr, buf, len);
uint8_t mr = psram_reg_read(QSPI_XIP1, PSRAM_MR0);
psram_reg_write(QSPI_XIP1, PSRAM_MR8, PSRAM_MR8_HYBRID_WRAP32);
```

For XIP-engine (direct-mapped) access:

```c
psram_xip_init(QSPI_XIP1);
/* array access via the mapped window */
psram_xip_set_write(QSPI_XIP1);    /* memcpy to   base+addr */
psram_xip_set_read(QSPI_XIP1);     /* memcpy from base+addr */
```

Wrap each engine access with `psram_xip_enable(QSPI_XIP1, ENABLE /
DISABLE)` while the frame is configured (see the
`soc_test_cases/t0_core0/SPI/qspi_xip1/spi_xip_psram_all` test).

## Design notes (proven on silicon)

- Command INST is SDR (1 clock, latched on the 1st rising edge,
  spec 8.3); CA and data phases are DDR. LC = WL = 5 -> 4 dummy clocks
  after CA for both read and write.
- `DQSMode` (CR bit23) must be enabled in init: without it DDR reads
  capture noise and writes never get a DQS strobe (data never lands).
- Write data frames additionally need `DQSEnable` + `DMEnable`
  (bit23 + bit25) around them.
- FIFO TX/RX words are symmetric little-endian: do NOT byte-swap.
  RX word packs the first wire byte in bits[7:0]; the CA field carries
  MA or A[23:16] in bits[31:24].
- Register reads stream a 16-bit pair [MA, MA+1] repeating with wrap;
  `psram_reg_read` returns the byte at MA.
- Bursts are segmented at 32 bytes: matches the default hybrid wrap 32
  and keeps one CE# low period inside tCEM (8us, spec Table 27).
