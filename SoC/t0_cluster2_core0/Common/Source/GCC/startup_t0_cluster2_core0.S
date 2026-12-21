/*
 * Copyright (c) 2019 Nuclei Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
/******************************************************************************
 * \file     startup_demosoc.S
 * \brief    NMSIS Nuclei N/NX Class Core based Core Device Startup File for
 *  t0 SoC which using Nuclei RISC-V Core
 * \version  V1.00
 * \date     17. Dec 2019
 *
 ******************************************************************************/

#include "riscv_encoding.h"

/* TODO: Require Nuclei SDK >= 0.6.0, which introduced this cpufeature.h */
#include "cpufeature.h"

/* If BOOT_HARTID is not defined, default value is 0 */
#ifndef BOOT_HARTID
    .equ BOOT_HARTID,    0
#endif

.macro DECLARE_INT_HANDLER  INT_HDL_NAME
#if defined(__riscv_xlen) && (__riscv_xlen == 32)
    .word \INT_HDL_NAME
#else
    .dword \INT_HDL_NAME
#endif
.endm

#ifdef CFG_HAS_CLIC
    .section .text.vtable

    .weak  eclic_msip_handler
    .weak  eclic_mtip_handler
    .weak  eclic_inter_core_int_handler

    .weak  INTER_CORE_IRQHandler
    .weak  ADC_IRQHandler
    .weak  DAC_IRQHandler
    .weak  COMP_IRQHandler
    .weak  USART0_IRQHandler
    .weak  USART1_IRQHandler
    .weak  USART2_IRQHandler
    .weak  USART3_IRQHandler
    .weak  USART4_IRQHandler
    .weak  USART5_IRQHandler
    .weak  USART6_IRQHandler
    .weak  USART7_IRQHandler
    .weak  USART8_IRQHandler
    .weak  USART9_IRQHandler
    .weak  USART10_IRQHandler
    .weak  USART11_IRQHandler
    .weak  USART12_IRQHandler
    .weak  I2C0_IRQHandler
    .weak  I2C1_IRQHandler
    .weak  I2C2_IRQHandler
    .weak  I2C3_IRQHandler
    .weak  QSPI_XIP0_FRTDEC_IRQHandler
    .weak  QSPI_XIP2_FRTDEC_IRQHandler
    .weak  QSPI_XIP0_IRQHandler
    .weak  QSPI_XIP1_IRQHandler
    .weak  QSPI_XIP2_IRQHandler
    .weak  QSPI3_IRQHandler
    .weak  QSPI4_IRQHandler
    .weak  QSPI5_IRQHandler
    .weak  QSPI6_IRQHandler
    .weak  XKAN0_IRQHandler
    .weak  XKAN1_IRQHandler
    .weak  XKAN2_IRQHandler
    .weak  SAI0_SAI0_A_INTR_IRQHandler
    .weak  SAI0_SAI0_B_INTR_IRQHandler
    .weak  SAI0_SAI1_A_INTR_IRQHandler
    .weak  SAI0_SAI1_B_INTR_IRQHandler
    .weak  SAI0_SAI2_A_INTR_IRQHandler
    .weak  SAI0_SAI2_B_INTR_IRQHandler
    .weak  SAI0_SAI3_A_INTR_IRQHandler
    .weak  SAI0_SAI3_B_INTR_IRQHandler
    .weak  ADVANCED_TIMER0_IRQHandler
    .weak  ADVANCED_TIMER1_IRQHandler
    .weak  ADVANCED_TIMER2_IRQHandler
    .weak  ADVANCED_TIMER3_IRQHandler
    .weak  ADVANCED_TIMER4_IRQHandler
    .weak  ADVANCED_TIMER5_IRQHandler
    .weak  ADVANCED_TIMER6_IRQHandler
    .weak  ADVANCED_TIMER7_IRQHandler
    .weak  ADVANCED_TIMER8_IRQHandler
    .weak  ADVANCED_TIMER9_IRQHandler
    .weak  ADVANCED_TIMER10_IRQHandler
    .weak  ADVANCED_TIMER11_IRQHandler
    .weak  ADVANCED_TIMER12_IRQHandler
    .weak  ADVANCED_TIMER13_IRQHandler
    .weak  ADVANCED_TIMER14_IRQHandler
    .weak  ADVANCED_TIMER15_IRQHandler
    .weak  LGPIO0_IRQHandler
    .weak  DISP0_IRQHandler
    .weak  DCMI0_IRQHandler
    .weak  G2D0_IRQHandler
    .weak  JPEG0_IRQHandler
    .weak  NACC0_IRQHandler
    .weak  FILTER0_IRQHandler
    .weak  FLT_MACC0_IRQHandler
    .weak  FFT0_IRQHandler
    .weak  XEC_GEN20_IRQHandler
    .weak  XEC_GEN21_IRQHandler
    .weak  XUC0_IRQHandler
    .weak  USB_TOP0_IRQHandler
    .weak  DDR_TOP0_DDR_DFS_REQ_INT_IRQHandler
    .weak  DDR_TOP0_DDR_DERATE_TEMP_LIM_INT_IRQHandler
    .weak  DDR_TOP0_DDR_ECC_CORR_ERR_INT_IRQHandler
    .weak  DDR_TOP0_DDR_ECC_UNCORR_ERR_INT_IRQHandler
    .weak  DDR_TOP0_DDR_DQS_ERR_INT_IRQHandler
    .weak  BASIC_TIMER0_IRQHandler
    .weak  CORE0_PPI_HOST_0_IRQ_IRQHandler
    .weak  CORE0_PPI_HOST_0_SEC_IRQ_IRQHandler
    .weak  CORE0_PPI_HOST_1_IRQ_IRQHandler
    .weak  CORE0_PPI_HOST_1_SEC_IRQ_IRQHandler
    .weak  CORE0_PPI_HOST_2_IRQ_IRQHandler
    .weak  CORE0_PPI_HOST_2_SEC_IRQ_IRQHandler
    .weak  CORE0_PPI_HOST_3_IRQ_IRQHandler
    .weak  CORE0_PPI_HOST_3_SEC_IRQ_IRQHandler
    .weak  CORE0_PPI_INTERNAL_INTR_IRQ_IRQHandler
    .weak  HSM_UDMA_IRQHandler
    .weak  BROM_IRQHandler
    .weak  TRNG0_IRQHandler
    .weak  ACRYP0_IRQHandler
    .weak  CRYP0_IRQHandler
    .weak  HASH0_IRQHandler
    .weak  WWDG0_IRQHandler
    .weak  WWDG1_IRQHandler
    .weak  SYS_UDMA_IRQHandler
    .weak  SDIO0_SDIO_IRQ_IRQHandler
    .weak  SDIO0_UDMA_IRQ_IRQHandler
    .weak  HS_SDIO0_SDIO_IRQ_IRQHandler
    .weak  HS_SDIO0_UDMA_IRQ_IRQHandler
    .weak  I3C0_I2C_INT_O_IRQHandler
    .weak  I3C0_UDMA_IRQ_IRQHandler
    .weak  MDIOS0_IRQHandler
    .weak  CORDIC0_IRQHandler
    .weak  SPDIFRX0_IRQHandler
    .weak  SWPMI0_IRQHandler
    .weak  CEC0_IRQHandler
    .weak  DFSDM0_IRQHandler
    .weak  CAPC0_IRQHandler
    .weak  RTC0_IRQHandler
    .weak  RTC1_IRQHandler
    .weak  ACC_UDMA0_IRQHandler
    .weak  FLT_MACC_UDMA_IRQHandler
    .weak  ACC_UDMA1_IRQHandler
    .weak  SYS_CACHE_IRQHandler
    .weak  ATB2AXI0_IRQHandler

    .globl vector_base
    .type vector_base, @object
    .option push
    .option norelax
