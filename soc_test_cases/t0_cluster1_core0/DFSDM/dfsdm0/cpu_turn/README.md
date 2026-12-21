# DFSDM CPU Interleaved Mode (DATPACK_INTERLEAVED) Test

## Description

Tests DFSDM single-channel PDM to PCM conversion using CPU data injection with **交错模式 (DATPACK_INTERLEAVED)** 数据打包. In interleaved mode, each 32-bit write to the DATAINR register contains **two consecutive 16-bit PDM values** from the same channel: bit[15:0] = sample N, bit[31:16] = sample N+1 (interleaved packing). PDM data pairs are written via `HAL_DFSDM_Channel_DATAINR()`, and the filtered PCM output is transferred to memory via DMA.

## Key Configuration

| Parameter | Value |
|-----------|-------|
| DFSDM Instance | DFSDM0 |
| Filter | Filter0 |
| Channel | Channel1 |
| Sinc Order | 3 (FORD=2) |
| Oversampling (FOSR) | 64 |
| Right Bit Shift | 0 |
| Data Packing | Interleaved (DATPACK_INTERLEAVED) |
| Trigger | Software |
| Data Source | CPU/DMA (DATMPX_CPU_DMA) |
| DMA Buffer Size | 5 samples |

## Verification Method

- 400 interleaved PDM data words (2 x 16-bit consecutive samples per 32-bit word) are written to the DFSDM Channel data input register
- DMA transfers filtered results to `LeftRecBuff`
- Output is compared with `DFSDM0_buffer_Ref[5]`

## Files

- `main.c` - Test source code
- `pdm16.py` - Python reference CIC filter simulation (16-bit PDM data)
