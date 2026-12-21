# DFSDM DMA Standard Single Channel Test

## Description

Tests DFSDM single-channel PDM to PCM conversion using **M2M DMA** to feed PDM data. PDM data is transferred from memory to the DFSDM Channel data input register via UDMA (memory-to-memory mode), and the filtered PCM output is transferred to memory via peripheral-to-memory DMA.

## Key Configuration

| Parameter | Value |
|-----------|-------|
| DFSDM Instance | DFSDM0 |
| Filter | Filter0 |
| Channel | Channel1 |
| Sinc Order | 5 (FORD=4) |
| Oversampling (FOSR) | 32 |
| Right Bit Shift | 12 |
| Data Packing | Standard |
| Trigger | Software |
| Data Source | CPU/DMA (DATMPX_CPU_DMA) |
| DMA Buffer Size | 10 samples |
| M2M DMA Channel | ACC_UDMA0_M2M_CH0 |

## Verification Method

- The current code configures a 3200-byte M2M transfer with 32-bit source and destination widths from a `uint16_t[800]` source array
- Filtered results are transferred to `LeftRecBuff` via peripheral DMA
- Output is compared with `DFSDM0_buffer_Ref[10]` after right-shifting by 8 bits
- The M2M width and length do not match the source array size; this README records the current configuration without inferring the intended sample count

## Files

- `main.c` - Test source code
- `pdm16.py` - Python reference CIC filter simulation