vector_base:
#ifndef VECTOR_TABLE_REMAPPED
    j _start                                                /* 0: Reserved, Jump to _start when reset for vector table not remapped cases.*/
    .align LOG_REGBYTES                                     /*    Need to align 4 byte for RV32, 8 Byte for RV64 */
#else
    DECLARE_INT_HANDLER     default_intexc_handler          /* 0: Reserved, default handler for vector table remapped cases */
#endif
    DECLARE_INT_HANDLER     default_intexc_handler          /* 1: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 2: Reserved */
    DECLARE_INT_HANDLER     eclic_msip_handler              /* 3: Machine software interrupt */

    DECLARE_INT_HANDLER     default_intexc_handler          /* 4: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 5: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 6: Reserved */
    DECLARE_INT_HANDLER     eclic_mtip_handler              /* 7: Machine timer interrupt */

    DECLARE_INT_HANDLER     default_intexc_handler          /* 8: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 9: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 10: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 11: Reserved */

    DECLARE_INT_HANDLER     default_intexc_handler          /* 12: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 13: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 14: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 15: Reserved */

    DECLARE_INT_HANDLER     eclic_inter_core_int_handler    /* 16: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 17: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 18: Reserved */

    DECLARE_INT_HANDLER     INTER_CORE_IRQHandler             /* 19: Interrupt 19 */
    DECLARE_INT_HANDLER     ADC_IRQHandler             /* 20: Interrupt 20 */
    DECLARE_INT_HANDLER     DAC_IRQHandler             /* 21: Interrupt 21 */
    DECLARE_INT_HANDLER     COMP_IRQHandler             /* 22: Interrupt 22 */
    DECLARE_INT_HANDLER     USART0_IRQHandler             /* 23: Interrupt 23 */
    DECLARE_INT_HANDLER     USART1_IRQHandler             /* 24: Interrupt 24 */
    DECLARE_INT_HANDLER     USART2_IRQHandler             /* 25: Interrupt 25 */
    DECLARE_INT_HANDLER     USART3_IRQHandler             /* 26: Interrupt 26 */
    DECLARE_INT_HANDLER     USART4_IRQHandler             /* 27: Interrupt 27 */
    DECLARE_INT_HANDLER     USART5_IRQHandler             /* 28: Interrupt 28 */
    DECLARE_INT_HANDLER     USART6_IRQHandler             /* 29: Interrupt 29 */
    DECLARE_INT_HANDLER     USART7_IRQHandler             /* 30: Interrupt 30 */
    DECLARE_INT_HANDLER     USART8_IRQHandler             /* 31: Interrupt 31 */
    DECLARE_INT_HANDLER     USART9_IRQHandler             /* 32: Interrupt 32 */
    DECLARE_INT_HANDLER     USART10_IRQHandler             /* 33: Interrupt 33 */
    DECLARE_INT_HANDLER     USART11_IRQHandler             /* 34: Interrupt 34 */
    DECLARE_INT_HANDLER     USART12_IRQHandler             /* 35: Interrupt 35 */
    DECLARE_INT_HANDLER     I2C0_IRQHandler             /* 36: Interrupt 36 */
    DECLARE_INT_HANDLER     I2C1_IRQHandler             /* 37: Interrupt 37 */
    DECLARE_INT_HANDLER     I2C2_IRQHandler             /* 38: Interrupt 38 */
    DECLARE_INT_HANDLER     I2C3_IRQHandler             /* 39: Interrupt 39 */
    DECLARE_INT_HANDLER     QSPI_XIP0_FRTDEC_IRQHandler             /* 40: Interrupt 40 */
    DECLARE_INT_HANDLER     QSPI_XIP2_FRTDEC_IRQHandler             /* 41: Interrupt 41 */
    DECLARE_INT_HANDLER     QSPI_XIP0_IRQHandler             /* 42: Interrupt 42 */
    DECLARE_INT_HANDLER     QSPI_XIP1_IRQHandler             /* 43: Interrupt 43 */
    DECLARE_INT_HANDLER     QSPI_XIP2_IRQHandler             /* 44: Interrupt 44 */
    DECLARE_INT_HANDLER     QSPI3_IRQHandler             /* 45: Interrupt 45 */
    DECLARE_INT_HANDLER     QSPI4_IRQHandler             /* 46: Interrupt 46 */
    DECLARE_INT_HANDLER     QSPI5_IRQHandler             /* 47: Interrupt 47 */
    DECLARE_INT_HANDLER     QSPI6_IRQHandler             /* 48: Interrupt 48 */
    DECLARE_INT_HANDLER     XKAN0_IRQHandler             /* 49: Interrupt 49 */
    DECLARE_INT_HANDLER     XKAN1_IRQHandler             /* 50: Interrupt 50 */
    DECLARE_INT_HANDLER     XKAN2_IRQHandler             /* 51: Interrupt 51 */
    DECLARE_INT_HANDLER     SAI0_SAI0_A_INTR_IRQHandler             /* 52: Interrupt 52 */
    DECLARE_INT_HANDLER     SAI0_SAI0_B_INTR_IRQHandler             /* 53: Interrupt 53 */
    DECLARE_INT_HANDLER     SAI0_SAI1_A_INTR_IRQHandler             /* 54: Interrupt 54 */
    DECLARE_INT_HANDLER     SAI0_SAI1_B_INTR_IRQHandler             /* 55: Interrupt 55 */
    DECLARE_INT_HANDLER     SAI0_SAI2_A_INTR_IRQHandler             /* 56: Interrupt 56 */
    DECLARE_INT_HANDLER     SAI0_SAI2_B_INTR_IRQHandler             /* 57: Interrupt 57 */
    DECLARE_INT_HANDLER     SAI0_SAI3_A_INTR_IRQHandler             /* 58: Interrupt 58 */
    DECLARE_INT_HANDLER     SAI0_SAI3_B_INTR_IRQHandler             /* 59: Interrupt 59 */
    DECLARE_INT_HANDLER     ADVANCED_TIMER0_IRQHandler             /* 60: Interrupt 60 */
    DECLARE_INT_HANDLER     ADVANCED_TIMER1_IRQHandler             /* 61: Interrupt 61 */
    DECLARE_INT_HANDLER     ADVANCED_TIMER2_IRQHandler             /* 62: Interrupt 62 */
    DECLARE_INT_HANDLER     ADVANCED_TIMER3_IRQHandler             /* 63: Interrupt 63 */
    DECLARE_INT_HANDLER     ADVANCED_TIMER4_IRQHandler             /* 64: Interrupt 64 */
    DECLARE_INT_HANDLER     ADVANCED_TIMER5_IRQHandler             /* 65: Interrupt 65 */
    DECLARE_INT_HANDLER     ADVANCED_TIMER6_IRQHandler             /* 66: Interrupt 66 */
    DECLARE_INT_HANDLER     ADVANCED_TIMER7_IRQHandler             /* 67: Interrupt 67 */
    DECLARE_INT_HANDLER     ADVANCED_TIMER8_IRQHandler             /* 68: Interrupt 68 */
    DECLARE_INT_HANDLER     ADVANCED_TIMER9_IRQHandler             /* 69: Interrupt 69 */
    DECLARE_INT_HANDLER     ADVANCED_TIMER10_IRQHandler             /* 70: Interrupt 70 */
    DECLARE_INT_HANDLER     ADVANCED_TIMER11_IRQHandler             /* 71: Interrupt 71 */
    DECLARE_INT_HANDLER     ADVANCED_TIMER12_IRQHandler             /* 72: Interrupt 72 */
    DECLARE_INT_HANDLER     ADVANCED_TIMER13_IRQHandler             /* 73: Interrupt 73 */
    DECLARE_INT_HANDLER     ADVANCED_TIMER14_IRQHandler             /* 74: Interrupt 74 */
    DECLARE_INT_HANDLER     ADVANCED_TIMER15_IRQHandler             /* 75: Interrupt 75 */
    DECLARE_INT_HANDLER     LGPIO0_IRQHandler             /* 76: Interrupt 76 */
    DECLARE_INT_HANDLER     DISP0_IRQHandler             /* 77: Interrupt 77 */
    DECLARE_INT_HANDLER     DCMI0_IRQHandler             /* 78: Interrupt 78 */
    DECLARE_INT_HANDLER     G2D0_IRQHandler             /* 79: Interrupt 79 */
    DECLARE_INT_HANDLER     JPEG0_IRQHandler             /* 80: Interrupt 80 */
    DECLARE_INT_HANDLER     NACC0_IRQHandler             /* 81: Interrupt 81 */
    DECLARE_INT_HANDLER     FILTER0_IRQHandler             /* 82: Interrupt 82 */
    DECLARE_INT_HANDLER     FLT_MACC0_IRQHandler             /* 83: Interrupt 83 */
    DECLARE_INT_HANDLER     FFT0_IRQHandler             /* 84: Interrupt 84 */
    DECLARE_INT_HANDLER     XEC_GEN20_IRQHandler             /* 85: Interrupt 85 */
    DECLARE_INT_HANDLER     XEC_GEN21_IRQHandler             /* 86: Interrupt 86 */
    DECLARE_INT_HANDLER     XUC0_IRQHandler             /* 87: Interrupt 87 */
    DECLARE_INT_HANDLER     USB_TOP0_IRQHandler             /* 88: Interrupt 88 */
    DECLARE_INT_HANDLER     DDR_TOP0_DDR_DFS_REQ_INT_IRQHandler             /* 89: Interrupt 89 */
    DECLARE_INT_HANDLER     DDR_TOP0_DDR_DERATE_TEMP_LIM_INT_IRQHandler             /* 90: Interrupt 90 */
    DECLARE_INT_HANDLER     DDR_TOP0_DDR_ECC_CORR_ERR_INT_IRQHandler             /* 91: Interrupt 91 */
    DECLARE_INT_HANDLER     DDR_TOP0_DDR_ECC_UNCORR_ERR_INT_IRQHandler             /* 92: Interrupt 92 */
    DECLARE_INT_HANDLER     DDR_TOP0_DDR_DQS_ERR_INT_IRQHandler             /* 93: Interrupt 93 */
    DECLARE_INT_HANDLER     BASIC_TIMER0_IRQHandler             /* 94: Interrupt 94 */
    DECLARE_INT_HANDLER     CORE0_PPI_HOST_0_IRQ_IRQHandler             /* 95: Interrupt 95 */
    DECLARE_INT_HANDLER     CORE0_PPI_HOST_0_SEC_IRQ_IRQHandler             /* 96: Interrupt 96 */
    DECLARE_INT_HANDLER     CORE0_PPI_HOST_1_IRQ_IRQHandler             /* 97: Interrupt 97 */
    DECLARE_INT_HANDLER     CORE0_PPI_HOST_1_SEC_IRQ_IRQHandler             /* 98: Interrupt 98 */
    DECLARE_INT_HANDLER     CORE0_PPI_HOST_2_IRQ_IRQHandler             /* 99: Interrupt 99 */
    DECLARE_INT_HANDLER     CORE0_PPI_HOST_2_SEC_IRQ_IRQHandler             /* 100: Interrupt 100 */
    DECLARE_INT_HANDLER     CORE0_PPI_HOST_3_IRQ_IRQHandler             /* 101: Interrupt 101 */
    DECLARE_INT_HANDLER     CORE0_PPI_HOST_3_SEC_IRQ_IRQHandler             /* 102: Interrupt 102 */
    DECLARE_INT_HANDLER     CORE0_PPI_INTERNAL_INTR_IRQ_IRQHandler             /* 103: Interrupt 103 */
    DECLARE_INT_HANDLER     HSM_UDMA_IRQHandler             /* 104: Interrupt 104 */
    DECLARE_INT_HANDLER     BROM_IRQHandler             /* 105: Interrupt 105 */
    DECLARE_INT_HANDLER     TRNG0_IRQHandler             /* 106: Interrupt 106 */
    DECLARE_INT_HANDLER     ACRYP0_IRQHandler             /* 107: Interrupt 107 */
    DECLARE_INT_HANDLER     CRYP0_IRQHandler             /* 108: Interrupt 108 */
    DECLARE_INT_HANDLER     HASH0_IRQHandler             /* 109: Interrupt 109 */
    DECLARE_INT_HANDLER     WWDG0_IRQHandler             /* 110: Interrupt 110 */
    DECLARE_INT_HANDLER     WWDG1_IRQHandler             /* 111: Interrupt 111 */
    DECLARE_INT_HANDLER     SYS_UDMA_IRQHandler             /* 112: Interrupt 112 */
    DECLARE_INT_HANDLER     SDIO0_SDIO_IRQ_IRQHandler             /* 113: Interrupt 113 */
    DECLARE_INT_HANDLER     SDIO0_UDMA_IRQ_IRQHandler             /* 114: Interrupt 114 */
    DECLARE_INT_HANDLER     HS_SDIO0_SDIO_IRQ_IRQHandler             /* 115: Interrupt 115 */
    DECLARE_INT_HANDLER     HS_SDIO0_UDMA_IRQ_IRQHandler             /* 116: Interrupt 116 */
    DECLARE_INT_HANDLER     I3C0_I2C_INT_O_IRQHandler             /* 117: Interrupt 117 */
    DECLARE_INT_HANDLER     I3C0_UDMA_IRQ_IRQHandler             /* 118: Interrupt 118 */
    DECLARE_INT_HANDLER     MDIOS0_IRQHandler             /* 119: Interrupt 119 */
    DECLARE_INT_HANDLER     CORDIC0_IRQHandler             /* 120: Interrupt 120 */
    DECLARE_INT_HANDLER     SPDIFRX0_IRQHandler             /* 121: Interrupt 121 */
    DECLARE_INT_HANDLER     SWPMI0_IRQHandler             /* 122: Interrupt 122 */
    DECLARE_INT_HANDLER     CEC0_IRQHandler             /* 123: Interrupt 123 */
    DECLARE_INT_HANDLER     DFSDM0_IRQHandler             /* 124: Interrupt 124 */
    DECLARE_INT_HANDLER     CAPC0_IRQHandler             /* 125: Interrupt 125 */
    DECLARE_INT_HANDLER     RTC0_IRQHandler             /* 126: Interrupt 126 */
    DECLARE_INT_HANDLER     RTC1_IRQHandler             /* 127: Interrupt 127 */
    DECLARE_INT_HANDLER     ACC_UDMA0_IRQHandler             /* 128: Interrupt 128 */
    DECLARE_INT_HANDLER     FLT_MACC_UDMA_IRQHandler             /* 129: Interrupt 129 */
    DECLARE_INT_HANDLER     ACC_UDMA1_IRQHandler             /* 130: Interrupt 130 */
    DECLARE_INT_HANDLER     SYS_CACHE_IRQHandler             /* 131: Interrupt 131 */
    DECLARE_INT_HANDLER     ATB2AXI0_IRQHandler             /* 132: Interrupt 132 */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 134: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 135: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 136: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 137: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 138: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 139: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 140: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 141: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 142: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 143: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 144: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 145: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 146: Reserved */

    .option pop

    .size vector_base, . - vector_base
