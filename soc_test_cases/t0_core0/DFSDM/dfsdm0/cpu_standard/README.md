# DFSDM CPU Standard Mode (DATPACK_STANDARD) Test

## Description

Tests DFSDM single-channel PDM to PCM conversion using CPU data injection with **标准模式 (DATPACK_STANDARD)** 数据打包. In standard mode, each 32-bit write to the channel DATAINR register contains a single 16-bit PDM value at bit[15:0], representing one PDM sample. PDM data is fed via `HAL_DFSDM_Channel_DATAINR()`, and the filtered PCM output is transferred to memory via DMA. Only the left channel (Filter0/Channel1) is active.

## Key Configuration

| Parameter | Value |
|-----------|-------|
| DFSDM Instance | DFSDM0 |
| Filter | Filter0 |
| Channel | Channel1 |
| Sinc Order | 5 (FORD=4) |
| Oversampling (FOSR) | 32 |
| Right Bit Shift | 12 |
| Data Packing | Standard (DATPACK_STANDARD) |
| Trigger | Software |
| Data Source | CPU/DMA (DATMPX_CPU_DMA) |
| DMA Buffer Size | 10 samples |

## Verification Method

- 800 16-bit PDM values are written individually to the channel `DATAINR` register
- DMA transfers filtered results to `LeftRecBuff`
- Output is compared with `DFSDM0_buffer_Ref[10]` after right-shifting by 8 bits

## Files

- `main.c` - Test source code
- `pdm16.py` - Python reference CIC filter simulation
