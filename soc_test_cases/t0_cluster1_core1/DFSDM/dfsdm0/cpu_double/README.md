# DFSDM CPU Double / Parallel Dual-Channel Mode (DATPACK_DUAL) Test

## Description

Tests DFSDM dual-channel PDM to PCM conversion using CPU data injection with **并行双通道模式 (DATPACK_DUAL)** 数据打包. In dual mode, a single 32-bit write to the DATAINR register contains PDM data for **two channels simultaneously**: bit[15:0] = left channel PDM, bit[31:16] = right channel PDM (parallel packing). This is achieved by configuring the right channel (Channel0) with `DATPACK_DUAL` while the left channel (Channel1) uses `DATPACK_STANDARD`. Both channels receive PDM data and output filtered PCM results simultaneously, captured via DMA to `LeftRecBuff` and `RightRecBuff`.

## Key Configuration

| Parameter | Value |
|-----------|-------|
| DFSDM Instance | DFSDM0 |
| Left Filter | Filter0, Channel1 |
| Right Filter | Filter1, Channel0 |
| Sinc Order | 3 (FORD=2) |
| Oversampling (FOSR) | 64 |
| Right Bit Shift | 0 |
| Data Packing | Left: Standard, Right: Dual (DATPACK_DUAL) |
| Trigger | Left: SW, Right: Sync |
| Data Source | CPU/DMA (DATMPX_CPU_DMA) |
| DMA Buffer Size | 5 samples per channel |

## Verification Method

- 400 32-bit words are written, each containing both left and right PDM data (parallel packed)
- DMA transfers filtered results to `LeftRecBuff` and `RightRecBuff`
- Left/Right outputs are interleaved into `PlayBuff` and compared with `DFSDM0_buffer_Ref[10]`

## Files

- `main.c` - Test source code
- `pdm16.py` - Python reference CIC filter simulation (16-bit PDM data)