#endif

    .section .text.init
    .globl _start
    .type _start, @function

/**
 * Reset Handler called on controller reset
 */
_start:
    /* ===== Startup Stage 1 ===== */
    /* Disable Global Interrupt */
    csrc CSR_MSTATUS, MSTATUS_MIE

        /* If SMP_CPU_CNT is not defined,
     * assume that only 1 core is allowed to run,
     * the core hartid is defined via BOOT_HARTID.
     * other harts if run to here, just do wfi in __amp_wait
     */
#ifndef SMP_CPU_CNT
    /* take bit 0-7 for hart id in a local cluster */
    csrr a0, CSR_MHARTID
    andi a0, a0, 1
    /* BOOT_HARTID is configurable in Makefile via BOOT_HARTID variable */
    li a1, BOOT_HARTID
    bne a0, a1, __amp_wait
#endif

    /* Initialize GP and TP and jump table base when zcmt enabled */
    .option push
    .option norelax
    la gp, __global_pointer$
    la tp, __tls_base
#if defined(__riscv_zcmt)
    la t0, __jvt_base$
    csrw CSR_JVT, t0
#endif
    .option pop

/* TODO if don't have SMP, you can remove the SMP_CPU_CNT related code */
#if defined(SMP_CPU_CNT) && (SMP_CPU_CNT > 1)
    /* Set correct sp for each cpu
     * each stack size is __STACK_SIZE
     * defined in linker script */
    lui t0, %hi(__STACK_SIZE)
    addi t0, t0, %lo(__STACK_SIZE)
    la sp, _sp
    csrr a0, CSR_MHARTID
    andi a0, a0, 0x1
    li a1, 0
1:
    beq a0, a1, 2f
    sub sp, sp, t0
    addi a1, a1, 1
    j 1b
2:
#else
    /* Set correct sp for current cpu */
    la sp, _sp
#endif

#if !(defined(CPU_SERIES) && CPU_SERIES == 100)
    /*
     * Set the the NMI base mnvec to share
     * with mtvec by setting CSR_MMISC_CTL
     * bit 9 NMI_CAUSE_FFF to 1
     */
    li t0, MMISC_CTL_NMI_CAUSE_FFF
    csrs CSR_MMISC_CTL, t0

    /*
     * Enable Zc feature when compiled zcmp & zcmt
     */
    li t0, MMISC_CTL_ZC
#if defined(__riscv_zcmp) || defined(__riscv_zcmt)
    csrs CSR_MMISC_CTL, t0
#else
    csrc CSR_MMISC_CTL, t0
#endif
#endif

    /*
     * Set Exception Entry MTVEC to early_exc_entry
     * Due to settings above, Exception and NMI
     * will share common entry.
     * This early_exc_entry is only used during early
     * boot stage before main
     * Set default interrupt mode to CLINT interrupt mode
     */
    la t0, early_exc_entry
    csrw CSR_MTVEC, t0

    /* ===== Startup Stage 2 ===== */

    /* Enable FPU and Vector Unit if f/d/v exist in march */
#if defined(__riscv_flen) && __riscv_flen > 0
    /* Enable FPU, and set state to initial */
    li t0, MSTATUS_FS
    csrc mstatus, t0
    li t0, MSTATUS_FS_INITIAL
    csrs mstatus, t0
#endif

#if defined(__riscv_vector)
    /* Enable Vector, and set state to initial */
    li t0, MSTATUS_VS
    csrc mstatus, t0
    li t0, MSTATUS_VS_INITIAL
    csrs mstatus, t0
#endif

    /* TODO: Enable I/D Cache if present determined by cpufeature.h */
    /* This should be only used by nuclei_gen which generate a correct cpufeature.h */
    /* We use CPU_ISA macro to determine whether this cpufeature.h is generated or hand written */
    /* This is used to speedup data loading */
#if !defined(SMP_CPU_CNT)
#ifdef CPU_ISA
#ifndef CFG_HAS_ECC
    /* Only enable i/dcache when ecc not present */
#ifdef CFG_HAS_ICACHE
    csrsi CSR_MCACHE_CTL, MCACHE_CTL_IC_EN
#endif
#ifdef CFG_HAS_DCACHE
    li t0, MCACHE_CTL_DC_EN
    csrs CSR_MCACHE_CTL, t0
#endif
#endif
#endif
#endif

    /* Enable mcycle and minstret counter */
    csrci CSR_MCOUNTINHIBIT, 0x5

#if defined(SMP_CPU_CNT) && (SMP_CPU_CNT > 1)
    csrr a0, CSR_MHARTID
    andi a0, a0, 0x1
    li a1, BOOT_HARTID
    bne a0, a1, __skip_init
#endif

    .size _start, . - _start

.type __init_common, @function
__init_common:
    /* ===== Startup Stage 3 ===== */
    /*
     * Load text section from CODE ROM to CODE RAM
     * when text LMA is different with VMA
     */
    la a0, _text_lma
    la a1, _text
    /* If text LMA and VMA are equal
     * then no need to copy text section */
    beq a0, a1, 2f
    la a2, _etext
    bgeu a1, a2, 2f

1:
    /* Load code section if necessary */
    lw t0, (a0)
    sw t0, (a1)
    addi a0, a0, 4
    addi a1, a1, 4
    bltu a1, a2, 1b
    /* execute fence.i to make sure cpu can see updated code */
    fence.i
2:
    /* Load data section */
    la a0, _data_lma
    la a1, _data
    /* If data vma=lma, no need to copy */
    beq a0, a1, 2f
    la a2, _edata
    bgeu a1, a2, 2f
1:
    lw t0, (a0)
    sw t0, (a1)
    addi a0, a0, 4
    addi a1, a1, 4
    bltu a1, a2, 1b
#if !(defined(CFG_SIMULATION_BSSZERO) && CFG_SIMULATION_BSSZERO == 0)
2:
    /* Clear bss section */
    la a0, __bss_start
    la a1, _end
    bgeu a0, a1, 2f
1:
    sw zero, (a0)
    addi a0, a0, 4
    bltu a0, a1, 1b
#endif
2:

    .size __init_common, . - __init_common

.globl _start_premain
.type _start_premain, @function
_start_premain:
    /*
     * Call vendor defined SystemInit to
     * initialize the micro-controller system
     * SystemInit will just be called by boot cpu
     */
    call SystemInit

    /*
     * Call C/C++ constructor start up code,
     * __libc_fini is defined in linker script,
     * so register_fini function will be called
     * and will run atexit (__libc_fini_array)
     * to do previous call atexit function
     */
    call __libc_init_array

    .size _start_premain, . - _start_premain

.type __skip_init, @function
__skip_init:
    /* Sync all harts at this function */
    call __sync_harts

    /* do pre-init steps before main */
    /* _premain_init will be called by each cpu
     * please make sure the implementation of __premain_int
     * considered this
     * it will update mtvec according to eclic present or not
     * mtvec will set to exc_entry
     */
    call _premain_init

#if !(defined(CPU_SERIES) && CPU_SERIES == 100)
    /* BPU cold bringup need time, so enable BPU before enter to main */
    li t0, MMISC_CTL_BPU
    csrs CSR_MMISC_CTL, t0
#endif

    // Interrupt is still disabled here
    /* ===== Call SMP Main Function  ===== */
    /* argc = argv = 0 */
    li a0, 0
    li a1, 0
#if defined(SMP_CPU_CNT) && (SMP_CPU_CNT > 1)
/* The weak implementation of smp_main is in this file */
    call smp_main
#else
#ifdef RTOS_RTTHREAD
    // Call entry function when using RT-Thread
#ifdef SMODE_RTOS
    call main_entry
#else
    call entry
#endif
#else
    call main
#endif
#endif
    /* do post-main steps after main
     * this function will be called by each cpu */
    call _postmain_fini

    .size __skip_init, . - __skip_init

.type __amp_wait, @function
__amp_wait:
1:
    wfi
    j 1b

    .size __amp_wait, . - __amp_wait

#if defined(SMP_CPU_CNT) && (SMP_CPU_CNT > 1)
/*
 * You can re-implement smp_main function in your code
 * to do smp boot process and handle multi harts
 */
.weak smp_main
.type smp_main, @function
smp_main:
    addi sp, sp, -2*REGBYTES
    STORE ra, 0*REGBYTES(sp)
    /* only boot hart goto main, other harts do wfi */
    csrr t0, CSR_MHARTID
    andi t0, t0, 0x1
    li t1, BOOT_HARTID
    beq t0, t1, 2f
1:
    wfi
    j 1b
2:
#ifdef RTOS_RTTHREAD
    // Call entry function when using RT-Thread
#ifdef SMODE_RTOS
    call main_entry
#else
    call entry
#endif
#else
    call main
#endif
    LOAD ra, 0*REGBYTES(sp)
    addi sp, sp, 2*REGBYTES
    ret

    .size smp_main, . - smp_main
#endif

/* Early boot exception entry before main */
.align 6
.global early_exc_entry
.type early_exc_entry, @function
early_exc_entry:
    wfi
    j early_exc_entry

    .size early_exc_entry, . - early_exc_entry
