/******************************************************************************
 * @file     t0.h
 * @brief    NMSIS Core Peripheral Access Layer Header File for
 *           t0 SoC
 * @version  V1.00
 * @date     22. Nov 2019
 ******************************************************************************/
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
#ifndef __T0_H__
#define __T0_H__

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

/** @addtogroup Nuclei
  * @{
  */

/** @addtogroup t0
  * @{
  */

/** @addtogroup Configuration_of_NMSIS
  * @{
  */
#include "cpufeature.h"
/** \brief SoC Download mode definition */
typedef enum {
    DOWNLOAD_MODE_FLASHXIP = 0,         /*!< Flashxip download mode */
    DOWNLOAD_MODE_FLASH = 1,            /*!< Flash download mode */
    DOWNLOAD_MODE_ILM = 2,              /*!< ilm download mode */
    DOWNLOAD_MODE_DDR = 3,              /*!< ddr download mode */
    DOWNLOAD_MODE_MAX,
} DownloadMode_Type;

/** \brief CPU Hart ID Information */
typedef union  HartID_Info {
  struct {
    volatile  uint32_t  core_id : 1;                  /*!< core ids */
    volatile  uint32_t  processor_id : 9;             /*!< processor id */
    volatile  uint32_t  RECV : 22;                     /*!< reserved */
  }b;
  volatile uint32_t d;
} HartID_Info_Typedef;

/** @addtogroup Peripheral_interrupt_number_definition
  * @{
  */
/* =========================================================================================================================== */
/* ================                                Interrupt Number Definition                                ================ */
/* =========================================================================================================================== */

/* evalsoc's External IRQn ID is from the hard-wired persperctive, which has an offset mapped to the ECLIC IRQn.
   eg.: uart0's external interrupt id in evalsoc is 32, while its ECLIC IRQn is 51 */
#define SOC_EXTERNAL_MAP_TO_ECLIC_IRQn_OFFSET      19
/* get evalsoc's External IRQn from ECLIC external IRQn which indexs from 19 */
#define IRQn_MAP_TO_EXT_ID(IRQn)                   (IRQn - SOC_EXTERNAL_MAP_TO_ECLIC_IRQn_OFFSET)


typedef enum IRQn
{
/* =======================================  Nuclei Core Specific Interrupt Numbers  ======================================== */

    Reserved0_IRQn            =   0,              /*!<  Internal reserved */
    Reserved1_IRQn            =   1,              /*!<  Internal reserved */
    Reserved2_IRQn            =   2,              /*!<  Internal reserved */
    SysTimerSW_IRQn           =   3,              /*!<  System Timer SW interrupt */
    Reserved3_IRQn            =   4,              /*!<  Internal reserved */
    Reserved4_IRQn            =   5,              /*!<  Internal reserved */
    Reserved5_IRQn            =   6,              /*!<  Internal reserved */
    SysTimer_IRQn             =   7,              /*!<  System Timer Interrupt */
    Reserved6_IRQn            =   8,              /*!<  Internal reserved */
    Reserved7_IRQn            =   9,              /*!<  Internal reserved */
    Reserved8_IRQn            =  10,              /*!<  Internal reserved */
    Reserved9_IRQn            =  11,              /*!<  Internal reserved */
    Reserved10_IRQn           =  12,              /*!<  Internal reserved */
    Reserved11_IRQn           =  13,              /*!<  Internal reserved */
    Reserved12_IRQn           =  14,              /*!<  Internal reserved */
    Reserved13_IRQn           =  15,              /*!<  Internal reserved */
    Reserved14_IRQn           =  16,              /*!<  Internal reserved */
    Reserved15_IRQn           =  17,              /*!<  Internal reserved */
    Reserved16_IRQn           =  18,              /*!<  Internal reserved */

/* ===========================================  t0 Specific Interrupt Numbers  ========================================= */
/* ToDo: add here your device specific external interrupt numbers. 19~1023 is reserved number for user. Maxmum interrupt supported
         could get from clicinfo.NUM_INTERRUPT. According the interrupt handlers defined in startup_Device.s
         eg.: Interrupt for Timer#1       eclic_tim1_handler   ->   TIM1_IRQn */

    INTER_CORE_IRQn                   = 19,
    ADC_IRQn                   = 20,
    DAC_IRQn                   = 21,
    COMP_IRQn                   = 22,
    USART0_IRQn                   = 23,
    USART1_IRQn                   = 24,
    USART2_IRQn                   = 25,
    USART3_IRQn                   = 26,
    USART4_IRQn                   = 27,
    USART5_IRQn                   = 28,
    USART6_IRQn                   = 29,
    USART7_IRQn                   = 30,
    USART8_IRQn                   = 31,
    USART9_IRQn                   = 32,
    USART10_IRQn                   = 33,
    USART11_IRQn                   = 34,
    USART12_IRQn                   = 35,
    I2C0_IRQn                   = 36,
    I2C1_IRQn                   = 37,
    I2C2_IRQn                   = 38,
    I2C3_IRQn                   = 39,
    QSPI_XIP0_FRTDEC_IRQn                   = 40,
    QSPI_XIP2_FRTDEC_IRQn                   = 41,
    QSPI_XIP0_IRQn                   = 42,
    QSPI_XIP1_IRQn                   = 43,
    QSPI_XIP2_IRQn                   = 44,
    QSPI3_IRQn                   = 45,
    QSPI4_IRQn                   = 46,
    QSPI5_IRQn                   = 47,
    QSPI6_IRQn                   = 48,
    XKAN0_IRQn                   = 49,
    XKAN1_IRQn                   = 50,
    XKAN2_IRQn                   = 51,
    SAI0_SAI0_A_INTR_IRQn                   = 52,
    SAI0_SAI0_B_INTR_IRQn                   = 53,
    SAI0_SAI1_A_INTR_IRQn                   = 54,
    SAI0_SAI1_B_INTR_IRQn                   = 55,
    SAI0_SAI2_A_INTR_IRQn                   = 56,
    SAI0_SAI2_B_INTR_IRQn                   = 57,
    SAI0_SAI3_A_INTR_IRQn                   = 58,
    SAI0_SAI3_B_INTR_IRQn                   = 59,
    ADVANCED_TIMER0_IRQn                   = 60,
    ADVANCED_TIMER1_IRQn                   = 61,
    ADVANCED_TIMER2_IRQn                   = 62,
    ADVANCED_TIMER3_IRQn                   = 63,
    ADVANCED_TIMER4_IRQn                   = 64,
    ADVANCED_TIMER5_IRQn                   = 65,
    ADVANCED_TIMER6_IRQn                   = 66,
    ADVANCED_TIMER7_IRQn                   = 67,
    ADVANCED_TIMER8_IRQn                   = 68,
    ADVANCED_TIMER9_IRQn                   = 69,
    ADVANCED_TIMER10_IRQn                   = 70,
    ADVANCED_TIMER11_IRQn                   = 71,
    ADVANCED_TIMER12_IRQn                   = 72,
    ADVANCED_TIMER13_IRQn                   = 73,
    ADVANCED_TIMER14_IRQn                   = 74,
    ADVANCED_TIMER15_IRQn                   = 75,
    LGPIO0_IRQn                   = 76,
    DISP0_IRQn                   = 77,
    DCMI0_IRQn                   = 78,
    G2D0_IRQn                   = 79,
    JPEG0_IRQn                   = 80,
    NACC0_IRQn                   = 81,
    FILTER0_IRQn                   = 82,
    FLT_MACC0_IRQn                   = 83,
    FFT0_IRQn                   = 84,
    XEC_GEN20_IRQn                   = 85,
    XEC_GEN21_IRQn                   = 86,
    XUC0_IRQn                   = 87,
    USB_TOP0_IRQn                   = 88,
    ddr_top0_DDR_DFS_REQ_INT_IRQn                   = 89,
    ddr_top0_DDR_DERATE_TEMP_LIM_INT_IRQn                   = 90,
    ddr_top0_DDR_ECC_CORR_ERR_INT_IRQn                   = 91,
    ddr_top0_DDR_ECC_UNCORR_ERR_INT_IRQn                   = 92,
    ddr_top0_DDR_DQS_ERR_INT_IRQn                   = 93,
    BASIC_TIMER0_IRQn                   = 94,
    CORE0_PPI_HOST_0_IRQ_IRQn                   = 95,
    CORE0_PPI_HOST_0_SEC_IRQ_IRQn                   = 96,
    CORE0_PPI_HOST_1_IRQ_IRQn                   = 97,
    CORE0_PPI_HOST_1_SEC_IRQ_IRQn                   = 98,
    CORE0_PPI_HOST_2_IRQ_IRQn                   = 99,
    CORE0_PPI_HOST_2_SEC_IRQ_IRQn                   = 100,
    CORE0_PPI_HOST_3_IRQ_IRQn                   = 101,
    CORE0_PPI_HOST_3_SEC_IRQ_IRQn                   = 102,
    CORE0_PPI_INTERNAL_INTR_IRQ_IRQn                   = 103,
    HSM_UDMA_IRQn                   = 104,
    BROM_IRQn                   = 105,
    TRNG0_IRQn                   = 106,
    ACRYP0_IRQn                   = 107,
    CRYP0_IRQn                   = 108,
    HASH0_IRQn                   = 109,
    WWDG0_IRQn                   = 110,
    WWDG1_IRQn                   = 111,
    SYS_UDMA_IRQn                   = 112,
    SDIO0_SDIO_IRQ_IRQn                   = 113,
    SDIO0_UDMA_IRQ_IRQn                   = 114,
    HS_SDIO0_SDIO_IRQ_IRQn                   = 115,
    HS_SDIO0_UDMA_IRQ_IRQn                   = 116,
    I3C0_I2C_INT_O_IRQn                   = 117,
    I3C0_UDMA_IRQ_IRQn                   = 118,
    MDIOS0_IRQn                   = 119,
    CORDIC0_IRQn                   = 120,
    SPDIFRX0_IRQn                   = 121,
    SWPMI0_IRQn                   = 122,
    CEC0_IRQn                   = 123,
    DFSDM0_IRQn                   = 124,
    CAPC0_IRQn                   = 125,
    RTC0_IRQn                   = 126,
    RTC1_IRQn                   = 127,
    ACC_UDMA0_IRQn                   = 128,
    FLT_MACC_UDMA_IRQn                   = 129,
    ACC_UDMA1_IRQn                   = 130,
    SYS_CACHE_IRQn                   = 131,
    ATB2AXI0_IRQn                   = 132,
    Reserved17_IRQn  =  133,           /*!<  Internal reserved */
    Reserved18_IRQn  =  134,           /*!<  Internal reserved */
    Reserved19_IRQn  =  135,           /*!<  Internal reserved */
    Reserved20_IRQn  =  136,           /*!<  Internal reserved */
    Reserved21_IRQn  =  137,           /*!<  Internal reserved */
    Reserved22_IRQn  =  138,           /*!<  Internal reserved */
    Reserved23_IRQn  =  139,           /*!<  Internal reserved */
    Reserved24_IRQn  =  140,           /*!<  Internal reserved */
    Reserved25_IRQn  =  141,           /*!<  Internal reserved */
    Reserved26_IRQn  =  142,           /*!<  Internal reserved */
    Reserved27_IRQn  =  143,           /*!<  Internal reserved */
    Reserved28_IRQn  =  144,           /*!<  Internal reserved */
    Reserved29_IRQn  =  145,           /*!<  Internal reserved */

    SOC_INT_MAX,

    PLIC_INT0_IRQn           = 0,
    PLIC_INT1_IRQn           = 1,
    PLIC_INT2_IRQn           = 2,
    PLIC_INT3_IRQn           = 3,
    PLIC_INT4_IRQn           = 4,
    PLIC_INT5_IRQn           = 5,
    PLIC_INT6_IRQn           = 6,
    PLIC_INT7_IRQn           = 7,
    PLIC_INT8_IRQn           = 8,
    PLIC_INT9_IRQn           = 9,
    PLIC_INT10_IRQn           = 10,
    PLIC_INT11_IRQn           = 11,
    PLIC_INT12_IRQn           = 12,
    PLIC_INT13_IRQn           = 13,
    PLIC_INT14_IRQn           = 14,
    PLIC_INT15_IRQn           = 15,
    PLIC_INT16_IRQn           = 16,
    PLIC_INT17_IRQn           = 17,
    PLIC_INT18_IRQn           = 18,
    PLIC_INT19_IRQn           = 19,
    PLIC_INT20_IRQn           = 20,
    PLIC_INT21_IRQn           = 21,
    PLIC_INT22_IRQn           = 22,
    PLIC_INT23_IRQn           = 23,
    PLIC_INT24_IRQn           = 24,
    PLIC_INT25_IRQn           = 25,
    PLIC_INT26_IRQn           = 26,
    PLIC_INT27_IRQn           = 27,
    PLIC_INT28_IRQn           = 28,
    PLIC_INT29_IRQn           = 29,
    PLIC_INT30_IRQn           = 30,
    PLIC_INT31_IRQn           = 31,
    PLIC_INT32_IRQn           = 32,
    PLIC_INT33_IRQn           = 33,
    PLIC_INT34_IRQn           = 34,
    PLIC_INT35_IRQn           = 35,
    PLIC_INT36_IRQn           = 36,
    PLIC_INT37_IRQn           = 37,
    PLIC_INT38_IRQn           = 38,
    PLIC_INT39_IRQn           = 39,
    PLIC_INT40_IRQn           = 40,
    PLIC_INT41_IRQn           = 41,
    PLIC_INT42_IRQn           = 42,
    PLIC_INT43_IRQn           = 43,
#if defined(CFG_IRQ_NUM)
    PLIC_INIT_MAX             = CFG_IRQ_NUM + 1,
#else
    PLIC_INIT_MAX,
#endif

} IRQn_Type;
/**
  * @}
  */

/** @addtogroup Exception_Code_Definition
  * @{
  */
/* =========================================================================================================================== */
/* ================                                  Exception Code Definition                                ================ */
/* =========================================================================================================================== */

typedef enum EXCn {
/* =======================================  Nuclei N/NX Specific Exception Code  ======================================== */
    InsUnalign_EXCn          =   0,              /*!<  Instruction address misaligned */
    InsAccFault_EXCn         =   1,              /*!<  Instruction access fault */
    IlleIns_EXCn             =   2,              /*!<  Illegal instruction */
    Break_EXCn               =   3,              /*!<  Beakpoint */
    LdAddrUnalign_EXCn       =   4,              /*!<  Load address misaligned */
    LdFault_EXCn             =   5,              /*!<  Load access fault */
    StAddrUnalign_EXCn       =   6,              /*!<  Store or AMO address misaligned */
    StAccessFault_EXCn       =   7,              /*!<  Store or AMO access fault */
    UmodeEcall_EXCn          =   8,              /*!<  Environment call from User mode */
    MmodeEcall_EXCn          =  11,              /*!<  Environment call from Machine mode */
    NMI_EXCn                 = 0xfff,            /*!<  NMI interrupt */
} EXCn_Type;

/* =========================================================================================================================== */
/* ================                           Processor and Core Peripheral Section                           ================ */
/* =========================================================================================================================== */

/* ToDo: set the defines according your Device */
/* ToDo: define the correct core revision */
#if __riscv_xlen == 32

#ifndef __NUCLEI_CORE_REV
#define __NUCLEI_N_REV            0x0104    /*!< Core Revision r1p4 */
#else
#define __NUCLEI_N_REV            __NUCLEI_CORE_REV
#endif
typedef uint32_t addr_xlen   ;

#elif __riscv_xlen == 64

#ifndef __NUCLEI_CORE_REV
#define __NUCLEI_NX_REV           0x0100    /*!< Core Revision r1t0 */
#else
#define __NUCLEI_NX_REV           __NUCLEI_CORE_REV
#endif
typedef uint64_t addr_xlen   ;
#endif /* __riscv_xlen == 64 */

extern volatile HartID_Info_Typedef hart_id;
/* ToDo: define the correct core features for the  */
#define __ECLIC_PRESENT           1                     /*!< Set to 1 if ECLIC is present */
#define __ECLIC_BASEADDR          0xf90020000ULL  /*!< Set to ECLIC baseaddr of your device */
#define __ECLIC_INTNUM              (CFG_IRQ_NUM + SOC_EXTERNAL_MAP_TO_ECLIC_IRQn_OFFSET)


#define __PLIC_PRESENT            1                     /*!< Set to 1 if PLIC is present */
#define __PLIC_BASEADDR           0xf94000000ULL  /*!< Set to PLIC baseaddr of your device */
#define __PLIC_INTNUM             (CFG_IRQ_NUM + 1)

#define __SYSTIMER_PRESENT        1                     /*!< Set to 1 if System Timer is present */
#define __SYSTIMER_BASEADDR       0xf90030000ULL  /*!< Set to SysTimer baseaddr of your device */
// #define  __SYSTIMER_HARTID        0

#define __CLUSTER_IDU_PRESENT     1                       /*!< Set to 1 if cluster idu Unit is present */
#define __CLUSTER_IDU_BASEADDR    0xf90050000ULL /*!< Set to cluster idu baseaddr of your device */
#define __SMP_BASEADDR            0xf90040000ULL   /*!< Set to cluster Cache baseaddr of your device */
#define __SMP_DMA_ADDR_OFFSET     0x10000
#define __PPI_BASE_ADDR           0xf99f00000
/*!< Set to 0, 1, or 2, 0 not present, 1 single floating point unit present, 2 double floating point unit present */
#if !defined(__riscv_flen)
#define __FPU_PRESENT             0
#elif __riscv_flen == 32
#define __FPU_PRESENT             1
#else
#define __FPU_PRESENT             2
#endif

/* __riscv_bitmanip/__riscv_dsp/__riscv_vector is introduced
 * in nuclei gcc 10.2 when b/p/v extension compiler option is selected.
 * For example:
 * -march=rv32imacb -mabi=ilp32 : __riscv_bitmanip macro will be defined
 * -march=rv32imacp -mabi=ilp32 : __riscv_dsp macro will be defined
 * -march=rv64imacv -mabi=lp64 : __riscv_vector macro will be defined
 */
#if defined(__riscv_bitmanip)
#define __BITMANIP_PRESENT        1                     /*!< Set to 1 if Bitmainpulation extension is present */
#else
#define __BITMANIP_PRESENT        0                     /*!< Set to 1 if Bitmainpulation extension is present */
#endif
#if defined(__riscv_dsp)
#define __DSP_PRESENT             1                     /*!< Set to 1 if Partial SIMD(DSP) extension is present */
#else
#define __DSP_PRESENT             0                     /*!< Set to 1 if Partial SIMD(DSP) extension is present */
#endif
#if defined(__riscv_vector)
#define __VECTOR_PRESENT          1                     /*!< Set to 1 if Vector extension is present */
#else
#define __VECTOR_PRESENT          0                     /*!< Set to 1 if Vector extension is present */
#endif

#define __PMP_PRESENT             1                     /*!< Set to 1 if PMP is present */
#define __PMP_ENTRY_NUM           8               /*!< Set to 8 or 16, the number of PMP entries */

#define __ICACHE_PRESENT          1                  /*!< Set to 1 if I-Cache is present */

#define __DCACHE_PRESENT          1                  /*!< Set to 1 if D-Cache is present */
#define __CCM_PRESENT           1                       /*!< Set to 1 if Cache Control and Mantainence Unit is present */
#define __Vendor_SysTickConfig    0                            /*!< Set to 1 if different SysTick Config is used */
#define __Vendor_EXCEPTION        0                            /*!< Set to 1 if vendor exception hander is present */

// CPU IREGION Private Peripherals Offset against IREGION base specified by mirgb_info CSR
// These offset information can be found in selected cpu series databook's IREGION section.
// mirgb_info CSR can be found in Nuclei RISC-V ISA Spec
// You can also probe the cpu information using the general application/baremetal/cpuinfo case
// You can find the offset macros(IREGION_*_OFS) in riscv_encoding.h via search IREGION Offsets

// NORMAL CPU Configuration: From Nuclei SDK 0.6.0, we recommend you to update the CPU configuration macros defined in cpufeature.h
// Please don't modify the macros below directly

// NOTE: We use macros defined in cpufeature.h
// WARNING: Please dont modify macros directly below, you can change in cpufeature.h

// CPU Series and Version Configuration
// To set CPU REV and SERIES, just define CFG_CPU_VER/CFG_CPU_SERIES macros in cpufeature.h
#define __NUCLEI_CPU_REV            CFG_CPU_VER           /*!< Nuclei CPU Core Revision, version X.Y.Z, this is for the CPU Core Version, you get from Nuclei, eg. N300 v3.10.1, it should be 0x030A01 */
#define __NUCLEI_CPU_SERIES         CFG_CPU_SERIES        /*!< Nuclei CPU Series, such as 200/300/600/900, eg. 900 will be 0x0900 */

// CPU IREGION Base Address
// To set IREGION base, just define macro CFG_IREGION_BASE_ADDR in cpufeature.h
#ifndef CFG_IREGION_BASE_ADDR
// it is defined in system_evalsoc.c, you should not use this variable CpuIRegionBase
// SystemIRegionInfo variable in previous release is removed, you should avoid to use it
// you should use macro __IREGION_BASEADDR defined in evalsoc.h
extern volatile unsigned long CpuIRegionBase;
#define CPU_IREGION_BASE            CpuIRegionBase
#else
#define CPU_IREGION_BASE            CFG_IREGION_BASE_ADDR
#endif
#define __IREGION_BASEADDR          (CPU_IREGION_BASE)
#define __IINFO_BASEADDR            (__IREGION_BASEADDR + IREGION_IINFO_OFS)
#define __IINFO_MPASIZE_OFS         0
#define __IINFO_MPASIZE_ADDR        (__IINFO_BASEADDR + __IINFO_MPASIZE_OFS)
#define __SMPCC_BASEADDR            (__IREGION_BASEADDR + IREGION_SMP_OFS)



#ifndef __HARTID_OFFSET
/**
 * If your hart index is different to your hartid, you must define this __HARTID_OFFSET macro.
 * For example, if your cpu has 4 harts, and hartid start from 3, so the __HARTID_OFFSET should set to 3.
 * Which means hartid 3-6 means hart index 0-3, this is useful for the timer software interrupt and timer interrupt trigger register location
 */
#define __HARTID_OFFSET             4
#endif

/* Define boot hart id */
#ifndef BOOT_HARTID
/**
 * Choosen boot hart id in current cluster when in soc system, need to align with the value defined in startup_<Device>.S,
 * should start from 0, taken the mhartid bit 0-7 value
 */
#define BOOT_HARTID                 0
#endif

#define CFG_SOC_CLUSTERID_OFS        1
#define CFG_SOC_LOCAL_HARTID_MASK      (((1 << CFG_SOC_CLUSTERID_OFS) - 1) & 0x7FF)

#define __SMPCC_BASEADDR            (__IREGION_BASEADDR + IREGION_SMP_OFS)
/** @} */ /* End of group Configuration_of_NMSIS */

#include <nmsis_core.h>                            /*!< Nuclei N/NX class processor and core peripherals */
/* ToDo: include your system_t0.h file
         replace 'Device' with your device name */
#include "system_t0.h"                    /*!< t0 System */

/* ========================================  Start of section using anonymous unions  ======================================== */
#if   defined (__GNUC__)
  /* anonymous unions are enabled by default */
#else
  #warning Not supported compiler type
#endif

#define RTC_FREQ 32768

#define SOC_TIMER_FREQ RTC_FREQ
/* =========================================================================================================================== */
/* ================                            Device Specific Peripheral Section                             ================ */
/* =========================================================================================================================== */

/** @addtogroup Device_Peripheral_peripherals
  * @
  */

/****************************************************************************
 * TODO: Platform definitions
 *****************************************************************************/

#define SOC_ECLIC_NUM_INTERRUPTS    128

#define SOC_MTIMER_HANDLER          eclic_mtip_handler
#define SOC_SOFTINT_HANDLER         eclic_msip_handler

#define GPIO_BIT_ALL_ZERO           (0x0)
#define GPIO_BIT_ALL_ONE            (0xFFFFFFFF)

/* enum definitions */
typedef enum {
    DISABLE = 0,
    ENABLE = !DISABLE
} EventStatus, ControlStatus, FunctionalState;

typedef enum {
    FALSE = 0,
    TRUE = !FALSE
} BOOL;

typedef enum {
    RESET = 0,
    SET = 1,
    MAX = 0X7FFFFFFF
} FlagStatus;

typedef enum {
    ERROR = 0,
    SUCCESS = !ERROR
} ErrStatus;

/**
  * \brief  UDMA PeriphCfg Structure definition
  */
typedef struct {
    __IOM uint32_t RX_SADDR;                /*!< RX CHannel UDMA Transfer Address of Associated Buffer */
    __IOM uint32_t RX_SIZE;                 /*!< RX CHannel UDMA Transfer Size of Buffer */
    __IOM uint32_t RX_CFG;                  /*!< RX CHannel UDMA Transfer Configuration */
    __IOM uint32_t TX_SADDR;                /*!< TX CHannel UDMA Transfer Address of Associated Buffer */
    __IOM uint32_t TX_SIZE;                 /*!< TX CHannel UDMA Transfer Size of Buffer */
    __IOM uint32_t TX_CFG;                  /*!< TX CHannel UDMA Transfer Configuration */
    __IOM uint32_t CMD_SADDR;               /*!< TX CHannel UDMA Transfer Address of Associated Buffer */
    __IOM uint32_t CMD_SIZE;                /*!< TX CHannel UDMA Transfer Size of Buffer */
    __IOM uint32_t CMD_CFG;                 /*!< TX CHannel UDMA Transfer Configuration */
} UDMA_PeriphCfg_TypeDef;

/**
  * \brief  UDMA PeriphCfg Structure definition
  */
typedef struct {
    __IOM uint32_t RX_SADDR_H;                /*!< RX CHannel UDMA Transfer High 32bit Address of Associated Buffer */
    __IOM uint32_t TX_SADDR_H;                /*!< TX CHannel UDMA Transfer High 32bit Address of Associated Buffer */
    __IOM uint32_t CMD_SADDR_H;               /*!< CMD CHannel UDMA Transfer High 32bit Address of Associated Buffer */
} UDMA_PeriphCfg_CMD_Hi_TypeDef;

/**
  * \brief  UDMA PeriphCfg Structure definition
  */
typedef struct {
    __IOM uint32_t RX_SADDR_H;                /*!< RX CHannel UDMA Transfer High 32bit Address of Associated Buffer */
    __IOM uint32_t TX_SADDR_H;                /*!< TX CHannel UDMA Transfer High 32bit Address of Associated Buffer */
} UDMA_PeriphCfg_Hi_TypeDef;

typedef struct {
    volatile uint32_t rx_saddr;   /**< RX CHannel uDMA transfer address of associated buffer */
    volatile uint32_t rx_size;    /**< RX CHannel uDMA transfer size of buffer */
    volatile uint32_t rx_cfg;     /**< RX CHannel uDMA transfer configuration */
    volatile uint32_t tx_saddr;   /**<  TX CHannel uDMA transfer address of associated buffer */
    volatile uint32_t tx_size;    /**<  TX CHannel uDMA transfer size of buffer */
    volatile uint32_t tx_cfg;     /**<  TX CHannel uDMA transfer configuration */
    volatile uint32_t cmd_saddr;  /**<  TX CHannel uDMA transfer address of associated buffer */
    volatile uint32_t cmd_size;   /**<  TX CHannel uDMA transfer size of buffer */
    volatile uint32_t cmd_cfg;    /**<  TX CHannel uDMA transfer configuration */
} udma_core_t;

typedef struct {
    __IOM uint32_t CMD_SADDR;   /**< cmd UDMA buffer transfer address register, offset: 0x10 */
    __IOM uint32_t CMD_SIZE;    /**< cmd UDMA buffer transfer size register, offset: 0x14 */
    __IOM uint32_t CMD_CFG;     /**< cmd UDMA transfer configuration register, offset: 0x18 */
} cmd_t;

typedef enum {
    RX_CHANNEL      = 0,
    TX_CHANNEL      = 1,
    COMMAND_CHANNEL = 2
} udma_channel_e;

/* ----------------------------------------------------------------------------
   -- UDMA Common Register Masks
   ---------------------------------------------------------------------------- */

/*!
 * @addtogroup UDMA_Register_Masks UDMA Register Masks
 * @
 */
/*! @name RX_SADDR - RX TX UDMA buffer transfer address register */

/**
  * @brief UDMA (UDMA)
  */
typedef struct {
    __IOM uint32_t CG;
    __IOM uint32_t EVENTID;
} UDMA_TypeDef;

typedef struct {
    __IOM uint32_t MSRCADDR;
    __IOM uint32_t MDSTADDR;
    __IOM uint32_t MCTRL;
    __IOM uint32_t RPT;
    __IOM uint32_t MSIZE;
    __IOM uint32_t MSRCADDR_H;
    __IOM uint32_t MDSTADDR_H;
} UDMA_CHx_Cfg_TypeDef;

typedef struct {
    __IOM uint32_t MSRCADDR;
    __IOM uint32_t MDSTADDR;
    __IOM uint32_t MCTRL;
    __IOM uint32_t MSIZE;
    __IOM uint32_t MSRCADDR_H;
    __IOM uint32_t MDSTADDR_H;
} UDMA_PA_CHx_Cfg_TypeDef;

typedef struct {
    __IOM uint32_t CHX_IRQ_EN;
    __IOM uint32_t CHX_IRQ_STAT;
    __IOM uint32_t CHX_IRQ_CLR;
} UDMA_CHx_Irq_TypeDef;

/**
  * \brief  trng Register Structure definition
  */
typedef struct {
  __IOM uint32_t  IP_VER;                                   /*!< Offset: 0x0 RW IP VER Register */
  __IOM uint32_t  GIT_VER;                                  /*!< Offset: 0x4 RW GIT VER Register */
  __IOM uint32_t  CAP;                                      /*!< Offset: 0x8 RW CAP Register */
  __IOM uint32_t  CTRL;                                     /*!< Offset: 0xc RW CTRL Register */
  __IOM uint32_t  TIMER;                                    /*!< Offset: 0x10 RW TIMER Register */
  __IOM uint32_t  NOISRC_0;                                 /*!< Offset: 0x14 RW NOISRC 0 Register */
  __IOM uint32_t  NOISRC_1;                                 /*!< Offset: 0x18 RW NOISRC 1 Register */
  __IM  uint32_t  RESERVECD7[2];                            /*!< Offset: 0x1c RO RESERVECD7[2] Register */
  __IOM uint32_t  FIX_BIAS;                                 /*!< Offset: 0x24 RW FIX BIAS Register */
  __IOM uint32_t  PP_CTRL;                                  /*!< Offset: 0x28 RW PP CTRL Register */
  __IM  uint32_t  RESERVECD11[1];                           /*!< Offset: 0x2c RO RESERVECD11[1] Register */
  __IOM uint32_t  ST;                                       /*!< Offset: 0x30 RW ST Register */
  __IOM uint32_t  RCVE;                                     /*!< Offset: 0x34 RW RCVE Register */
  __IOM uint32_t  FATE;                                     /*!< Offset: 0x38 RW FATE Register */
  __IOM uint32_t  SWST;                                     /*!< Offset: 0x3c RW SWST Register */
  __IOM uint32_t  SWIN;                                     /*!< Offset: 0x40 RW SWIN Register */
  __IOM uint32_t  DAT_V_NF;                                 /*!< Offset: 0x44 RW DAT V NF Register */
  __IOM uint32_t  DAT_NF;                                   /*!< Offset: 0x48 RW DAT NF Register */
  __IOM uint32_t  DAT_V;                                    /*!< Offset: 0x4c RW DAT V Register */
  __IOM uint32_t  DAT;                                      /*!< Offset: 0x50 RW DAT Register */
  __IOM uint32_t  RISCV;                                    /*!< Offset: 0x54 RW RISCV Register */
  __IM  uint32_t  RESERVECD22[2];                           /*!< Offset: 0x58 RO RESERVECD22[2] Register */
  __IOM uint32_t  INTEN;                                    /*!< Offset: 0x60 RW INTEN Register */
  __IOM uint32_t  INTSRC;                                   /*!< Offset: 0x64 RW INTSRC Register */
  __IOM uint32_t  INTST;                                    /*!< Offset: 0x68 RW INTST Register */
  __IOM uint32_t  INTSET;                                   /*!< Offset: 0x6c RW INTSET Register */
  __IOM uint32_t  DBG_DAT_V;                                /*!< Offset: 0x70 RW DBG DAT V Register */
  __IOM uint32_t  DBG_DAT;                                  /*!< Offset: 0x74 RW DBG DAT Register */
  __IOM uint32_t  DBG_ST;                                   /*!< Offset: 0x78 RW DBG ST Register */
  __IOM uint32_t  DBG_HT_ST;                                /*!< Offset: 0x7c RW DBG HT ST Register */
  __IOM uint32_t  DBG_HT_ST_FIPS;                           /*!< Offset: 0x80 RW DBG HT ST FIPS Register */
  __IOM uint32_t  DBG_HT_ST_AIS;                            /*!< Offset: 0x84 RW DBG HT ST AIS Register */
  __IOM uint32_t  DBG_CTRL;                                 /*!< Offset: 0x88 RW DBG CTRL Register */
  __IOM uint32_t  DBG_HTINJ_FIPS;                           /*!< Offset: 0x8c RW DBG HTINJ FIPS Register */
  __IOM uint32_t  DBG_HTINJ_AIS;                            /*!< Offset: 0x90 RW DBG HTINJ AIS Register */
  __IM  uint32_t  RESERVECD37[3];                           /*!< Offset: 0x94 RO RESERVECD37[3] Register */
  __IOM uint32_t  HT_CTRL;                                  /*!< Offset: 0xa0 RW HT CTRL Register */
  __IOM uint32_t  BTPHDLEN;                                 /*!< Offset: 0xa4 RW BTPHDLEN Register */
  __IOM uint32_t  HT_WIN;                                   /*!< Offset: 0xa8 RW HT WIN Register */
  __IM  uint32_t  RESERVECD43[1];                           /*!< Offset: 0xac RO RESERVECD43[1] Register */
  __IOM uint32_t  HTTH_REPCNT;                              /*!< Offset: 0xb0 RW HTTH REPCNT Register */
  __IM  uint32_t  RESERVECD45[1];                           /*!< Offset: 0xb4 RO RESERVECD45[1] Register */
  __IOM uint32_t  HTTHLO_ADPPRP;                            /*!< Offset: 0xb8 RW HTTHLO ADPPRP Register */
  __IOM uint32_t  HTTHHI_ADPPRP;                            /*!< Offset: 0xbc RW HTTHHI ADPPRP Register */
  __IM  uint32_t  RESERVECD48[1];                           /*!< Offset: 0xc0 RO RESERVECD48[1] Register */
  __IOM uint32_t  HTTHLO_MONBIT;                            /*!< Offset: 0xc4 RW HTTHLO MONBIT Register */
  __IOM uint32_t  HTTHHI_MONBIT;                            /*!< Offset: 0xc8 RW HTTHHI MONBIT Register */
  __IM  uint32_t  RESERVECD51[6];                           /*!< Offset: 0xcc RO RESERVECD51[6] Register */
  __IOM uint32_t  HTTH_RUNS_1;                              /*!< Offset: 0xe4 RW HTTH RUNS 1 Register */
  __IOM uint32_t  HTTH_RUNS_2;                              /*!< Offset: 0xe8 RW HTTH RUNS 2 Register */
  __IOM uint32_t  HTTH_RUNS_3;                              /*!< Offset: 0xec RW HTTH RUNS 3 Register */
  __IOM uint32_t  HTTH_RUNS_4;                              /*!< Offset: 0xf0 RW HTTH RUNS 4 Register */
  __IOM uint32_t  HTTH_RUNS_5;                              /*!< Offset: 0xf4 RW HTTH RUNS 5 Register */
  __IOM uint32_t  HTTH_RUNS_6;                              /*!< Offset: 0xf8 RW HTTH RUNS 6 Register */
  __IM  uint32_t  RESERVECD63[1];                           /*!< Offset: 0xfc RO RESERVECD63[1] Register */
  __IOM uint32_t  HTTHLO_POKER;                             /*!< Offset: 0x100 RW HTTHLO POKER Register */
  __IOM uint32_t  HTTHHI_POKER;                             /*!< Offset: 0x104 RW HTTHHI POKER Register */
}TRNG_TypeDef;

/**
  * \brief  cryp Register Structure definition
  */
typedef struct {
  __IOM uint32_t  IP_VER;                                   /*!< Offset: 0x0 RW IP VER Register */
  __IM  uint32_t  RESERVECD1[1];                            /*!< Offset: 0x4 RO RESERVECD1[1] Register */
  __IOM uint32_t  CR;                                       /*!< Offset: 0x8 RW CR Register */
  __IOM uint32_t  FLUSH;                                    /*!< Offset: 0xc RW FLUSH Register */
  __IOM uint32_t  DIN_CNT;                                  /*!< Offset: 0x10 RW DIN CNT Register */
  __IOM uint32_t  DOUT_CNT;                                 /*!< Offset: 0x14 RW DOUT CNT Register */
  __IOM uint32_t  RLEN;                                     /*!< Offset: 0x18 RW RLEN Register */
  __IOM uint32_t  TH;                                       /*!< Offset: 0x1c RW TH Register */
  __IOM uint32_t  SR;                                       /*!< Offset: 0x20 RW SR Register */
  __IOM uint32_t  DIN;                                      /*!< Offset: 0x24 RW DIN Register */
  __IOM uint32_t  DOUT;                                     /*!< Offset: 0x28 RW DOUT Register */
  __IOM uint32_t  DMAEN;                                    /*!< Offset: 0x2c RW DMAEN Register */
  __IOM uint32_t  IMSCR;                                    /*!< Offset: 0x30 RW IMSCR Register */
  __IOM uint32_t  RISR;                                     /*!< Offset: 0x34 RW RISR Register */
  __IOM uint32_t  MISR;                                     /*!< Offset: 0x38 RW MISR Register */
  __IOM uint32_t  CLR;                                      /*!< Offset: 0x3c RW CLR Register */
  __IOM uint32_t  K0;                                       /*!< Offset: 0x40 RW K0 Register */
  __IOM uint32_t  K1;                                       /*!< Offset: 0x44 RW K1 Register */
  __IOM uint32_t  K2;                                       /*!< Offset: 0x48 RW K2 Register */
  __IOM uint32_t  K3;                                       /*!< Offset: 0x4c RW K3 Register */
  __IOM uint32_t  K4;                                       /*!< Offset: 0x50 RW K4 Register */
  __IOM uint32_t  K5;                                       /*!< Offset: 0x54 RW K5 Register */
  __IOM uint32_t  K6;                                       /*!< Offset: 0x58 RW K6 Register */
  __IOM uint32_t  K7;                                       /*!< Offset: 0x5c RW K7 Register */
  __IOM uint32_t  IV0_0;                                    /*!< Offset: 0x60 RW IV0 0 Register */
  __IOM uint32_t  IV0_1;                                    /*!< Offset: 0x64 RW IV0 1 Register */
  __IOM uint32_t  IV0_2;                                    /*!< Offset: 0x68 RW IV0 2 Register */
  __IOM uint32_t  IV0_3;                                    /*!< Offset: 0x6c RW IV0 3 Register */
  __IOM uint32_t  IV1_0;                                    /*!< Offset: 0x70 RW IV1 0 Register */
  __IOM uint32_t  IV1_1;                                    /*!< Offset: 0x74 RW IV1 1 Register */
  __IOM uint32_t  IV1_2;                                    /*!< Offset: 0x78 RW IV1 2 Register */
  __IOM uint32_t  IV1_3;                                    /*!< Offset: 0x7c RW IV1 3 Register */
  __IOM uint32_t  GCMCCM_CTX0;                              /*!< Offset: 0x80 RW GCMCCM CTX0 Register */
  __IOM uint32_t  GCMCCM_CTX1;                              /*!< Offset: 0x84 RW GCMCCM CTX1 Register */
  __IOM uint32_t  GCMCCM_CTX2;                              /*!< Offset: 0x88 RW GCMCCM CTX2 Register */
  __IOM uint32_t  GCMCCM_CTX3;                              /*!< Offset: 0x8c RW GCMCCM CTX3 Register */
  __IOM uint32_t  EFUSE_KEY;                                /*!< Offset: 0x90 RW EFUSE KEY Register */
  __IOM uint32_t  EFKEGP;                                   /*!< Offset: 0x94 RW EFKEGP Register */
  __IOM uint32_t  CRYP_START;                               /*!< Offset: 0x98 RW CRYP START Register */
}CRYP_TypeDef;

/**
  * \brief  acryp Register Structure definition
  */
typedef struct {
  __IOM uint32_t  IP_VER;                                   /*!< Offset: 0x0 RW IP VER Register */
  __IOM uint32_t  GIT_VER;                                  /*!< Offset: 0x4 RW GIT VER Register */
  __IOM uint32_t  OPCODE;                                   /*!< Offset: 0x8 RW OPCODE Register */
  __IOM uint32_t  MMACCTRL;                                 /*!< Offset: 0xc RW MMACCTRL Register */
  __IOM uint32_t  CTRLOPT;                                  /*!< Offset: 0x10 RW CTRLOPT Register */
  __IOM uint32_t  CONTEXT2;                                 /*!< Offset: 0x14 RW CONTEXT2 Register */
  __IOM uint32_t  CONTEXT0;                                 /*!< Offset: 0x18 RW CONTEXT0 Register */
  __IOM uint32_t  VARADDR0;                                 /*!< Offset: 0x1c RW VARADDR0 Register */
  __IOM uint32_t  VARADDR1;                                 /*!< Offset: 0x20 RW VARADDR1 Register */
  __IOM uint32_t  VARADDR2;                                 /*!< Offset: 0x24 RW VARADDR2 Register */
  __IOM uint32_t  KEYT;                                     /*!< Offset: 0x28 RW KEYT Register */
  __IOM uint32_t  DATALEN;                                  /*!< Offset: 0x2c RW DATALEN Register */
  __IOM uint32_t  KEYSIZE;                                  /*!< Offset: 0x30 RW KEYSIZE Register */
  __IOM uint32_t  GET_U_L;                                  /*!< Offset: 0x34 RW GET U L Register */
  __IOM uint32_t  GET_U_H;                                  /*!< Offset: 0x38 RW GET U H Register */
  __IOM uint32_t  INTST;                                    /*!< Offset: 0x3c RW INTST Register */
  __IOM uint32_t  INTEN;                                    /*!< Offset: 0x40 RW INTEN Register */
  __IOM uint32_t  VARSIZE;                                  /*!< Offset: 0x44 RW VARSIZE Register */
  __IOM uint32_t  INVSHFCNT;                                /*!< Offset: 0x48 RW INVSHFCNT Register */
  __IOM uint32_t  CONTEXT1;                                 /*!< Offset: 0x4c RW CONTEXT1 Register */
} ACRYP_TypeDef;

/**
  * \brief  hash Register Structure definition
  */
typedef struct {
  __IOM uint32_t  IP_VER;                                   /*!< Offset: 0x0 RW IP VER Register */
  __IM  uint32_t  RESERVECD1[1];                            /*!< Offset: 0x4 RO RESERVECD1[1] Register */
  __IOM uint32_t  SUPORT;                                   /*!< Offset: 0x8 RW SUPORT Register */
  __IOM uint32_t  CTRL;                                     /*!< Offset: 0xc RW CTRL Register */
  __IOM uint32_t  CDAT;                                     /*!< Offset: 0x10 RW CDAT Register */
  __IM  uint32_t  RESERVECD5[4];                            /*!< Offset: 0x14 RO RESERVECD5[4] Register */
  __IOM uint32_t  BLK;                                      /*!< Offset: 0x24 RW BLK Register */
  __IOM uint32_t  TIM;                                      /*!< Offset: 0x28 RW TIM Register */
  __IOM uint32_t  INT_ENB;                                  /*!< Offset: 0x2c RW INT ENB Register */
  __IOM uint32_t  INT_STA;                                  /*!< Offset: 0x30 RW INT STA Register */
  __IOM uint32_t  STA_MSK;                                  /*!< Offset: 0x34 RW STA MSK Register */
  __IOM uint32_t  INT_CLR;                                  /*!< Offset: 0x38 RW INT CLR Register */
  __IOM uint32_t  FIFO;                                     /*!< Offset: 0x3c RW FIFO Register */
  __IOM uint32_t  SYS_STA;                                  /*!< Offset: 0x40 RW SYS STA Register */
  __IOM uint32_t  SFT_INI;                                  /*!< Offset: 0x44 RW SFT INI Register */
  __IOM uint32_t  AMPTY;                                    /*!< Offset: 0x48 RW AMPTY Register */
  __IM  uint32_t  RESERVECD19[1];                           /*!< Offset: 0x4c RO RESERVECD19[1] Register */
  __IOM uint32_t  K0;                                       /*!< Offset: 0x50 RW K0 Register */
  __IOM uint32_t  K1;                                       /*!< Offset: 0x54 RW K1 Register */
  __IOM uint32_t  K2;                                       /*!< Offset: 0x58 RW K2 Register */
  __IOM uint32_t  K3;                                       /*!< Offset: 0x5c RW K3 Register */
  __IOM uint32_t  K4;                                       /*!< Offset: 0x60 RW K4 Register */
  __IOM uint32_t  K5;                                       /*!< Offset: 0x64 RW K5 Register */
  __IOM uint32_t  K6;                                       /*!< Offset: 0x68 RW K6 Register */
  __IOM uint32_t  K7;                                       /*!< Offset: 0x6c RW K7 Register */
  __IOM uint32_t  K8;                                       /*!< Offset: 0x70 RW K8 Register */
  __IOM uint32_t  K9;                                       /*!< Offset: 0x74 RW K9 Register */
  __IOM uint32_t  K10;                                      /*!< Offset: 0x78 RW K10 Register */
  __IOM uint32_t  K11;                                      /*!< Offset: 0x7c RW K11 Register */
  __IOM uint32_t  K12;                                      /*!< Offset: 0x80 RW K12 Register */
  __IOM uint32_t  K13;                                      /*!< Offset: 0x84 RW K13 Register */
  __IOM uint32_t  K14;                                      /*!< Offset: 0x88 RW K14 Register */
  __IOM uint32_t  K15;                                      /*!< Offset: 0x8c RW K15 Register */
  __IOM uint32_t  K16;                                      /*!< Offset: 0x90 RW K16 Register */
  __IOM uint32_t  K17;                                      /*!< Offset: 0x94 RW K17 Register */
  __IOM uint32_t  K18;                                      /*!< Offset: 0x98 RW K18 Register */
  __IOM uint32_t  K19;                                      /*!< Offset: 0x9c RW K19 Register */
  __IOM uint32_t  K20;                                      /*!< Offset: 0xa0 RW K20 Register */
  __IOM uint32_t  K21;                                      /*!< Offset: 0xa4 RW K21 Register */
  __IOM uint32_t  K22;                                      /*!< Offset: 0xa8 RW K22 Register */
  __IOM uint32_t  K23;                                      /*!< Offset: 0xac RW K23 Register */
  __IOM uint32_t  K24;                                      /*!< Offset: 0xb0 RW K24 Register */
  __IOM uint32_t  K25;                                      /*!< Offset: 0xb4 RW K25 Register */
  __IOM uint32_t  K26;                                      /*!< Offset: 0xb8 RW K26 Register */
  __IOM uint32_t  K27;                                      /*!< Offset: 0xbc RW K27 Register */
  __IOM uint32_t  K28;                                      /*!< Offset: 0xc0 RW K28 Register */
  __IOM uint32_t  K29;                                      /*!< Offset: 0xc4 RW K29 Register */
  __IOM uint32_t  K30;                                      /*!< Offset: 0xc8 RW K30 Register */
  __IOM uint32_t  K31;                                      /*!< Offset: 0xcc RW K31 Register */
  __IOM uint32_t  H0;                                       /*!< Offset: 0xd0 RW H0 Register */
  __IOM uint32_t  H1;                                       /*!< Offset: 0xd4 RW H1 Register */
  __IOM uint32_t  H2;                                       /*!< Offset: 0xd8 RW H2 Register */
  __IOM uint32_t  H3;                                       /*!< Offset: 0xdc RW H3 Register */
  __IOM uint32_t  H4;                                       /*!< Offset: 0xe0 RW H4 Register */
  __IOM uint32_t  H5;                                       /*!< Offset: 0xe4 RW H5 Register */
  __IOM uint32_t  H6;                                       /*!< Offset: 0xe8 RW H6 Register */
  __IOM uint32_t  H7;                                       /*!< Offset: 0xec RW H7 Register */
  __IOM uint32_t  H8;                                       /*!< Offset: 0xf0 RW H8 Register */
  __IOM uint32_t  H9;                                       /*!< Offset: 0xf4 RW H9 Register */
  __IOM uint32_t  H10;                                      /*!< Offset: 0xf8 RW H10 Register */
  __IOM uint32_t  H11;                                      /*!< Offset: 0xfc RW H11 Register */
  __IOM uint32_t  H12;                                      /*!< Offset: 0x100 RW H12 Register */
  __IOM uint32_t  H13;                                      /*!< Offset: 0x104 RW H13 Register */
  __IOM uint32_t  H14;                                      /*!< Offset: 0x108 RW H14 Register */
  __IOM uint32_t  H15;                                      /*!< Offset: 0x10c RW H15 Register */
  __IM  uint32_t  RESERVECD68[60];                          /*!< Offset: 0x110 RO RESERVECD68[60] Register */
  __IOM uint32_t  TDAT0;                                    /*!< Offset: 0x200 RW TDAT0 Register */
  __IOM uint32_t  TDAT1;                                    /*!< Offset: 0x204 RW TDAT1 Register */
  __IOM uint32_t  TDAT2;                                    /*!< Offset: 0x208 RW TDAT2 Register */
  __IOM uint32_t  TDAT3;                                    /*!< Offset: 0x20c RW TDAT3 Register */
}HASH_TypeDef;

/**
  * \brief  efuse Register Structure definition
  */
typedef struct {
  __IOM uint32_t  PG_TIM_CFG0;                              /*!< Offset: 0x0 RW PG TIM CFG0 Register */
  __IOM uint32_t  PG_TIM_CFG1;                              /*!< Offset: 0x4 RW PG TIM CFG1 Register */
  __IOM uint32_t  PG_TIM_CFG2;                              /*!< Offset: 0x8 RW PG TIM CFG2 Register */
  __IOM uint32_t  PG_TIM_CFG3;                              /*!< Offset: 0xc RW PG TIM CFG3 Register */
  __IOM uint32_t  RD_TIM_CFG0;                              /*!< Offset: 0x10 RW RD TIM CFG0 Register */
  __IOM uint32_t  RD_TIM_CFG1;                              /*!< Offset: 0x14 RW RD TIM CFG1 Register */
  __IOM uint32_t  RELOAD_EN;                                /*!< Offset: 0x18 RW RELOAD EN Register */
  __IOM uint32_t  RELOAD_DONE;                              /*!< Offset: 0x1c RW RELOAD DONE Register */
  __IOM uint32_t  STATUS;                                   /*!< Offset: 0x20 RW STATUS Register */
  __IOM uint32_t  AVDD;                                     /*!< Offset: 0x24 RW AVDD Register */
  __IM  uint32_t  RESERVECD10[2];                           /*!< Offset: 0x28 RO RESERVECD10[2] Register */
  __IOM uint32_t  LDO_CTRL;                                 /*!< Offset: 0x30 RW LDO CTRL Register */
  __IOM uint32_t  VERSION;                                  /*!< Offset: 0x34 RW VERSION Register */
}EFUSE_TypeDef;

/**
 ** @brief PMU
 **/

typedef struct  /*!< PMU Structure */
{
  __IO uint32_t WAKEUP[64];  /*!< A set of programmable register set is used for software programming wake-up instruction sequence, Address offset: 0x00-0xFC */
  __IO uint32_t SLEEP[64];   /*!< A set of programmable register set is used for software programming sleep instruction sequence, Address offset: 0x100-0x1FC */
  __IO uint32_t IE;          /*!< Configure wake-up conditions through IE register,Address offset: 0x200 */
  __IO uint32_t CAUSE;       /*!< View the cause of wake-up through the CAUSE register, Address offset: 0x204 */
  __IO uint32_t SLEEP_START; /*!< Write any value to this reg then pmu start sleep secquence, Address offset: 0x208 */
  __IO uint32_t KEY;         /*!< Write PMUKEY value to unlock the pmu's regs write enable, Address offset: 0x20C */
  __IO uint32_t LSI_CLS_EN;  /*!< Write PMULSI_CLS_VLU to enable super low power standby mode,  LSI is closed when enter standby mode, Address offset: 0x210 */
  __IO uint32_t HDFF;        /*!< Choose whether to use hold diff as a latch to wake up pmu, Address offset: 0x214 */
  __IO uint32_t OUT;         /*!< This register can over write PMUWAKEUP/SLEEP PROGRAM sequence, Address offset: 0x218 */
  __IO uint32_t CORE[7];     /*!< Sub core domain control bits, inclue power,reset,clock,retention enable signals, Address offset: 0x21C-0x238 */
} PMU_TypeDef;

/**
  * \brief  lgpio Register Structure definition
  */
typedef struct {
  __IOM uint32_t  PAD_GRP0_IVAL;                            /*!< Offset: 0x0 RW PAD GRP0 IVAL Register */
  __IOM uint32_t  PAD_GRP0_IEN;                             /*!< Offset: 0x4 RW PAD GRP0 IEN Register */
  __IOM uint32_t  GPIO_GRP0_MODE0;                          /*!< Offset: 0x8 RW GPIO GRP0 MODE0 Register */
  __IOM uint32_t  GPIO_GRP0_MODE1;                          /*!< Offset: 0xc RW GPIO GRP0 MODE1 Register */
  __IOM uint32_t  PAD_GRP0_OVAL;                            /*!< Offset: 0x10 RW PAD GRP0 OVAL Register */
  __IOM uint32_t  PAD_GRP0_RISE_IE;                         /*!< Offset: 0x14 RW PAD GRP0 RISE IE Register */
  __IOM uint32_t  PAD_GRP0_RISE_IP;                         /*!< Offset: 0x18 RW PAD GRP0 RISE IP Register */
  __IOM uint32_t  PAD_GRP0_FALL_IE;                         /*!< Offset: 0x1c RW PAD GRP0 FALL IE Register */
  __IOM uint32_t  PAD_GRP0_FALL_IP;                         /*!< Offset: 0x20 RW PAD GRP0 FALL IP Register */
  __IOM uint32_t  PAD_GRP0_HIGH_IE;                         /*!< Offset: 0x24 RW PAD GRP0 HIGH IE Register */
  __IOM uint32_t  PAD_GRP0_HIGH_IP;                         /*!< Offset: 0x28 RW PAD GRP0 HIGH IP Register */
  __IOM uint32_t  PAD_GRP0_LOW_IE;                          /*!< Offset: 0x2c RW PAD GRP0 LOW IE Register */
  __IOM uint32_t  PAD_GRP0_LOW_IP;                          /*!< Offset: 0x30 RW PAD GRP0 LOW IP Register */
  __IOM uint32_t  PAD_GRP0_IOF_SEL0;                        /*!< Offset: 0x34 RW PAD GRP0 IOF SEL0 Register */
  __IOM uint32_t  PAD_GRP0_IOF_SEL1;                        /*!< Offset: 0x38 RW PAD GRP0 IOF SEL1 Register */
  __IOM uint32_t  PAD_GRP0_IOF_SEL2;                        /*!< Offset: 0x3c RW PAD GRP0 IOF SEL2 Register */
  __IOM uint32_t  PAD_GRP0_OUT_XOR;                         /*!< Offset: 0x40 RW PAD GRP0 OUT XOR Register */
  __IOM uint32_t  PAD_GRP0_POUT_MASK;                       /*!< Offset: 0x44 RW PAD GRP0 POUT MASK Register */
  __IOM uint32_t  PAD_GRP0_SET;                             /*!< Offset: 0x48 RW PAD GRP0 SET Register */
  __IOM uint32_t  PAD_GRP0_CLR;                             /*!< Offset: 0x4c RW PAD GRP0 CLR Register */
  __IOM uint32_t  PAD_GRP0_TOGGLE;                          /*!< Offset: 0x50 RW PAD GRP0 TOGGLE Register */
  __IOM uint32_t  PAD_GRP0_PULL_MODE0;                      /*!< Offset: 0x54 RW PAD GRP0 PULL MODE0 Register */
  __IOM uint32_t  PAD_GRP0_PULL_MODE1;                      /*!< Offset: 0x58 RW PAD GRP0 PULL MODE1 Register */
  __IOM uint32_t  PAD_GRP0_DS0;                             /*!< Offset: 0x5c RW PAD GRP0 DS0 Register */
  __IOM uint32_t  PAD_GRP0_DS1;                             /*!< Offset: 0x60 RW PAD GRP0 DS1 Register */
  __IOM uint32_t  PAD_GRP0_DS2;                             /*!< Offset: 0x64 RW PAD GRP0 DS2 Register */
  __IOM uint32_t  PAD_GRP0_DS3;                             /*!< Offset: 0x68 RW PAD GRP0 DS3 Register */
  __IOM uint32_t  PAD_GRP0_SLEW;                            /*!< Offset: 0x6c RW PAD GRP0 SLEW Register */
  __IOM uint32_t  PAD_GRP0_ST;                              /*!< Offset: 0x70 RW PAD GRP0 ST Register */
  __IOM uint32_t  PAD_GRP0_SW;                              /*!< Offset: 0x74 RW PAD GRP0 SW Register */
  __IM  uint32_t  RESERVECD30[3];                           /*!< Offset: 0x78 RO RESERVECD30[3] Register */
  __IOM uint32_t  PAD_GRP0_EVENT_RISE;                      /*!< Offset: 0x84 RW PAD GRP0 EVENT RISE Register */
  __IOM uint32_t  PAD_GRP0_EVENT_FALL;                      /*!< Offset: 0x88 RW PAD GRP0 EVENT FALL Register */
  __IOM uint32_t  PAD_GRP0_DIGITAL_NOISE_FILTER;            /*!< Offset: 0x8c RW PAD GRP0 DIGITAL NOISE FILTER Register */
  __IOM uint32_t  GPIO_GRP0;                                /*!< Offset: 0x90 RW GPIO GRP0 Register */
  __IOM uint32_t  IP_VERSION;                               /*!< Offset: 0x94 RW IP VERSION Register */
  __IOM uint32_t  PAD_GRP0_EVENT_HIGH;                      /*!< Offset: 0x98 RW PAD GRP0 EVENT HIGH Register */
  __IOM uint32_t  PAD_GRP0_EVENT_LOW;                       /*!< Offset: 0x9c RW PAD GRP0 EVENT LOW Register */
  __IOM uint32_t  DIGITAL_NOISE_FILTER;                     /*!< Offset: 0xa0 RW DIGITAL NOISE FILTER Register */
}LGPIO_TypeDef;

/**
  * \brief  i2c Register Structure definition
  */
typedef struct {
  __IM  uint32_t  RESERVECD[1];                             /*!< Offset: 0x0 RO RESERVECD[1] Register */
  __IOM uint32_t  RX_SIZE;                                  /*!< Offset: 0x4 RW RX SIZE Register */
  __IOM uint32_t  RX_CFG;                                   /*!< Offset: 0x8 RW RX CFG Register */
  __IM  uint32_t  RESERVECD3[1];                            /*!< Offset: 0xc RO RESERVECD3[1] Register */
  __IOM uint32_t  TX_SIZE;                                  /*!< Offset: 0x10 RW TX SIZE Register */
  __IOM uint32_t  TX_CFG;                                   /*!< Offset: 0x14 RW TX CFG Register */
  __IM  uint32_t  RESERVECD6[3];                            /*!< Offset: 0x18 RO RESERVECD6[3] Register */
  __IOM uint32_t  STATUS;                                   /*!< Offset: 0x24 RW STATUS Register */
  __IOM uint32_t  TIMING;                                   /*!< Offset: 0x28 RW TIMING Register */
  __IOM uint32_t  SETUP;                                    /*!< Offset: 0x2c RW SETUP Register */
  __IOM uint32_t  TXDATA;                                   /*!< Offset: 0x30 RW TXDATA Register */
  __IOM uint32_t  RXDATA;                                   /*!< Offset: 0x34 RW RXDATA Register */
  __IOM uint32_t  INT_IE;                                   /*!< Offset: 0x38 RW INT IE Register */
  __IOM uint32_t  SLAVE_ADDRESS1;                           /*!< Offset: 0x3c RW SLAVE ADDRESS1 Register */
  __IM  uint32_t  RESERVECD16[1];                           /*!< Offset: 0x40 RO RESERVECD16[1] Register */
  __IOM uint32_t  SLAVE_ADDRESS2;                           /*!< Offset: 0x44 RW SLAVE ADDRESS2 Register */
  __IOM uint32_t  TIME_OUT;                                 /*!< Offset: 0x48 RW TIME OUT Register */
  __IM  uint32_t  RESERVECD19[6];                           /*!< Offset: 0x4c RO RESERVECD19[6] Register */
  __IOM uint32_t  DMA_RX_DATASIZE;                          /*!< Offset: 0x64 RW DMA RX DATASIZE Register */
  __IOM uint32_t  DMA_TX_DATASIZE;                          /*!< Offset: 0x68 RW DMA TX DATASIZE Register */
  __IM  uint32_t  RESERVECD27[4];                           /*!< Offset: 0x6c RO RESERVECD27[4] Register */
  __IOM uint32_t  TXFIFO_WM;                                /*!< Offset: 0x7c RW TXFIFO WM Register */
  __IOM uint32_t  RXFIFO_WM;                                /*!< Offset: 0x80 RW RXFIFO WM Register */
  __IM  uint32_t  RESERVECD33[5];                           /*!< Offset: 0x84 RO RESERVECD33[5] Register */
  __IOM uint32_t  DEBUG;                                    /*!< Offset: 0x98 RW DEBUG Register */
  __IOM uint32_t  IP_VERSION;                               /*!< Offset: 0x9c RW IP VERSION Register */
  __IOM uint32_t  START_SETUP_TIME;                         /*!< Offset: 0xa0 RW START SETUP TIME Register */
  __IOM uint32_t  START_HOLD_TIME;                          /*!< Offset: 0xa4 RW START HOLD TIME Register */
  __IOM uint32_t  SDA_SETUP_TIME;                           /*!< Offset: 0xa8 RW SDA SETUP TIME Register */
  __IOM uint32_t  SDA_HOLD_TIME;                            /*!< Offset: 0xac RW SDA HOLD TIME Register */
  __IOM uint32_t  SCL_HIGH_PERIOD;                          /*!< Offset: 0xb0 RW SCL HIGH PERIOD Register */
  __IOM uint32_t  SCL_LOW_PERIOD;                           /*!< Offset: 0xb4 RW SCL LOW PERIOD Register */
  __IOM uint32_t  STOP_SETUP_TIME;                          /*!< Offset: 0xb8 RW STOP SETUP TIME Register */
  __IOM uint32_t  BUS_FREE_TIME;                            /*!< Offset: 0xbc RW BUS FREE TIME Register */
  __IM  uint32_t  RESERVECD48[16];                          /*!< Offset: 0xc0 RO RESERVECD48[16] Register */
  __IOM uint32_t  ADVANCED_SETUP;                           /*!< Offset: 0x100 RW ADVANCED SETUP Register */
  __IOM uint32_t  ADVANCED_STATUS;                          /*!< Offset: 0x104 RW ADVANCED STATUS Register */
}I2C_TypeDef;

/**
  * \brief  i3c Register Structure definition
  */
typedef struct {
  __IM  uint32_t  RESERVECD[9];                             /*!< Offset: 0x0 RO RESERVECD[9] Register */
  __IOM uint32_t  STATUS;                                   /*!< Offset: 0x24 RW STATUS Register */
  __IOM uint32_t  TIMING;                                   /*!< Offset: 0x28 RW TIMING Register */
  __IOM uint32_t  SETUP;                                    /*!< Offset: 0x2c RW SETUP Register */
  __IOM uint32_t  TXDATA;                                   /*!< Offset: 0x30 RW TXDATA Register */
  __IOM uint32_t  RXDATA;                                   /*!< Offset: 0x34 RW RXDATA Register */
  __IOM uint32_t  INT_IE;                                   /*!< Offset: 0x38 RW INT IE Register */
  __IOM uint32_t  SLAVE_ADDRESS1;                           /*!< Offset: 0x3c RW SLAVE ADDRESS1 Register */
  __IM  uint32_t  RESERVECD16[1];                           /*!< Offset: 0x40 RO RESERVECD16[1] Register */
  __IOM uint32_t  SLAVE_ADDRESS2;                           /*!< Offset: 0x44 RW SLAVE ADDRESS2 Register */
  __IOM uint32_t  TIME_OUT;                                 /*!< Offset: 0x48 RW TIME OUT Register */
  __IOM uint32_t  PID_LOW;                                  /*!< Offset: 0x4c RW PID LOW Register */
  __IOM uint32_t  PID_HIGH;                                 /*!< Offset: 0x50 RW PID HIGH Register */
  __IOM uint32_t  MASTER_BCR;                               /*!< Offset: 0x54 RW MASTER BCR Register */
  __IOM uint32_t  MASTER_DCR;                               /*!< Offset: 0x58 RW MASTER DCR Register */
  __IOM uint32_t  TSCO;                                     /*!< Offset: 0x5c RW TSCO Register */
  __IM  uint32_t  RESERVECD24[1];                           /*!< Offset: 0x60 RO RESERVECD24[1] Register */
  __IOM uint32_t  DMA_RX_DATASIZE;                          /*!< Offset: 0x64 RW DMA RX DATASIZE Register */
  __IOM uint32_t  DMA_TX_DATASIZE;                          /*!< Offset: 0x68 RW DMA TX DATASIZE Register */
  __IM  uint32_t  RESERVECD27[4];                           /*!< Offset: 0x6c RO RESERVECD27[4] Register */
  __IOM uint32_t  TXFIFO_WM;                                /*!< Offset: 0x7c RW TXFIFO WM Register */
  __IOM uint32_t  RXFIFO_WM;                                /*!< Offset: 0x80 RW RXFIFO WM Register */
  __IM  uint32_t  RESERVECD33[5];                           /*!< Offset: 0x84 RO RESERVECD33[5] Register */
  __IOM uint32_t  DEBUG;                                    /*!< Offset: 0x98 RW DEBUG Register */
  __IOM uint32_t  IP_VERSION;                               /*!< Offset: 0x9c RW IP VERSION Register */
  __IOM uint32_t  START_SETUP_TIME;                         /*!< Offset: 0xa0 RW START SETUP TIME Register */
  __IOM uint32_t  START_HOLD_TIME;                          /*!< Offset: 0xa4 RW START HOLD TIME Register */
  __IOM uint32_t  SDA_SETUP_TIME;                           /*!< Offset: 0xa8 RW SDA SETUP TIME Register */
  __IOM uint32_t  SDA_HOLD_TIME;                            /*!< Offset: 0xac RW SDA HOLD TIME Register */
  __IOM uint32_t  SCL_HIGH_PERIOD;                          /*!< Offset: 0xb0 RW SCL HIGH PERIOD Register */
  __IOM uint32_t  SCL_LOW_PERIOD;                           /*!< Offset: 0xb4 RW SCL LOW PERIOD Register */
  __IOM uint32_t  STOP_SETUP_TIME;                          /*!< Offset: 0xb8 RW STOP SETUP TIME Register */
  __IOM uint32_t  BUS_FREE_TIME;                            /*!< Offset: 0xbc RW BUS FREE TIME Register */
  __IOM uint32_t  RX_SADDR;                                 /*!< Offset: 0xc0 RW RX SADDR Register */
  __IOM uint32_t  RX_SADDR_HI;                              /*!< Offset: 0xc4 RW RX SADDR HI Register */
  __IOM uint32_t  RX_SIZE;                                  /*!< Offset: 0xc8 RW RX SIZE Register */
  __IOM uint32_t  RX_CFG;                                   /*!< Offset: 0xcc RW RX CFG Register */
  __IOM uint32_t  TX_SADDR;                                 /*!< Offset: 0xd0 RW TX SADDR Register */
  __IOM uint32_t  TX_SADDR_HI;                              /*!< Offset: 0xd4 RW TX SADDR HI Register */
  __IOM uint32_t  TX_SIZE;                                  /*!< Offset: 0xd8 RW TX SIZE Register */
  __IOM uint32_t  TX_CFG;                                   /*!< Offset: 0xdc RW TX CFG Register */
  __IOM uint32_t  CMD_SADDR;                                /*!< Offset: 0xe0 RW CMD SADDR Register */
  __IOM uint32_t  CMD_SADDR_HI;                             /*!< Offset: 0xe4 RW CMD SADDR HI Register */
  __IOM uint32_t  CMD_SIZE;                                 /*!< Offset: 0xe8 RW CMD SIZE Register */
  __IOM uint32_t  CMD_CFG;                                  /*!< Offset: 0xec RW CMD CFG Register */
  __IM  uint32_t  RESERVECD60[4];                           /*!< Offset: 0xf0 RO RESERVECD60[4] Register */
  __IOM uint32_t  I2C_ADVANCED_SETUP;                       /*!< Offset: 0x100 RW I2C ADVANCED SETUP Register */
  __IOM uint32_t  I2C_ADVANCED_STATUS;                      /*!< Offset: 0x104 RW I2C ADVANCED STATUS Register */
}I3C_TypeDef;

/**
  * \brief  usart Register Structure definition
  */
typedef struct {
  __IOM uint32_t  TXDATA;                                   /*!< Offset: 0x0 RW TXDATA Register */
  __IOM uint32_t  RXDATA;                                   /*!< Offset: 0x4 RW RXDATA Register */
  __IOM uint32_t  TXCTRL;                                   /*!< Offset: 0x8 RW TXCTRL Register */
  __IOM uint32_t  RXCTRL;                                   /*!< Offset: 0xc RW RXCTRL Register */
  __IOM uint32_t  INT_EN;                                   /*!< Offset: 0x10 RW INT EN Register */
  __IOM uint32_t  STATUS;                                   /*!< Offset: 0x14 RW STATUS Register */
  __IOM uint32_t  DIV;                                      /*!< Offset: 0x18 RW DIV Register */
  __IOM uint32_t  SETUP;                                    /*!< Offset: 0x1c RW SETUP Register */
  __IM  uint32_t  RESERVECD8[1];                            /*!< Offset: 0x20 RO RESERVECD8[1] Register */
  __IOM uint32_t  RX_SIZE;                                  /*!< Offset: 0x24 RW RX SIZE Register */
  __IM  uint32_t  RESERVECD10[2];                           /*!< Offset: 0x28 RO RESERVECD10[2] Register */
  __IOM uint32_t  TX_SIZE;                                  /*!< Offset: 0x30 RW TX SIZE Register */
  __IOM uint32_t  SPI_SLAVE;                                /*!< Offset: 0x34 RW SPI SLAVE Register */
  __IM  uint32_t  RESERVECD14[3];                           /*!< Offset: 0x38 RO RESERVECD14[3] Register */
  __IOM uint32_t  RX_IDLE;                                  /*!< Offset: 0x44 RW RX IDLE Register */
  __IOM uint32_t  RX_WM;                                    /*!< Offset: 0x48 RW RX WM Register */
  __IOM uint32_t  RX_FIFO_LEFT_ENTRY;                       /*!< Offset: 0x4c RW RX FIFO LEFT ENTRY Register */
  __IOM uint32_t  TX_FIFO_LEFT_ENTRY;                       /*!< Offset: 0x50 RW TX FIFO LEFT ENTRY Register */
  __IOM uint32_t  TX_DATASIZE;                              /*!< Offset: 0x54 RW TX DATASIZE Register */
  __IOM uint32_t  RX_DATASIZE;                              /*!< Offset: 0x58 RW RX DATASIZE Register */
  __IM  uint32_t  RESERVECD23[1];                           /*!< Offset: 0x5c RO RESERVECD23[1] Register */
  __IOM uint32_t  SMARTCARD_SETUP;                          /*!< Offset: 0x60 RW SMARTCARD SETUP Register */
  __IOM uint32_t  SMARTCARD_TIMING;                         /*!< Offset: 0x64 RW SMARTCARD TIMING Register */
  __IOM uint32_t  IP_VERSION;                               /*!< Offset: 0x68 RW IP VERSION Register */
  __IM  uint32_t  RESERVECD27[4];                           /*!< Offset: 0x6c RO RESERVECD27[4] Register */
  __IOM uint32_t  ADVANCED_SETUP;                           /*!< Offset: 0x7c RW ADVANCED SETUP Register */
  __IOM uint32_t  ADVANCED_STATUS;                          /*!< Offset: 0x80 RW ADVANCED STATUS Register */
}USART_TypeDef;

/**
  * \brief  spdifrx Register Structure definition
  */
typedef struct {
  __IOM uint32_t  CR;                                       /*!< Offset: 0x0 RW CR Register */
  __IOM uint32_t  IMR;                                      /*!< Offset: 0x4 RW IMR Register */
  __IOM uint32_t  SR;                                       /*!< Offset: 0x8 RW SR Register */
  __IOM uint32_t  IFCR;                                     /*!< Offset: 0xc RW IFCR Register */
  __IOM uint32_t  FMT0_DR;                                  /*!< Offset: 0x10 RW FMT0 DR Register */
  __IOM uint32_t  FMT1_DR;                                  /*!< Offset: 0x14 RW FMT1 DR Register */
  __IOM uint32_t  FMT2_DR;                                  /*!< Offset: 0x18 RW FMT2 DR Register */
  __IOM uint32_t  CSR;                                      /*!< Offset: 0x1c RW CSR Register */
  __IOM uint32_t  DIR;                                      /*!< Offset: 0x20 RW DIR Register */
  __IOM uint32_t  VERR;                                     /*!< Offset: 0x24 RW VERR Register */
  __IOM uint32_t  IPIDR;                                    /*!< Offset: 0x28 RW IPIDR Register */
  __IOM uint32_t  SIDR;                                     /*!< Offset: 0x2c RW SIDR Register */
}SPDIFRX_TypeDef;

/**
  * \brief  cordic Register Structure definition
  */
typedef struct {
  __IOM uint32_t  IP_VER;                                   /*!< Offset: 0x0 RW IP VER Register */
  __IOM uint32_t  GIT_VER;                                  /*!< Offset: 0x4 RW GIT VER Register */
  __IOM uint32_t  CSR;                                      /*!< Offset: 0x8 RW CSR Register */
  __IOM uint32_t  WDATA;                                    /*!< Offset: 0xc RW WDATA Register */
  __IOM uint32_t  RDATA;                                    /*!< Offset: 0x10 RW RDATA Register */
  __IOM uint32_t  DBG;                                      /*!< Offset: 0x14 RW DBG Register */
}CORDIC_TypeDef;

/**
  * \brief  dfsdm Register Structure definition
  */
typedef struct {
  __IOM uint32_t  CH0CFGR1;                                 /*!< Offset: 0x0 RW CH0CFGR1 Register */
  __IOM uint32_t  CH0CFGR2;                                 /*!< Offset: 0x4 RW CH0CFGR2 Register */
  __IOM uint32_t  CH0AWSCDR;                                /*!< Offset: 0x8 RW CH0AWSCDR Register */
  __IOM uint32_t  CH0WDATR;                                 /*!< Offset: 0xc RW CH0WDATR Register */
  __IOM uint32_t  CH0DATINR;                                /*!< Offset: 0x10 RW CH0DATINR Register */
  __IOM uint32_t  CH0DLYR;                                  /*!< Offset: 0x14 RW CH0DLYR Register */
  __IM  uint32_t  RESERVECD6[2];                            /*!< Offset: 0x18 RO RESERVECD6[2] Register */
  __IOM uint32_t  CH1CFGR1;                                 /*!< Offset: 0x20 RW CH1CFGR1 Register */
  __IOM uint32_t  CH1CFGR2;                                 /*!< Offset: 0x24 RW CH1CFGR2 Register */
  __IOM uint32_t  CH1AWSCDR;                                /*!< Offset: 0x28 RW CH1AWSCDR Register */
  __IOM uint32_t  CH1WDATR;                                 /*!< Offset: 0x2c RW CH1WDATR Register */
  __IOM uint32_t  CH1DATINR;                                /*!< Offset: 0x30 RW CH1DATINR Register */
  __IOM uint32_t  CH1DLYR;                                  /*!< Offset: 0x34 RW CH1DLYR Register */
  __IM  uint32_t  RESERVECD14[2];                           /*!< Offset: 0x38 RO RESERVECD14[2] Register */
  __IOM uint32_t  CH2CFGR1;                                 /*!< Offset: 0x40 RW CH2CFGR1 Register */
  __IOM uint32_t  CH2CFGR2;                                 /*!< Offset: 0x44 RW CH2CFGR2 Register */
  __IOM uint32_t  CH2AWSCDR;                                /*!< Offset: 0x48 RW CH2AWSCDR Register */
  __IOM uint32_t  CH2WDATR;                                 /*!< Offset: 0x4c RW CH2WDATR Register */
  __IOM uint32_t  CH2DATINR;                                /*!< Offset: 0x50 RW CH2DATINR Register */
  __IOM uint32_t  CH2DLYR;                                  /*!< Offset: 0x54 RW CH2DLYR Register */
  __IM  uint32_t  RESERVECD22[2];                           /*!< Offset: 0x58 RO RESERVECD22[2] Register */
  __IOM uint32_t  CH3CFGR1;                                 /*!< Offset: 0x60 RW CH3CFGR1 Register */
  __IOM uint32_t  CH3CFGR2;                                 /*!< Offset: 0x64 RW CH3CFGR2 Register */
  __IOM uint32_t  CH3AWSCDR;                                /*!< Offset: 0x68 RW CH3AWSCDR Register */
  __IOM uint32_t  CH3WDATR;                                 /*!< Offset: 0x6c RW CH3WDATR Register */
  __IOM uint32_t  CH3DATINR;                                /*!< Offset: 0x70 RW CH3DATINR Register */
  __IOM uint32_t  CH3DLYR;                                  /*!< Offset: 0x74 RW CH3DLYR Register */
  __IM  uint32_t  RESERVECD30[2];                           /*!< Offset: 0x78 RO RESERVECD30[2] Register */
  __IOM uint32_t  CH4CFGR1;                                 /*!< Offset: 0x80 RW CH4CFGR1 Register */
  __IOM uint32_t  CH4CFGR2;                                 /*!< Offset: 0x84 RW CH4CFGR2 Register */
  __IOM uint32_t  CH4AWSCDR;                                /*!< Offset: 0x88 RW CH4AWSCDR Register */
  __IOM uint32_t  CH4WDATR;                                 /*!< Offset: 0x8c RW CH4WDATR Register */
  __IOM uint32_t  CH4DATINR;                                /*!< Offset: 0x90 RW CH4DATINR Register */
  __IOM uint32_t  CH4DLYR;                                  /*!< Offset: 0x94 RW CH4DLYR Register */
  __IM  uint32_t  RESERVECD38[2];                           /*!< Offset: 0x98 RO RESERVECD38[2] Register */
  __IOM uint32_t  CH5CFGR1;                                 /*!< Offset: 0xa0 RW CH5CFGR1 Register */
  __IOM uint32_t  CH5CFGR2;                                 /*!< Offset: 0xa4 RW CH5CFGR2 Register */
  __IOM uint32_t  CH5AWSCDR;                                /*!< Offset: 0xa8 RW CH5AWSCDR Register */
  __IOM uint32_t  CH5WDATR;                                 /*!< Offset: 0xac RW CH5WDATR Register */
  __IOM uint32_t  CH5DATINR;                                /*!< Offset: 0xb0 RW CH5DATINR Register */
  __IOM uint32_t  CH5DLYR;                                  /*!< Offset: 0xb4 RW CH5DLYR Register */
  __IM  uint32_t  RESERVECD46[2];                           /*!< Offset: 0xb8 RO RESERVECD46[2] Register */
  __IOM uint32_t  CH6CFGR1;                                 /*!< Offset: 0xc0 RW CH6CFGR1 Register */
  __IOM uint32_t  CH6CFGR2;                                 /*!< Offset: 0xc4 RW CH6CFGR2 Register */
  __IOM uint32_t  CH6AWSCDR;                                /*!< Offset: 0xc8 RW CH6AWSCDR Register */
  __IOM uint32_t  CH6WDATR;                                 /*!< Offset: 0xcc RW CH6WDATR Register */
  __IOM uint32_t  CH6DATINR;                                /*!< Offset: 0xd0 RW CH6DATINR Register */
  __IOM uint32_t  CH6DLYR;                                  /*!< Offset: 0xd4 RW CH6DLYR Register */
  __IM  uint32_t  RESERVECD54[2];                           /*!< Offset: 0xd8 RO RESERVECD54[2] Register */
  __IOM uint32_t  CH7CFGR1;                                 /*!< Offset: 0xe0 RW CH7CFGR1 Register */
  __IOM uint32_t  CH7CFGR2;                                 /*!< Offset: 0xe4 RW CH7CFGR2 Register */
  __IOM uint32_t  CH7AWSCDR;                                /*!< Offset: 0xe8 RW CH7AWSCDR Register */
  __IOM uint32_t  CH7WDATR;                                 /*!< Offset: 0xec RW CH7WDATR Register */
  __IOM uint32_t  CH7DATINR;                                /*!< Offset: 0xf0 RW CH7DATINR Register */
  __IOM uint32_t  CH7DLYR;                                  /*!< Offset: 0xf4 RW CH7DLYR Register */
  __IM  uint32_t  RESERVECD62[2];                           /*!< Offset: 0xf8 RO RESERVECD62[2] Register */
  __IOM uint32_t  FLT0CR1;                                  /*!< Offset: 0x100 RW FLT0CR1 Register */
  __IOM uint32_t  FLT0CR2;                                  /*!< Offset: 0x104 RW FLT0CR2 Register */
  __IOM uint32_t  FLT0ISR;                                  /*!< Offset: 0x108 RW FLT0ISR Register */
  __IOM uint32_t  FLT0ICR;                                  /*!< Offset: 0x10c RW FLT0ICR Register */
  __IOM uint32_t  FLT0JCHGR;                                /*!< Offset: 0x110 RW FLT0JCHGR Register */
  __IOM uint32_t  FLT0FCR;                                  /*!< Offset: 0x114 RW FLT0FCR Register */
  __IOM uint32_t  FLT0JDATAR;                               /*!< Offset: 0x118 RW FLT0JDATAR Register */
  __IOM uint32_t  FLT0RDATAR;                               /*!< Offset: 0x11c RW FLT0RDATAR Register */
  __IOM uint32_t  FLT0AWHTR;                                /*!< Offset: 0x120 RW FLT0AWHTR Register */
  __IOM uint32_t  FLT0AWLTR;                                /*!< Offset: 0x124 RW FLT0AWLTR Register */
  __IOM uint32_t  FLT0AWSR;                                 /*!< Offset: 0x128 RW FLT0AWSR Register */
  __IOM uint32_t  FLT0AWCFR;                                /*!< Offset: 0x12c RW FLT0AWCFR Register */
  __IOM uint32_t  FLT0EXMAX;                                /*!< Offset: 0x130 RW FLT0EXMAX Register */
  __IOM uint32_t  FLT0EXMIN;                                /*!< Offset: 0x134 RW FLT0EXMIN Register */
  __IOM uint32_t  FLT0CNVTIMR;                              /*!< Offset: 0x138 RW FLT0CNVTIMR Register */
  __IM  uint32_t  RESERVECD79[17];                          /*!< Offset: 0x13c RO RESERVECD79[17] Register */
  __IOM uint32_t  FLT1CR1;                                  /*!< Offset: 0x180 RW FLT1CR1 Register */
  __IOM uint32_t  FLT1CR2;                                  /*!< Offset: 0x184 RW FLT1CR2 Register */
  __IOM uint32_t  FLT1ISR;                                  /*!< Offset: 0x188 RW FLT1ISR Register */
  __IOM uint32_t  FLT1ICR;                                  /*!< Offset: 0x18c RW FLT1ICR Register */
  __IOM uint32_t  FLT1JCHGR;                                /*!< Offset: 0x190 RW FLT1JCHGR Register */
  __IOM uint32_t  FLT1FCR;                                  /*!< Offset: 0x194 RW FLT1FCR Register */
  __IOM uint32_t  FLT1JDATAR;                               /*!< Offset: 0x198 RW FLT1JDATAR Register */
  __IOM uint32_t  FLT1RDATAR;                               /*!< Offset: 0x19c RW FLT1RDATAR Register */
  __IOM uint32_t  FLT1AWHTR;                                /*!< Offset: 0x1a0 RW FLT1AWHTR Register */
  __IOM uint32_t  FLT1AWLTR;                                /*!< Offset: 0x1a4 RW FLT1AWLTR Register */
  __IOM uint32_t  FLT1AWSR;                                 /*!< Offset: 0x1a8 RW FLT1AWSR Register */
  __IOM uint32_t  FLT1AWCFR;                                /*!< Offset: 0x1ac RW FLT1AWCFR Register */
  __IOM uint32_t  FLT1EXMAX;                                /*!< Offset: 0x1b0 RW FLT1EXMAX Register */
  __IOM uint32_t  FLT1EXMIN;                                /*!< Offset: 0x1b4 RW FLT1EXMIN Register */
  __IOM uint32_t  FLT1CNVTIMR;                              /*!< Offset: 0x1b8 RW FLT1CNVTIMR Register */
  __IM  uint32_t  RESERVECD111[17];                         /*!< Offset: 0x1bc RO RESERVECD111[17] Register */
  __IOM uint32_t  FLT2CR1;                                  /*!< Offset: 0x200 RW FLT2CR1 Register */
  __IOM uint32_t  FLT2CR2;                                  /*!< Offset: 0x204 RW FLT2CR2 Register */
  __IOM uint32_t  FLT2ISR;                                  /*!< Offset: 0x208 RW FLT2ISR Register */
  __IOM uint32_t  FLT2ICR;                                  /*!< Offset: 0x20c RW FLT2ICR Register */
  __IOM uint32_t  FLT2JCHGR;                                /*!< Offset: 0x210 RW FLT2JCHGR Register */
  __IOM uint32_t  FLT2FCR;                                  /*!< Offset: 0x214 RW FLT2FCR Register */
  __IOM uint32_t  FLT2JDATAR;                               /*!< Offset: 0x218 RW FLT2JDATAR Register */
  __IOM uint32_t  FLT2RDATAR;                               /*!< Offset: 0x21c RW FLT2RDATAR Register */
  __IOM uint32_t  FLT2AWHTR;                                /*!< Offset: 0x220 RW FLT2AWHTR Register */
  __IOM uint32_t  FLT2AWLTR;                                /*!< Offset: 0x224 RW FLT2AWLTR Register */
  __IOM uint32_t  FLT2AWSR;                                 /*!< Offset: 0x228 RW FLT2AWSR Register */
  __IOM uint32_t  FLT2AWCFR;                                /*!< Offset: 0x22c RW FLT2AWCFR Register */
  __IOM uint32_t  FLT2EXMAX;                                /*!< Offset: 0x230 RW FLT2EXMAX Register */
  __IOM uint32_t  FLT2EXMIN;                                /*!< Offset: 0x234 RW FLT2EXMIN Register */
  __IOM uint32_t  FLT2CNVTIMR;                              /*!< Offset: 0x238 RW FLT2CNVTIMR Register */
  __IM  uint32_t  RESERVECD143[17];                         /*!< Offset: 0x23c RO RESERVECD143[17] Register */
  __IOM uint32_t  FLT3CR1;                                  /*!< Offset: 0x280 RW FLT3CR1 Register */
  __IOM uint32_t  FLT3CR2;                                  /*!< Offset: 0x284 RW FLT3CR2 Register */
  __IOM uint32_t  FLT3ISR;                                  /*!< Offset: 0x288 RW FLT3ISR Register */
  __IOM uint32_t  FLT3ICR;                                  /*!< Offset: 0x28c RW FLT3ICR Register */
  __IOM uint32_t  FLT3JCHGR;                                /*!< Offset: 0x290 RW FLT3JCHGR Register */
  __IOM uint32_t  FLT3FCR;                                  /*!< Offset: 0x294 RW FLT3FCR Register */
  __IOM uint32_t  FLT3JDATAR;                               /*!< Offset: 0x298 RW FLT3JDATAR Register */
  __IOM uint32_t  FLT3RDATAR;                               /*!< Offset: 0x29c RW FLT3RDATAR Register */
  __IOM uint32_t  FLT3AWHTR;                                /*!< Offset: 0x2a0 RW FLT3AWHTR Register */
  __IOM uint32_t  FLT3AWLTR;                                /*!< Offset: 0x2a4 RW FLT3AWLTR Register */
  __IOM uint32_t  FLT3AWSR;                                 /*!< Offset: 0x2a8 RW FLT3AWSR Register */
  __IOM uint32_t  FLT3AWCFR;                                /*!< Offset: 0x2ac RW FLT3AWCFR Register */
  __IOM uint32_t  FLT3EXMAX;                                /*!< Offset: 0x2b0 RW FLT3EXMAX Register */
  __IOM uint32_t  FLT3EXMIN;                                /*!< Offset: 0x2b4 RW FLT3EXMIN Register */
  __IOM uint32_t  FLT3CNVTIMR;                              /*!< Offset: 0x2b8 RW FLT3CNVTIMR Register */
  __IM  uint32_t  RESERVECD175[17];                         /*!< Offset: 0x2bc RO RESERVECD175[17] Register */
  __IOM uint32_t  FLT4CR1;                                  /*!< Offset: 0x300 RW FLT4CR1 Register */
  __IOM uint32_t  FLT4CR2;                                  /*!< Offset: 0x304 RW FLT4CR2 Register */
  __IOM uint32_t  FLT4ISR;                                  /*!< Offset: 0x308 RW FLT4ISR Register */
  __IOM uint32_t  FLT4ICR;                                  /*!< Offset: 0x30c RW FLT4ICR Register */
  __IOM uint32_t  FLT4JCHGR;                                /*!< Offset: 0x310 RW FLT4JCHGR Register */
  __IOM uint32_t  FLT4FCR;                                  /*!< Offset: 0x314 RW FLT4FCR Register */
  __IOM uint32_t  FLT4JDATAR;                               /*!< Offset: 0x318 RW FLT4JDATAR Register */
  __IOM uint32_t  FLT4RDATAR;                               /*!< Offset: 0x31c RW FLT4RDATAR Register */
  __IOM uint32_t  FLT4AWHTR;                                /*!< Offset: 0x320 RW FLT4AWHTR Register */
  __IOM uint32_t  FLT4AWLTR;                                /*!< Offset: 0x324 RW FLT4AWLTR Register */
  __IOM uint32_t  FLT4AWSR;                                 /*!< Offset: 0x328 RW FLT4AWSR Register */
  __IOM uint32_t  FLT4AWCFR;                                /*!< Offset: 0x32c RW FLT4AWCFR Register */
  __IOM uint32_t  FLT4EXMAX;                                /*!< Offset: 0x330 RW FLT4EXMAX Register */
  __IOM uint32_t  FLT4EXMIN;                                /*!< Offset: 0x334 RW FLT4EXMIN Register */
  __IOM uint32_t  FLT4CNVTIMR;                              /*!< Offset: 0x338 RW FLT4CNVTIMR Register */
  __IM  uint32_t  RESERVECD207[17];                         /*!< Offset: 0x33c RO RESERVECD207[17] Register */
  __IOM uint32_t  FLT5CR1;                                  /*!< Offset: 0x380 RW FLT5CR1 Register */
  __IOM uint32_t  FLT5CR2;                                  /*!< Offset: 0x384 RW FLT5CR2 Register */
  __IOM uint32_t  FLT5ISR;                                  /*!< Offset: 0x388 RW FLT5ISR Register */
  __IOM uint32_t  FLT5ICR;                                  /*!< Offset: 0x38c RW FLT5ICR Register */
  __IOM uint32_t  FLT5JCHGR;                                /*!< Offset: 0x390 RW FLT5JCHGR Register */
  __IOM uint32_t  FLT5FCR;                                  /*!< Offset: 0x394 RW FLT5FCR Register */
  __IOM uint32_t  FLT5JDATAR;                               /*!< Offset: 0x398 RW FLT5JDATAR Register */
  __IOM uint32_t  FLT5RDATAR;                               /*!< Offset: 0x39c RW FLT5RDATAR Register */
  __IOM uint32_t  FLT5AWHTR;                                /*!< Offset: 0x3a0 RW FLT5AWHTR Register */
  __IOM uint32_t  FLT5AWLTR;                                /*!< Offset: 0x3a4 RW FLT5AWLTR Register */
  __IOM uint32_t  FLT5AWSR;                                 /*!< Offset: 0x3a8 RW FLT5AWSR Register */
  __IOM uint32_t  FLT5AWCFR;                                /*!< Offset: 0x3ac RW FLT5AWCFR Register */
  __IOM uint32_t  FLT5EXMAX;                                /*!< Offset: 0x3b0 RW FLT5EXMAX Register */
  __IOM uint32_t  FLT5EXMIN;                                /*!< Offset: 0x3b4 RW FLT5EXMIN Register */
  __IOM uint32_t  FLT5CNVTIMR;                              /*!< Offset: 0x3b8 RW FLT5CNVTIMR Register */
  __IM  uint32_t  RESERVECD239[269];                        /*!< Offset: 0x3bc RO RESERVECD239[269] Register */
  __IOM uint32_t  HWCFGR;                                   /*!< Offset: 0x7f0 RW HWCFGR Register */
  __IOM uint32_t  VERR;                                     /*!< Offset: 0x7f4 RW VERR Register */
  __IOM uint32_t  ACTIVE;                                   /*!< Offset: 0x7f8 RW ACTIVE Register */
}DFSDM_TypeDef;

/**
  * \brief  qspi Register Structure definition
  */
typedef struct {
  __IOM uint32_t  SCKDIV;                                   /*!< Offset: 0x0 RW SCKDIV Register */
  __IOM uint32_t  SCKMODE;                                  /*!< Offset: 0x4 RW SCKMODE Register */
  __IOM uint32_t  DDR_SCKSAMPLE;                            /*!< Offset: 0x8 RW DDR SCKSAMPLE Register */
  __IOM uint32_t  FORCE;                                    /*!< Offset: 0xc RW FORCE Register */
  __IOM uint32_t  CSID;                                     /*!< Offset: 0x10 RW CSID Register */
  __IOM uint32_t  CSDEF;                                    /*!< Offset: 0x14 RW CSDEF Register */
  __IOM uint32_t  CSMODE;                                   /*!< Offset: 0x18 RW CSMODE Register */
  __IOM uint32_t  VERSION;                                  /*!< Offset: 0x1c RW VERSION Register */
  __IM  uint32_t  RESERVECD8[2];                            /*!< Offset: 0x20 RO RESERVECD8[2] Register */
  __IOM uint32_t  DELAY0;                                   /*!< Offset: 0x28 RW DELAY0 Register */
  __IOM uint32_t  DELAY1;                                   /*!< Offset: 0x2c RW DELAY1 Register */
  __IOM uint32_t  FIFO_NUM;                                 /*!< Offset: 0x30 RW FIFO NUM Register */
  __IOM uint32_t  TSIZE;                                    /*!< Offset: 0x34 RW TSIZE Register */
  __IOM uint32_t  RSIZE;                                    /*!< Offset: 0x38 RW RSIZE Register */
  __IM  uint32_t  RESERVECD15[1];                           /*!< Offset: 0x3c RO RESERVECD15[1] Register */
  __IOM uint32_t  FMT;                                      /*!< Offset: 0x40 RW FMT Register */
  __IM  uint32_t  RESERVECD17[1];                           /*!< Offset: 0x44 RO RESERVECD17[1] Register */
  __IOM uint32_t  TXDATA;                                   /*!< Offset: 0x48 RW TXDATA Register */
  __IOM uint32_t  RXDATA;                                   /*!< Offset: 0x4c RW RXDATA Register */
  __IOM uint32_t  TX_MARK;                                  /*!< Offset: 0x50 RW TX MARK Register */
  __IOM uint32_t  RX_MARK;                                  /*!< Offset: 0x54 RW RX MARK Register */
  __IM  uint32_t  RESERVECD22[6];                           /*!< Offset: 0x58 RO RESERVECD22[6] Register */
  __IOM uint32_t  IE;                                       /*!< Offset: 0x70 RW IE Register */
  __IOM uint32_t  IP;                                       /*!< Offset: 0x74 RW IP Register */
  __IM  uint32_t  RESERVECD30[1];                           /*!< Offset: 0x78 RO RESERVECD30[1] Register */
  __IOM uint32_t  STATUS;                                   /*!< Offset: 0x7c RW STATUS Register */
  __IOM uint32_t  SDR_SCKSAMPLE;                            /*!< Offset: 0x80 RW SDR SCKSAMPLE Register */
  __IOM uint32_t  CR;                                       /*!< Offset: 0x84 RW CR Register */
}QSPI_TypeDef;

/**
  * \brief  qspi_xip Register Structure definition
  */
typedef struct {
  __IOM uint32_t  SCKDIV;                                   /*!< Offset: 0x0 RW SCKDIV Register */
  __IOM uint32_t  SCKMODE;                                  /*!< Offset: 0x4 RW SCKMODE Register */
  __IOM uint32_t  DDR_SCKSAMPLE;                            /*!< Offset: 0x8 RW DDR SCKSAMPLE Register */
  __IOM uint32_t  FORCE;                                    /*!< Offset: 0xc RW FORCE Register */
  __IOM uint32_t  CSID;                                     /*!< Offset: 0x10 RW CSID Register */
  __IOM uint32_t  CSDEF;                                    /*!< Offset: 0x14 RW CSDEF Register */
  __IOM uint32_t  CSMODE;                                   /*!< Offset: 0x18 RW CSMODE Register */
  __IOM uint32_t  VERSION;                                  /*!< Offset: 0x1c RW VERSION Register */
  __IOM uint32_t  ADDR_WRAP;                                /*!< Offset: 0x20 RW ADDR WRAP Register */
  __IOM uint32_t  BOUNDARY_CFG;                             /*!< Offset: 0x24 RW BOUNDARY CFG Register */
  __IOM uint32_t  DELAY0;                                   /*!< Offset: 0x28 RW DELAY0 Register */
  __IOM uint32_t  DELAY1;                                   /*!< Offset: 0x2c RW DELAY1 Register */
  __IOM uint32_t  FIFO_NUM;                                 /*!< Offset: 0x30 RW FIFO NUM Register */
  __IOM uint32_t  TSIZE;                                    /*!< Offset: 0x34 RW TSIZE Register */
  __IOM uint32_t  RSIZE;                                    /*!< Offset: 0x38 RW RSIZE Register */
  __IM  uint32_t  RESERVECD15[1];                           /*!< Offset: 0x3c RO RESERVECD15[1] Register */
  __IOM uint32_t  FMT;                                      /*!< Offset: 0x40 RW FMT Register */
  __IM  uint32_t  RESERVECD17[1];                           /*!< Offset: 0x44 RO RESERVECD17[1] Register */
  __IOM uint32_t  TXDATA;                                   /*!< Offset: 0x48 RW TXDATA Register */
  __IOM uint32_t  RXDATA;                                   /*!< Offset: 0x4c RW RXDATA Register */
  __IOM uint32_t  TX_MARK;                                  /*!< Offset: 0x50 RW TX MARK Register */
  __IOM uint32_t  RX_MARK;                                  /*!< Offset: 0x54 RW RX MARK Register */
  __IM  uint32_t  RESERVECD22[2];                           /*!< Offset: 0x58 RO RESERVECD22[2] Register */
  __IOM uint32_t  FCTRL;                                    /*!< Offset: 0x60 RW FCTRL Register */
  __IOM uint32_t  FFMT;                                     /*!< Offset: 0x64 RW FFMT Register */
  __IM  uint32_t  RESERVECD26[2];                           /*!< Offset: 0x68 RO RESERVECD26[2] Register */
  __IOM uint32_t  IE;                                       /*!< Offset: 0x70 RW IE Register */
  __IOM uint32_t  IP;                                       /*!< Offset: 0x74 RW IP Register */
  __IOM uint32_t  FFMT1;                                    /*!< Offset: 0x78 RW FFMT1 Register */
  __IOM uint32_t  STATUS;                                   /*!< Offset: 0x7c RW STATUS Register */
  __IOM uint32_t  SDR_SCKSAMPLE;                            /*!< Offset: 0x80 RW SDR SCKSAMPLE Register */
  __IOM uint32_t  CR;                                       /*!< Offset: 0x84 RW CR Register */
}QSPI_XIP_TypeDef;

typedef struct {
    __IOM uint32_t SYSRESET;
    __IOM uint32_t NMI;
    __IOM uint32_t DCLS;
} MISC_CTL_TypeDef;

/**
  * \brief  iwdg Register Structure definition
  */
typedef struct {
  __IOM uint32_t  KR;                                       /*!< Offset: 0x0 RW KR Register */
  __IOM uint32_t  PR;                                       /*!< Offset: 0x4 RW PR Register */
  __IOM uint32_t  RLR;                                      /*!< Offset: 0x8 RW RLR Register */
  __IM  uint32_t  RESERVECD3[5];                            /*!< Offset: 0xc RO RESERVECD3[5] Register */
  __IOM uint32_t  VER;                                      /*!< Offset: 0x20 RW VER Register */
}IWDG_TypeDef;

/**
  * \brief  wwdg Register Structure definition
  */
typedef struct {
  __IOM uint32_t  CR;                                       /*!< Offset: 0x0 RW CR Register */
  __IOM uint32_t  CFR;                                      /*!< Offset: 0x4 RW CFR Register */
  __IOM uint32_t  SR;                                       /*!< Offset: 0x8 RW SR Register */
  __IOM uint32_t  VER;                                      /*!< Offset: 0xc RW VER Register */
}WWDG_TypeDef;

/**
  * \brief  rtc Register Structure definition
  */
typedef struct {
  __IOM uint32_t  CRH;                                      /*!< Offset: 0x0 RW CRH Register */
  __IOM uint32_t  CRL;                                      /*!< Offset: 0x4 RW CRL Register */
  __IOM uint32_t  PRL;                                      /*!< Offset: 0x8 RW PRL Register */
  __IOM uint32_t  DIV;                                      /*!< Offset: 0xc RW DIV Register */
  __IOM uint32_t  CNTH;                                     /*!< Offset: 0x10 RW CNTH Register */
  __IOM uint32_t  CNTL;                                     /*!< Offset: 0x14 RW CNTL Register */
  __IOM uint32_t  ALRH;                                     /*!< Offset: 0x18 RW ALRH Register */
  __IOM uint32_t  ALRL;                                     /*!< Offset: 0x1c RW ALRL Register */
  __IOM uint32_t  CALR;                                     /*!< Offset: 0x20 RW CALR Register */
  __IOM uint32_t  VERSION;                                  /*!< Offset: 0x24 RW VERSION Register */
  __IOM uint32_t  TS_CR;                                    /*!< Offset: 0x28 RW TS CR Register */
  __IOM uint32_t  TS_SR;                                    /*!< Offset: 0x2c RW TS SR Register */
  __IOM uint32_t  TS_SEC_H;                                 /*!< Offset: 0x30 RW TS SEC H Register */
  __IOM uint32_t  TS_SEC_L;                                 /*!< Offset: 0x34 RW TS SEC L Register */
  __IM  uint32_t  RESERVECD14[2];                           /*!< Offset: 0x38 RO RESERVECD14[2] Register */
  __IOM uint32_t  RTC0;                                     /*!< Offset: 0x40 RW RTC0 Register */
  __IOM uint32_t  RTC1;                                     /*!< Offset: 0x44 RW RTC1 Register */
  __IOM uint32_t  RTC2;                                     /*!< Offset: 0x48 RW RTC2 Register */
  __IOM uint32_t  RTC3;                                     /*!< Offset: 0x4c RW RTC3 Register */
  __IOM uint32_t  RTC4;                                     /*!< Offset: 0x50 RW RTC4 Register */
  __IOM uint32_t  RTC5;                                     /*!< Offset: 0x54 RW RTC5 Register */
  __IOM uint32_t  RTC6;                                     /*!< Offset: 0x58 RW RTC6 Register */
  __IOM uint32_t  RTC7;                                     /*!< Offset: 0x5c RW RTC7 Register */
  __IOM uint32_t  RTC8;                                     /*!< Offset: 0x60 RW RTC8 Register */
  __IOM uint32_t  RTC9;                                     /*!< Offset: 0x64 RW RTC9 Register */
  __IOM uint32_t  RTC10;                                    /*!< Offset: 0x68 RW RTC10 Register */
  __IOM uint32_t  RTC11;                                    /*!< Offset: 0x6c RW RTC11 Register */
  __IOM uint32_t  RTC12;                                    /*!< Offset: 0x70 RW RTC12 Register */
  __IOM uint32_t  RTC13;                                    /*!< Offset: 0x74 RW RTC13 Register */
  __IOM uint32_t  RTC14;                                    /*!< Offset: 0x78 RW RTC14 Register */
  __IOM uint32_t  RTC15;                                    /*!< Offset: 0x7c RW RTC15 Register */
  __IOM uint32_t  RTC16;                                    /*!< Offset: 0x80 RW RTC16 Register */
  __IOM uint32_t  RTC17;                                    /*!< Offset: 0x84 RW RTC17 Register */
  __IOM uint32_t  RTC18;                                    /*!< Offset: 0x88 RW RTC18 Register */
  __IOM uint32_t  RTC19;                                    /*!< Offset: 0x8c RW RTC19 Register */
  __IOM uint32_t  RTC20;                                    /*!< Offset: 0x90 RW RTC20 Register */
  __IOM uint32_t  RTC21;                                    /*!< Offset: 0x94 RW RTC21 Register */
  __IOM uint32_t  RTC22;                                    /*!< Offset: 0x98 RW RTC22 Register */
  __IOM uint32_t  RTC23;                                    /*!< Offset: 0x9c RW RTC23 Register */
  __IOM uint32_t  RTC24;                                    /*!< Offset: 0xa0 RW RTC24 Register */
  __IOM uint32_t  RTC25;                                    /*!< Offset: 0xa4 RW RTC25 Register */
  __IOM uint32_t  RTC26;                                    /*!< Offset: 0xa8 RW RTC26 Register */
  __IOM uint32_t  RTC27;                                    /*!< Offset: 0xac RW RTC27 Register */
  __IOM uint32_t  RTC28;                                    /*!< Offset: 0xb0 RW RTC28 Register */
  __IOM uint32_t  RTC29;                                    /*!< Offset: 0xb4 RW RTC29 Register */
  __IOM uint32_t  RTC30;                                    /*!< Offset: 0xb8 RW RTC30 Register */
  __IM  uint32_t  RESERVECD47[17];                          /*!< Offset: 0xbc RO RESERVECD47[17] Register */
  __IOM uint32_t  TAMP_CR;                                  /*!< Offset: 0x100 RW TAMP CR Register */
  __IOM uint32_t  TAMP_FLTCR;                               /*!< Offset: 0x104 RW TAMP FLTCR Register */
  __IOM uint32_t  TAMP_SR;                                  /*!< Offset: 0x108 RW TAMP SR Register */
}RTC_TypeDef;

/**
  * \brief  advanced_timer Register Structure definition
  */
typedef struct {
  __IOM uint32_t  TIM_CR1;                                  /*!< Offset: 0x0 RW TIM CR1 Register */
  __IOM uint32_t  TIM_CR2;                                  /*!< Offset: 0x4 RW TIM CR2 Register */
  __IOM uint32_t  TIM_SMCR;                                 /*!< Offset: 0x8 RW TIM SMCR Register */
  __IOM uint32_t  TIM_DIER;                                 /*!< Offset: 0xc RW TIM DIER Register */
  __IOM uint32_t  TIM_SR;                                   /*!< Offset: 0x10 RW TIM SR Register */
  __IOM uint32_t  TIM_EGR;                                  /*!< Offset: 0x14 RW TIM EGR Register */
  __IOM uint32_t  TIM_CCMR1;                                /*!< Offset: 0x18 RW TIM CCMR1 Register */
  __IOM uint32_t  TIM_CCMR2;                                /*!< Offset: 0x1c RW TIM CCMR2 Register */
  __IOM uint32_t  TIM_CCER;                                 /*!< Offset: 0x20 RW TIM CCER Register */
  __IOM uint32_t  TIM_CNT;                                  /*!< Offset: 0x24 RW TIM CNT Register */
  __IOM uint32_t  TIM_PSC;                                  /*!< Offset: 0x28 RW TIM PSC Register */
  __IOM uint32_t  TIM_ARR;                                  /*!< Offset: 0x2c RW TIM ARR Register */
  __IOM uint32_t  TIM_RCR;                                  /*!< Offset: 0x30 RW TIM RCR Register */
  __IOM uint32_t  TIM_CCR1;                                 /*!< Offset: 0x34 RW TIM CCR1 Register */
  __IOM uint32_t  TIM_CCR2;                                 /*!< Offset: 0x38 RW TIM CCR2 Register */
  __IOM uint32_t  TIM_CCR3;                                 /*!< Offset: 0x3c RW TIM CCR3 Register */
  __IOM uint32_t  TIM_CCR4;                                 /*!< Offset: 0x40 RW TIM CCR4 Register */
  __IOM uint32_t  TIM_BDTR;                                 /*!< Offset: 0x44 RW TIM BDTR Register */
  __IOM uint32_t  TIM_DCR;                                  /*!< Offset: 0x48 RW TIM DCR Register */
  __IOM uint32_t  TIM_DMAR;                                 /*!< Offset: 0x4c RW TIM DMAR Register */
  __IOM uint32_t  TIM_VERSION;                              /*!< Offset: 0x50 RW TIM VERSION Register */
  __IOM uint32_t  TIM_IC_PSC_REP;                           /*!< Offset: 0x54 RW TIM IC PSC REP Register */
  __IOM uint32_t  TIM_AF1;                                  /*!< Offset: 0x58 RW TIM AF1 Register */
  __IOM uint32_t  TIM_AF2;                                  /*!< Offset: 0x5c RW TIM AF2 Register */
  __IOM uint32_t  TIM_TISEL;                                /*!< Offset: 0x60 RW TIM TISEL Register */
  __IOM uint32_t  TIM_OUTPUT_DELAY;                         /*!< Offset: 0x64 RW TIM OUTPUT DELAY Register */
}ADVANCED_TIMER_TypeDef;

/**
  * \brief  basic_timer Register Structure definition
  */
typedef struct {
  __IOM uint32_t  CR1;                                      /*!< Offset: 0x0 RW CR1 Register */
  __IOM uint32_t  CR2;                                      /*!< Offset: 0x4 RW CR2 Register */
  __IM  uint32_t  RESERVECD2[1];                            /*!< Offset: 0x8 RO RESERVECD2[1] Register */
  __IOM uint32_t  DIER;                                     /*!< Offset: 0xc RW DIER Register */
  __IOM uint32_t  SR;                                       /*!< Offset: 0x10 RW SR Register */
  __IOM uint32_t  EGR;                                      /*!< Offset: 0x14 RW EGR Register */
  __IM  uint32_t  RESERVECD6[3];                            /*!< Offset: 0x18 RO RESERVECD6[3] Register */
  __IOM uint32_t  CNT;                                      /*!< Offset: 0x24 RW CNT Register */
  __IOM uint32_t  PSC;                                      /*!< Offset: 0x28 RW PSC Register */
  __IOM uint32_t  ARR;                                      /*!< Offset: 0x2c RW ARR Register */
  __IOM uint32_t  IP_VERSION;                               /*!< Offset: 0x30 RW IP VERSION Register */
}BASIC_TIMER_TypeDef;

/**
  * \brief  xec_gen2 Register Structure definition
  */
typedef struct {
  __IOM uint32_t  CTRL_REG;                                 /*!< Offset: 0x0 RW CTRL REG Register */
  __IOM uint32_t  IPG_REG;                                  /*!< Offset: 0x4 RW IPG REG Register */
  __IOM uint32_t  HALF_CTRL_REG;                            /*!< Offset: 0x8 RW HALF CTRL REG Register */
  __IOM uint32_t  MTU_REG;                                  /*!< Offset: 0xc RW MTU REG Register */
  __IOM uint32_t  STAD_LO_REG;                              /*!< Offset: 0x10 RW STAD LO REG Register */
  __IOM uint32_t  STAD_HI_REG;                              /*!< Offset: 0x14 RW STAD HI REG Register */
  __IOM uint32_t  LPI_REG;                                  /*!< Offset: 0x18 RW LPI REG Register */
  __IOM uint32_t  RX_HASH_TABLE1_REG;                       /*!< Offset: 0x1c RW RX HASH TABLE1 REG Register */
  __IOM uint32_t  RX_HASH_TABLE2_REG;                       /*!< Offset: 0x20 RW RX HASH TABLE2 REG Register */
  __IOM uint32_t  SRAM_CTRL_REG_1;                          /*!< Offset: 0x24 RW SRAM CTRL REG 1 Register */
  __IOM uint32_t  SRAM_CTRL_REG_2;                          /*!< Offset: 0x28 RW SRAM CTRL REG 2 Register */
  __IOM uint32_t  SRAM_CTRL_REG_3;                          /*!< Offset: 0x2c RW SRAM CTRL REG 3 Register */
  __IOM uint32_t  SRAM_CTRL_REG_4;                          /*!< Offset: 0x30 RW SRAM CTRL REG 4 Register */
  __IOM uint32_t  SRAM_CTRL_REG_5;                          /*!< Offset: 0x34 RW SRAM CTRL REG 5 Register */
  __IOM uint32_t  SRAM_CTRL_REG_6;                          /*!< Offset: 0x38 RW SRAM CTRL REG 6 Register */
  __IOM uint32_t  DESCRIPTOR_CTRL_REG_1;                    /*!< Offset: 0x3c RW DESCRIPTOR CTRL REG 1 Register */
  __IOM uint32_t  DESCRIPTOR_CTRL_REG_2;                    /*!< Offset: 0x40 RW DESCRIPTOR CTRL REG 2 Register */
  __IOM uint32_t  DESCRIPTOR_CTRL_REG_3;                    /*!< Offset: 0x44 RW DESCRIPTOR CTRL REG 3 Register */
  __IOM uint32_t  DESCRIPTOR_CTRL_REG_4;                    /*!< Offset: 0x48 RW DESCRIPTOR CTRL REG 4 Register */
  __IOM uint32_t  DESCRIPTOR_CTRL_REG_5;                    /*!< Offset: 0x4c RW DESCRIPTOR CTRL REG 5 Register */
  __IOM uint32_t  DESCRIPTOR_CTRL_REG_6;                    /*!< Offset: 0x50 RW DESCRIPTOR CTRL REG 6 Register */
  __IOM uint32_t  DESCRIPTOR_CTRL_REG_7;                    /*!< Offset: 0x54 RW DESCRIPTOR CTRL REG 7 Register */
  __IOM uint32_t  CMB_BASE_ADDR_HI;                         /*!< Offset: 0x58 RW CMB BASE ADDR HI Register */
  __IOM uint32_t  CMB_BASE_ADDR_LO;                         /*!< Offset: 0x5c RW CMB BASE ADDR LO Register */
  __IOM uint32_t  DMA_BURST_CTRL_1;                         /*!< Offset: 0x60 RW DMA BURST CTRL 1 Register */
  __IOM uint32_t  DMA_BURST_CTRL_2;                         /*!< Offset: 0x64 RW DMA BURST CTRL 2 Register */
  __IOM uint32_t  FC_WATERMARK_REG;                         /*!< Offset: 0x68 RW FC WATERMARK REG Register */
  __IOM uint32_t  CMB_CTR_REG;                              /*!< Offset: 0x6c RW CMB CTR REG Register */
  __IOM uint32_t  MAILBOX_REG_1;                            /*!< Offset: 0x70 RW MAILBOX REG 1 Register */
  __IOM uint32_t  MAILBOX_REG_2;                            /*!< Offset: 0x74 RW MAILBOX REG 2 Register */
  __IOM uint32_t  INT_STA_REG;                              /*!< Offset: 0x78 RW INT STA REG Register */
  __IOM uint32_t  INT_MSK_REG;                              /*!< Offset: 0x7c RW INT MSK REG Register */
  __IOM uint32_t  INTR_TIMER2_REG;                          /*!< Offset: 0x80 RW INTR TIMER2 REG Register */
  __IOM uint32_t  RX_OK;                                    /*!< Offset: 0x84 RW RX OK Register */
  __IOM uint32_t  RX_BCAST;                                 /*!< Offset: 0x88 RW RX BCAST Register */
  __IOM uint32_t  RX_MCAST;                                 /*!< Offset: 0x8c RW RX MCAST Register */
  __IOM uint32_t  RX_PAUSE;                                 /*!< Offset: 0x90 RW RX PAUSE Register */
  __IOM uint32_t  RX_LLDP;                                  /*!< Offset: 0x94 RW RX LLDP Register */
  __IOM uint32_t  RX_FCS_ERR;                               /*!< Offset: 0x98 RW RX FCS ERR Register */
  __IOM uint32_t  RX_LEN_ERR;                               /*!< Offset: 0x9c RW RX LEN ERR Register */
  __IOM uint32_t  RX_BYTE_CNT;                              /*!< Offset: 0xa0 RW RX BYTE CNT Register */
  __IOM uint32_t  RX_RUNT;                                  /*!< Offset: 0xa4 RW RX RUNT Register */
  __IOM uint32_t  RX_FRAGMENT;                              /*!< Offset: 0xa8 RW RX FRAGMENT Register */
  __IOM uint32_t  RX_SIZE_64;                               /*!< Offset: 0xac RW RX SIZE 64 Register */
  __IOM uint32_t  RX_SIZE_65TO127;                          /*!< Offset: 0xb0 RW RX SIZE 65TO127 Register */
  __IOM uint32_t  RX_SIZE_128TO255;                         /*!< Offset: 0xb4 RW RX SIZE 128TO255 Register */
  __IOM uint32_t  RX_SIZE_256TO511;                         /*!< Offset: 0xb8 RW RX SIZE 256TO511 Register */
  __IOM uint32_t  RX_SIZE_512TO1023;                        /*!< Offset: 0xbc RW RX SIZE 512TO1023 Register */
  __IOM uint32_t  RX_SIZE_1024TO1518;                       /*!< Offset: 0xc0 RW RX SIZE 1024TO1518 Register */
  __IOM uint32_t  RX_SIZE_1519TOMAX;                        /*!< Offset: 0xc4 RW RX SIZE 1519TOMAX Register */
  __IOM uint32_t  RX_OVERSIZE;                              /*!< Offset: 0xc8 RW RX OVERSIZE Register */
  __IOM uint32_t  RX_OVERFLOW;                              /*!< Offset: 0xcc RW RX OVERFLOW Register */
  __IOM uint32_t  RX_NIBBLE_ERR;                            /*!< Offset: 0xd0 RW RX NIBBLE ERR Register */
  __IOM uint32_t  RX_BCAST_BYTE_CNT;                        /*!< Offset: 0xd4 RW RX BCAST BYTE CNT Register */
  __IOM uint32_t  RX_MCAST_BYTE_CNT;                        /*!< Offset: 0xd8 RW RX MCAST BYTE CNT Register */
  __IOM uint32_t  RX_ADDR_ERR;                              /*!< Offset: 0xdc RW RX ADDR ERR Register */
  __IOM uint32_t  TX_OK;                                    /*!< Offset: 0xe0 RW TX OK Register */
  __IOM uint32_t  TX_BCAST;                                 /*!< Offset: 0xe4 RW TX BCAST Register */
  __IOM uint32_t  TX_MCAST;                                 /*!< Offset: 0xe8 RW TX MCAST Register */
  __IOM uint32_t  TX_PAUSE;                                 /*!< Offset: 0xec RW TX PAUSE Register */
  __IOM uint32_t  TX_DEFFER;                                /*!< Offset: 0xf0 RW TX DEFFER Register */
  __IOM uint32_t  TX_BYTE_CNT;                              /*!< Offset: 0xf4 RW TX BYTE CNT Register */
  __IOM uint32_t  TX_SIZE_64B;                              /*!< Offset: 0xf8 RW TX SIZE 64B Register */
  __IOM uint32_t  TX_SIZE_65TO127;                          /*!< Offset: 0xfc RW TX SIZE 65TO127 Register */
  __IOM uint32_t  TX_SIZE_128TO255;                         /*!< Offset: 0x100 RW TX SIZE 128TO255 Register */
  __IOM uint32_t  TX_SIZE_256TO511;                         /*!< Offset: 0x104 RW TX SIZE 256TO511 Register */
  __IOM uint32_t  TX_SIZE_512TO1023;                        /*!< Offset: 0x108 RW TX SIZE 512TO1023 Register */
  __IOM uint32_t  TX_SIZE_1024TO1518;                       /*!< Offset: 0x10c RW TX SIZE 1024TO1518 Register */
  __IOM uint32_t  TX_SIZE_1519TOMAX;                        /*!< Offset: 0x110 RW TX SIZE 1519TOMAX Register */
  __IOM uint32_t  TX_SINGLE_COL;                            /*!< Offset: 0x114 RW TX SINGLE COL Register */
  __IOM uint32_t  TX_MULT_COL;                              /*!< Offset: 0x118 RW TX MULT COL Register */
  __IOM uint32_t  TX_LATE_COL;                              /*!< Offset: 0x11c RW TX LATE COL Register */
  __IOM uint32_t  TX_ABORT_COL;                             /*!< Offset: 0x120 RW TX ABORT COL Register */
  __IOM uint32_t  TX_UNDERRUN;                              /*!< Offset: 0x124 RW TX UNDERRUN Register */
  __IOM uint32_t  TX_LENGTH_ERR;                            /*!< Offset: 0x128 RW TX LENGTH ERR Register */
  __IOM uint32_t  TX_TRUNC;                                 /*!< Offset: 0x12c RW TX TRUNC Register */
  __IOM uint32_t  TX_BCAST_BYTE_CNT;                        /*!< Offset: 0x130 RW TX BCAST BYTE CNT Register */
  __IOM uint32_t  TX_MCAST_BYTE_CNT;                        /*!< Offset: 0x134 RW TX MCAST BYTE CNT Register */
  __IOM uint32_t  MDIO_CTRL_REG_1;                          /*!< Offset: 0x138 RW MDIO CTRL REG 1 Register */
  __IOM uint32_t  MDIO_CTRL_REG_2;                          /*!< Offset: 0x13c RW MDIO CTRL REG 2 Register */
  __IOM uint32_t  MDIO_STATUS_REG;                          /*!< Offset: 0x140 RW MDIO STATUS REG Register */
  __IOM uint32_t  DMA_BURST_REG;                            /*!< Offset: 0x144 RW DMA BURST REG Register */
  __IOM uint32_t  WATCHDOG_REG;                             /*!< Offset: 0x148 RW WATCHDOG REG Register */
  __IOM uint32_t  LOW_POWER_CTRL;                           /*!< Offset: 0x14c RW LOW POWER CTRL Register */
  __IOM uint32_t  XEC_STATUS;                               /*!< Offset: 0x150 RW XEC STATUS Register */
  __IOM uint32_t  DELAY_SEL;                                /*!< Offset: 0x154 RW DELAY SEL Register */
  __IOM uint32_t  SVLAN;                                    /*!< Offset: 0x158 RW SVLAN Register */
  __IOM uint32_t  DBG_TEST_REG;                             /*!< Offset: 0x15c RW DBG TEST REG Register */
  __IOM uint32_t  DBG_REG_CTRL;                             /*!< Offset: 0x160 RW DBG REG CTRL Register */
  __IOM uint32_t  DEBUG;                                    /*!< Offset: 0x164 RW DEBUG Register */
  __IOM uint32_t  RXQ_DEBUG;                                /*!< Offset: 0x168 RW RXQ DEBUG Register */
  __IOM uint32_t  TXQ_DEBUG;                                /*!< Offset: 0x16c RW TXQ DEBUG Register */
  __IOM uint32_t  DMA_DEBUG;                                /*!< Offset: 0x170 RW DMA DEBUG Register */
  __IOM uint32_t  IP_VERSION;                               /*!< Offset: 0x174 RW IP VERSION Register */
  __IOM uint32_t  SOFT_RESET;                               /*!< Offset: 0x178 RW SOFT RESET Register */
  __IM  uint32_t  RESERVECD95[131];                         /*!< Offset: 0x17c RO RESERVECD95[131] Register */
  __IOM uint32_t  PAD_CTRL;                                 /*!< Offset: 0x388 RW PAD CTRL Register */

}XEC_GEN2_TypeDef;

/**
  * \brief  nacc Register Structure definition
  */
typedef struct {
  __IOM uint32_t  NACC_CTRL;                                /*!< Offset: 0x0 RW NACC CTRL Register */
  __IOM uint32_t  NACC_KERNEL;                              /*!< Offset: 0x4 RW NACC KERNEL Register */
  __IOM uint32_t  NACC_IN_FM;                               /*!< Offset: 0x8 RW NACC IN FM Register */
  __IOM uint32_t  NACC_OUT_FM;                              /*!< Offset: 0xc RW NACC OUT FM Register */
  __IOM uint32_t  NACC_PADDING;                             /*!< Offset: 0x10 RW NACC PADDING Register */
  __IOM uint32_t  NACC_INT_EN;                              /*!< Offset: 0x14 RW NACC INT EN Register */
  __IOM uint32_t  NACC_INT_STATUS;                          /*!< Offset: 0x18 RW NACC INT STATUS Register */
  __IOM uint32_t  NACC_ELEMENTWISE;                         /*!< Offset: 0x1c RW NACC ELEMENTWISE Register */
  __IOM uint32_t  NACC_QUANT_MUL_DMA_ADDR;                  /*!< Offset: 0x20 RW NACC QUANT MUL DMA ADDR Register */
  __IOM uint32_t  NACC_QUANT_SHIFT_DMA_ADDR;                /*!< Offset: 0x24 RW NACC QUANT SHIFT DMA ADDR Register */
  __IOM uint32_t  NACC_ACT_MAX;                             /*!< Offset: 0x28 RW NACC ACT MAX Register */
  __IOM uint32_t  NACC_ACT_MIN;                             /*!< Offset: 0x2c RW NACC ACT MIN Register */
  __IOM uint32_t  NACC_FUSE_PARA1;                          /*!< Offset: 0x30 RW NACC FUSE PARA1 Register */
  __IOM uint32_t  NACC_FUSE_PARA2;                          /*!< Offset: 0x34 RW NACC FUSE PARA2 Register */
  __IOM uint32_t  NACC_ACT_PARA;                            /*!< Offset: 0x38 RW NACC ACT PARA Register */
  __IOM uint32_t  NACC_IN_ACT_DMA_ADDR;                     /*!< Offset: 0x3c RW NACC IN ACT DMA ADDR Register */
  __IOM uint32_t  NACC_BIAS_DMA_ADDR;                       /*!< Offset: 0x40 RW NACC BIAS DMA ADDR Register */
  __IOM uint32_t  NACC_IN_K_DMA_ADDR;                       /*!< Offset: 0x44 RW NACC IN K DMA ADDR Register */
  __IOM uint32_t  NACC_IN_FM_DMA_ADDR;                      /*!< Offset: 0x48 RW NACC IN FM DMA ADDR Register */
  __IOM uint32_t  NACC_OUT_DMA_ADDR;                        /*!< Offset: 0x4c RW NACC OUT DMA ADDR Register */
  __IOM uint32_t  NACC_IN_ACT_DMA_ADDR_H;                   /*!< Offset: 0x50 RW NACC IN ACT DMA ADDR H Register */
  __IOM uint32_t  NACC_BIAS_DMA_ADDR_H;                     /*!< Offset: 0x54 RW NACC BIAS DMA ADDR H Register */
  __IOM uint32_t  NACC_IN_K_DMA_ADDR_H;                     /*!< Offset: 0x58 RW NACC IN K DMA ADDR H Register */
  __IOM uint32_t  NACC_IN_FM_DMA_ADDR_H;                    /*!< Offset: 0x5c RW NACC IN FM DMA ADDR H Register */
  __IOM uint32_t  NACC_OUT_DMA_ADDR_H;                      /*!< Offset: 0x60 RW NACC OUT DMA ADDR H Register */
  __IOM uint32_t  NACC_FM_OFFSET;                           /*!< Offset: 0x64 RW NACC FM OFFSET Register */
  __IOM uint32_t  NACC_DMA_OFFSET;                          /*!< Offset: 0x68 RW NACC DMA OFFSET Register */
  __IOM uint32_t  NACC_CONV_K_TRANS_LEN;                    /*!< Offset: 0x6c RW NACC CONV K TRANS LEN Register */
  __IOM uint32_t  NACC_CONV_FM_TRANS_LEN;                   /*!< Offset: 0x70 RW NACC CONV FM TRANS LEN Register */
  __IOM uint32_t  NACC_DMA_OUT_TRANS_LEN;                   /*!< Offset: 0x74 RW NACC DMA OUT TRANS LEN Register */
  __IOM uint32_t  NACC_FULL_CONV_PARA;                      /*!< Offset: 0x78 RW NACC FULL CONV PARA Register */
  __IOM uint32_t  NACC_DMA_PARA1;                           /*!< Offset: 0x7c RW NACC DMA PARA1 Register */
  __IOM uint32_t  NACC_DMA_PARA2;                           /*!< Offset: 0x80 RW NACC DMA PARA2 Register */
  __IOM uint32_t  NACC_DMA_PARA3;                           /*!< Offset: 0x84 RW NACC DMA PARA3 Register */
  __IOM uint32_t  NACC_DMA_PARA4;                           /*!< Offset: 0x88 RW NACC DMA PARA4 Register */
  __IOM uint32_t  NACC_BATCH_SIZE;                          /*!< Offset: 0x8c RW NACC BATCH SIZE Register */
  __IOM uint32_t  NACC_MEM_RANGE;                           /*!< Offset: 0x90 RW NACC MEM RANGE Register */
  __IOM uint32_t  NACC_DMA_OFFSET1;                         /*!< Offset: 0x94 RW NACC DMA OFFSET1 Register */
  __IOM uint32_t  NACC_DMA_OFFSET2;                         /*!< Offset: 0x98 RW NACC DMA OFFSET2 Register */
  __IOM uint32_t  NACC_QUANT_MUL_DMA_ADDR_H;                /*!< Offset: 0x9c RW NACC QUANT MUL DMA ADDR H Register */
  __IOM uint32_t  NACC_QUANT_SHIFT_DMA_ADDR_H;              /*!< Offset: 0xa0 RW NACC QUANT SHIFT DMA ADDR H Register */
 __IOM uint32_t  NACC_FIX_QUANT_MULT;                      /*!< Offset: 0xa4 RW NACC FIX QUANT MULT Register */
  __IOM uint32_t  NACC_FIX_QUANT_SHIFT;                     /*!< Offset: 0xa8 RW NACC FIX QUANT SHIFT Register */
  __IOM uint32_t  NACC_FM_CH;                               /*!< Offset: 0xac RW NACC FM CH Register */
  __IOM uint32_t  NACC_IN_FM_SPLIT;                         /*!< Offset: 0xb0 RW NACC IN FM SPLIT Register */
  __IOM uint32_t  NACC_OUT_FM_SPLIT;                        /*!< Offset: 0xb4 RW NACC OUT FM SPLIT Register */
  __IOM uint32_t  NACC_OUT_FM_SPLIT_LEN;                    /*!< Offset: 0xb8 RW NACC OUT FM SPLIT LEN Register */
  __IOM uint32_t  NACC_IN_FM_SPLIT_W_OFFSET;                /*!< Offset: 0xbc RW NACC IN FM SPLIT W OFFSET Register */
  __IOM uint32_t  NACC_IN_FM_SPLIT_W_OFFSET1;               /*!< Offset: 0xc0 RW NACC IN FM SPLIT W OFFSET1 Register */
  __IOM uint32_t  NACC_IN_FM_SPLIT_H_OFFSET;                /*!< Offset: 0xc4 RW NACC IN FM SPLIT H OFFSET Register */
  __IOM uint32_t  NACC_IN_FM_SPLIT_H_OFFSET1;               /*!< Offset: 0xc8 RW NACC IN FM SPLIT H OFFSET1 Register */
  __IOM uint32_t  NACC_IN_FM_SPLIT_H_OFFSET2;               /*!< Offset: 0xcc RW NACC IN FM SPLIT H OFFSET2 Register */
  __IOM uint32_t  NACC_OUT_FM_SPLIT_H_OFFSET;               /*!< Offset: 0xd0 RW NACC OUT FM SPLIT H OFFSET Register */
  __IOM uint32_t  NACC_OUT_FM_SPLIT_H_OFFSET1;              /*!< Offset: 0xd4 RW NACC OUT FM SPLIT H OFFSET1 Register */
  __IOM uint32_t  NACC_BROADCAST_CTRL;                      /*!< Offset: 0xd8 RW NACC BROADCAST CTRL Register */
  __IOM uint32_t  NACC_BROADCAST_CTRL1;                     /*!< Offset: 0xdc RW NACC BROADCAST CTRL1 Register */
  __IOM uint32_t  NACC_BROADCAST_DMA;                       /*!< Offset: 0xe0 RW NACC BROADCAST DMA Register */
  __IOM uint32_t  NACC_BROADCAST_SPLIT;                     /*!< Offset: 0xe4 RW NACC BROADCAST SPLIT Register */
  __IOM uint32_t  NACC_ELEMENT_QUANT1_MULT;                 /*!< Offset: 0xe8 RW NACC ELEMENT QUANT1 MULT Register */
  __IOM uint32_t  NACC_ELEMENT_QUANT1_SHIFT;                /*!< Offset: 0xec RW NACC ELEMENT QUANT1 SHIFT Register */
  __IOM uint32_t  NACC_ELEMENT_QUANT2_MULT;                 /*!< Offset: 0xf0 RW NACC ELEMENT QUANT2 MULT Register */
  __IOM uint32_t  NACC_ELEMENT_QUANT2_SHIFT;                /*!< Offset: 0xf4 RW NACC ELEMENT QUANT2 SHIFT Register */
  __IOM uint32_t  NACC_PARA_MEM_RANGE;                      /*!< Offset: 0xf8 RW NACC PARA MEM RANGE Register */
  __IOM uint32_t  NACC_VERSION;                             /*!< Offset: 0xfc RW NACC VERSION Register */
}NACC_TypeDef;

/**
 ** @brief MAILBOX
 **/
typedef struct {  /*!< MAILBOX Structure */
    __IOM uint32_t  IP_VER;                                   /*!< Offset: 0x0 RW IP VER Register */
    __IOM uint32_t  GIT_VER;                                  /*!< Offset: 0x4 RW GIT VER Register */
    __IOM uint32_t  CSR;                                      /*!< Offset: 0x8 RW CSR Register */
    __IOM uint32_t  RESET;                                    /*!< Offset: 0xc RW RESET Register */
    __IOM uint32_t  LINKID0;                                  /*!< Offset: 0x10 RW LINKID0 Register */
    __IOM uint32_t  LINKID1;                                  /*!< Offset: 0x14 RW LINKID1 Register, MAILBOX_AVALIABLE_MAX_NUM > 4, the register is valid otherwise reserved */

    __IOM uint32_t  LOCKOUT0;                                 /*!< Offset: 0x18 RW LOCKOUT0 Register */

    __IOM uint32_t  LOCKOUT1;                                 /*!< Offset: 0x1C RW LOCKOUT1 Register, MAILBOX_AVALIABLE_MAX_NUM > 1, the register is valid otherwise reserved */

    __IOM uint32_t  LOCKOUT2;                                 /*!< Offset: 0x20 RW LOCKOUT2 Register, MAILBOX_AVALIABLE_MAX_NUM > 2, the register is valid otherwise reserved */

    __IOM uint32_t  LOCKOUT3;                                 /*!< Offset: 0x24 RW LOCKOUT3 Register, MAILBOX_AVALIABLE_MAX_NUM > 3, the register is valid otherwise reserved */

    __IOM uint32_t  LOCKOUT4;                                 /*!< Offset: 0x28 RW LOCKOUT4 Register, MAILBOX_AVALIABLE_MAX_NUM > 4, the register is valid otherwise reserved */

    __IOM uint32_t  LOCKOUT5;                                 /*!< Offset: 0x2C RW LOCKOUT5 Register, MAILBOX_AVALIABLE_MAX_NUM > 5, the register is valid otherwise reserved */

    __IOM uint32_t  LOCKOUT6;                                 /*!< Offset: 0x30 RW LOCKOUT6 Register, MAILBOX_AVALIABLE_MAX_NUM > 6, the register is valid otherwise reserved */

    __IOM uint32_t  LOCKOUT7;                                 /*!< Offset: 0x34 RW LOCKOUT7 Register, MAILBOX_AVALIABLE_MAX_NUM = 8, the register is valid otherwise reserved */

    __IOM uint32_t  INTEN;                                    /*!< Offset: 0x38 RW INTEN Register */
    __IOM uint32_t  INTST;                                    /*!< Offset: 0x3c RW INTST Register */
    __IM  uint32_t  RESERVECD16[7];                           /*!< Offset: 0x40 RO RESERVECD16[7] Register */
    __IOM uint32_t  OPT;                                      /*!< Offset: 0x5c RW OPT Register */

    /*!< when MAILBOX_ACTIVE_HOST_NUM = 1, the blow register is none exist */
    __IOM uint32_t  FROZE;                                     /*!< Offset: 0x60 RW FROZE Register, only for kernel cpu */
    __IOM uint32_t  RID_VAL[32];                               /*!< Offset: 0x64~0xE0 RW RID_VAL Register, only for kernel cpu, the valid register number equal to MAILBOX_ACTIVE_HOST_NUM */
    __IOM uint32_t  RID_MASK[32];                              /*!< Offset: 0xE4~0x160 RW RID_MASK Register, only for kernel cpuu, the valid register number equal to MAILBOX_ACTIVE_HOST_NUM */
    __IOM uint32_t  WID_VAL[32];                               /*!< Offset: 0x164~0x1E0 RW WID_VAL Register, only for kernel cpuu, the valid register number equal to MAILBOX_ACTIVE_HOST_NUM */
    __IOM uint32_t  WID_MASK[32];                              /*!< Offset: 0x1E4~0x260 RW WID_MASK Register, only for kernel cpuu, the valid register number equal to MAILBOX_ACTIVE_HOST_NUM */

} MAILBOX_TypeDef;

/**
  * \brief  frtdec Register Structure definition
  */
typedef struct {
  __IOM uint32_t  IP_VER;                                   /*!< Offset: 0x0 RW IP VER Register */
  __IOM uint32_t  GIT_VER;                                  /*!< Offset: 0x4 RW GIT VER Register */
  __IOM uint32_t  CR;                                       /*!< Offset: 0x8 RW CR Register */
  __IM  uint32_t  RESERVECD3[1];                            /*!< Offset: 0xc RO RESERVECD3[1] Register */
  __IOM uint32_t  R0CFGR;                                   /*!< Offset: 0x10 RW R0CFGR Register */
  __IOM uint32_t  R0STARTADDR;                              /*!< Offset: 0x14 RW R0STARTADDR Register */
  __IOM uint32_t  R0ENDADDR;                                /*!< Offset: 0x18 RW R0ENDADDR Register */
  __IOM uint32_t  R0NONCER0;                                /*!< Offset: 0x1c RW R0NONCER0 Register */
  __IOM uint32_t  R0NONCER1;                                /*!< Offset: 0x20 RW R0NONCER1 Register */
  __IOM uint32_t  R0KEYR0;                                  /*!< Offset: 0x24 RW R0KEYR0 Register */
  __IOM uint32_t  R0KEYR1;                                  /*!< Offset: 0x28 RW R0KEYR1 Register */
  __IOM uint32_t  R0KEYR2;                                  /*!< Offset: 0x2c RW R0KEYR2 Register */
  __IOM uint32_t  R0KEYR3;                                  /*!< Offset: 0x30 RW R0KEYR3 Register */
  __IM  uint32_t  RESERVECD13[3];                           /*!< Offset: 0x34 RO RESERVECD13[3] Register */
  __IOM uint32_t  R1CFGR;                                   /*!< Offset: 0x40 RW R1CFGR Register */
  __IOM uint32_t  R1STARTADDR;                              /*!< Offset: 0x44 RW R1STARTADDR Register */
  __IOM uint32_t  R1ENDADDR;                                /*!< Offset: 0x48 RW R1ENDADDR Register */
  __IOM uint32_t  R1NONCER0;                                /*!< Offset: 0x4c RW R1NONCER0 Register */
  __IOM uint32_t  R1NONCER1;                                /*!< Offset: 0x50 RW R1NONCER1 Register */
  __IOM uint32_t  R1KEYR0;                                  /*!< Offset: 0x54 RW R1KEYR0 Register */
  __IOM uint32_t  R1KEYR1;                                  /*!< Offset: 0x58 RW R1KEYR1 Register */
  __IOM uint32_t  R1KEYR2;                                  /*!< Offset: 0x5c RW R1KEYR2 Register */
  __IOM uint32_t  R1KEYR3;                                  /*!< Offset: 0x60 RW R1KEYR3 Register */
  __IM  uint32_t  RESERVECD25[3];                           /*!< Offset: 0x64 RO RESERVECD25[3] Register */
  __IOM uint32_t  R2CFGR;                                   /*!< Offset: 0x70 RW R2CFGR Register */
  __IOM uint32_t  R2STARTADDR;                              /*!< Offset: 0x74 RW R2STARTADDR Register */
  __IOM uint32_t  R2ENDADDR;                                /*!< Offset: 0x78 RW R2ENDADDR Register */
  __IOM uint32_t  R2NONCER0;                                /*!< Offset: 0x7c RW R2NONCER0 Register */
  __IOM uint32_t  R2NONCER1;                                /*!< Offset: 0x80 RW R2NONCER1 Register */
  __IOM uint32_t  R2KEYR0;                                  /*!< Offset: 0x84 RW R2KEYR0 Register */
  __IOM uint32_t  R2KEYR1;                                  /*!< Offset: 0x88 RW R2KEYR1 Register */
  __IOM uint32_t  R2KEYR2;                                  /*!< Offset: 0x8c RW R2KEYR2 Register */
  __IOM uint32_t  R2KEYR3;                                  /*!< Offset: 0x90 RW R2KEYR3 Register */
  __IM  uint32_t  RESERVECD37[3];                           /*!< Offset: 0x94 RO RESERVECD37[3] Register */
  __IOM uint32_t  R3CFGR;                                   /*!< Offset: 0xa0 RW R3CFGR Register */
  __IOM uint32_t  R3STARTADDR;                              /*!< Offset: 0xa4 RW R3STARTADDR Register */
  __IOM uint32_t  R3ENDADDR;                                /*!< Offset: 0xa8 RW R3ENDADDR Register */
  __IOM uint32_t  R3NONCER0;                                /*!< Offset: 0xac RW R3NONCER0 Register */
  __IOM uint32_t  R3NONCER1;                                /*!< Offset: 0xb0 RW R3NONCER1 Register */
  __IOM uint32_t  R3KEYR0;                                  /*!< Offset: 0xb4 RW R3KEYR0 Register */
  __IOM uint32_t  R3KEYR1;                                  /*!< Offset: 0xb8 RW R3KEYR1 Register */
  __IOM uint32_t  R3KEYR2;                                  /*!< Offset: 0xbc RW R3KEYR2 Register */
  __IOM uint32_t  R3KEYR3;                                  /*!< Offset: 0xc0 RW R3KEYR3 Register */
  __IM  uint32_t  RESERVECD49[15];                          /*!< Offset: 0xc4 RO RESERVECD49[15] Register */
  __IOM uint32_t  ISR;                                      /*!< Offset: 0x100 RW ISR Register */
  __IOM uint32_t  IER;                                      /*!< Offset: 0x104 RW IER Register */
}FRTDEC_TypeDef;

/**
  * \brief  xuc Register Structure definition
  */
typedef struct {
  __IOM uint32_t  ID;                                       /*!< Offset: 0x0 RO ID Register */
  __IOM uint32_t  GLB_CFG;                                  /*!< Offset: 0x4 RW GLB CFG Register */
  __IOM uint32_t  EP_INT;                                   /*!< Offset: 0x8 RO EP INT Register */
  __IOM uint32_t  EP_INT_EN;                                /*!< Offset: 0xc RW EP INT EN Register */
  __IOM uint32_t  GLB_INT;                                  /*!< Offset: 0x10 W1C GLB INT Register */
  __IOM uint32_t  GLB_INT_EN;                               /*!< Offset: 0x14 RW GLB INT EN Register */
  __IOM uint32_t  FRAME_NUM;                                /*!< Offset: 0x18 RO FRAME NUM Register */
  __IOM uint32_t  TEST_MODE;                                /*!< Offset: 0x1c RW TEST MODE Register */
  __IM  uint32_t  RESERVECD8[1];                            /*!< Offset: 0x20 RO RESERVECD8[1] Register */
  __IOM uint32_t  CMD_SENT_INTV;                            /*!< Offset: 0x24 RW CMD SENT INTV Register */
  __IOM uint32_t  TRANS_INTV;                               /*!< Offset: 0x28 RW TRANS INTV Register */
  __IOM uint32_t  ISO_INTV;                                 /*!< Offset: 0x2c RW ISO INTV Register */
  __IOM uint32_t  BULK_SS2NEXT_INTV;                        /*!< Offset: 0x30 RW BULK SS2NEXT INTV Register */
  __IOM uint32_t  BULK_CS2NEXT_INTV;                        /*!< Offset: 0x34 RW BULK CS2NEXT INTV Register */
  __IOM uint32_t  BULK_CS2IMM_INTV;                         /*!< Offset: 0x38 RW BULK CS2IMM INTV Register */
  __IOM uint32_t  INT_INTV;                                 /*!< Offset: 0x3c RW INT INTV Register */
  __IOM uint32_t  PHY_TIM_CFG1;                             /*!< Offset: 0x40 RW PHY TIM CFG1 Register */
  __IOM uint32_t  PHY_TIM_CFG2;                             /*!< Offset: 0x44 RW PHY TIM CFG2 Register */
  __IOM uint32_t  PHY_TIM_CFG3;                             /*!< Offset: 0x48 RW PHY TIM CFG3 Register */
  __IOM uint32_t  PHY_TIM_CFG4;                             /*!< Offset: 0x4c RW PHY TIM CFG4 Register */
  __IOM uint32_t  PHY_TIM_CFG5;                             /*!< Offset: 0x50 RW PHY TIM CFG5 Register */
  __IOM uint32_t  PHY_TIM_CFG6;                             /*!< Offset: 0x54 RW PHY TIM CFG6 Register */
  __IOM uint32_t  PHY_TIM_CFG7;                             /*!< Offset: 0x58 RW PHY TIM CFG7 Register */
  __IOM uint32_t  PHY_TIM_CFG8;                             /*!< Offset: 0x5c RW PHY TIM CFG8 Register */
  __IOM uint32_t  PHY_TIM_CFG9;                             /*!< Offset: 0x60 RW PHY TIM CFG9 Register */
  __IOM uint32_t  PHY_TIM_CFG10;                            /*!< Offset: 0x64 RW PHY TIM CFG10 Register */
  __IOM uint32_t  PHY_TIM_CFG11;                            /*!< Offset: 0x68 RW PHY TIM CFG11 Register */
  __IOM uint32_t  PHY_TIM_CFG12;                            /*!< Offset: 0x6c RW PHY TIM CFG12 Register */
  __IOM uint32_t  PHY_TIM_CFG13;                            /*!< Offset: 0x70 RW PHY TIM CFG13 Register */
  __IOM uint32_t  PHY_TIM_CFG14;                            /*!< Offset: 0x74 RW PHY TIM CFG14 Register */
  __IOM uint32_t  PHY_TIM_CFG15;                            /*!< Offset: 0x78 RW PHY TIM CFG15 Register */
  __IOM uint32_t  PHY_TIM_CFG16;                            /*!< Offset: 0x7c RW PHY TIM CFG16 Register */
  __IOM uint32_t  PHY_TIM_CFG17;                            /*!< Offset: 0x80 RW PHY TIM CFG17 Register */
  __IOM uint32_t  PHY_TIM_CFG18;                            /*!< Offset: 0x84 RW PHY TIM CFG18 Register */
  __IOM uint32_t  PHY_TIM_CFG19;                            /*!< Offset: 0x88 RW PHY TIM CFG19 Register */
  __IOM uint32_t  PHY_TIM_CFG20;                            /*!< Offset: 0x8c RW PHY TIM CFG20 Register */
  __IOM uint32_t  PHY_TIM_CFG21;                            /*!< Offset: 0x90 RW PHY TIM CFG21 Register */
  __IOM uint32_t  PHY_TIM_CFG22;                            /*!< Offset: 0x94 RW PHY TIM CFG22 Register */
  __IOM uint32_t  PHY_TIM_CFG23;                            /*!< Offset: 0x98 RW PHY TIM CFG23 Register */
  __IM  uint32_t  RESERVECD39[1];                           /*!< Offset: 0x9c RO RESERVECD39[1] Register */
  __IOM uint32_t  PHY_CTRL;                                 /*!< Offset: 0xa0 RW PHY CTRL Register */
  __IOM uint32_t  OTG_CTRL;                                 /*!< Offset: 0xa4 RW OTG CTRL Register */
  __IOM uint32_t  PHY_STATUS;                               /*!< Offset: 0xa8 RW PHY STATUS Register */
  __IOM uint32_t  PHY_CFG;                                  /*!< Offset: 0xac RW PHY CFG Register */
  __IOM uint32_t  TEST_PACKET_INTVAL;                       /*!< Offset: 0xb0 RW TEST PACKET INTVAL Register */
  __IOM uint32_t  HS_EOF_CFG;                               /*!< Offset: 0xb4 RW HS EOF CFG Register */
  __IOM uint32_t  FS_EOF_CFG;                               /*!< Offset: 0xb8 RW FS EOF CFG Register */
  __IOM uint32_t  LS_EOF_CFG;                               /*!< Offset: 0xbc RW LS EOF CFG Register */
  __IOM uint32_t  XCLK_XRST_CFG;                            /*!< Offset: 0xc0 RW XCLK XRST CFG Register */
  __IOM uint32_t  PHY_DEBUG;                                /*!< Offset: 0xc4 RW PHY DEBUG Register */
  __IM  uint32_t  RESERVECD50[2];                           /*!< Offset: 0xc8 RO RESERVECD50[2] Register */
  __IOM uint32_t  MFRAME_CYCLES;                            /*!< Offset: 0xd0 RW MFRAME CYCLES Register */
  __IOM uint32_t  EP_ST;                                    /*!< Offset: 0xd4 RW EP ST Register */
  __IM  uint32_t  RESERVECD54[10];                          /*!< Offset: 0xd8 RO RESERVECD54[10] Register */
  __IOM uint32_t  EP0_FIFO_ENTRY;                           /*!< Offset: 0x100 RW EP0 FIFO ENTRY Register */
  __IOM uint32_t  EP0_FIFO_SIZE_ADDR;                       /*!< Offset: 0x104 RW EP0 FIFO SIZE ADDR Register */
  __IOM uint32_t  EP0_COM_CFG;                              /*!< Offset: 0x108 RW EP0 COM CFG Register */
  __IOM uint32_t  EP0_HUB_CFG;                              /*!< Offset: 0x10c RW EP0 HUB CFG Register */
  __IOM uint32_t  EP0_CFG;                                  /*!< Offset: 0x110 RW EP0 CFG Register */
  __IM  uint32_t  RESERVECD69[3];                           /*!< Offset: 0x114 RO RESERVECD69[3] Register */
  __IOM uint32_t  EP0_RX_BYTES;                             /*!< Offset: 0x120 RW EP0 RX BYTES Register */
  __IOM uint32_t  EP0_TX_BYTES;                             /*!< Offset: 0x124 RW EP0 TX BYTES Register */
  __IOM uint32_t  EP0_DETAIL_INT_ST;                        /*!< Offset: 0x128 RW EP0 DETAIL INT ST Register */
  __IOM uint32_t  EP0_DETAIL_INT_EN;                        /*!< Offset: 0x12c RW EP0 DETAIL INT EN Register */
  __IM  uint32_t  RESERVECD76[4];                           /*!< Offset: 0x130 RO RESERVECD76[4] Register */
  __IOM uint32_t  EP1_FIFO_ENTRY;                           /*!< Offset: 0x140 RW EP1 FIFO ENTRY Register */
  __IOM uint32_t  EP1_FIFO_SIZE_ADDR;                       /*!< Offset: 0x144 RW EP1 FIFO SIZE ADDR Register */
  __IOM uint32_t  EP1_COM_CFG;                              /*!< Offset: 0x148 RW EP1 COM CFG Register */
  __IOM uint32_t  EP1_HUB_CFG;                              /*!< Offset: 0x14c RW EP1 HUB CFG Register */
  __IOM uint32_t  EP1_CFG;                                  /*!< Offset: 0x150 RW EP1 CFG Register */
  __IOM uint32_t  EP1_REQ_PKT_CNT;                          /*!< Offset: 0x154 RW EP1 REQ PKT CNT Register */
  __IOM uint32_t  EP1_EPX_TRAN;                             /*!< Offset: 0x158 RW EP1 EPX TRAN Register */
  __IM  uint32_t  RESERVECD87[1];                           /*!< Offset: 0x15c RO RESERVECD87[1] Register */
  __IOM uint32_t  EP1_RX_BYTES;                             /*!< Offset: 0x160 RW EP1 RX BYTES Register */
  __IOM uint32_t  EP1_TX_BYTES;                             /*!< Offset: 0x164 RW EP1 TX BYTES Register */
  __IOM uint32_t  EP1_DETAIL_INT_ST;                        /*!< Offset: 0x168 RW EP1 DETAIL INT ST Register */
  __IOM uint32_t  EP1_DETAIL_INT_EN;                        /*!< Offset: 0x16c RW EP1 DETAIL INT EN Register */
  __IM  uint32_t  RESERVECD92[4];                           /*!< Offset: 0x170 RO RESERVECD92[4] Register */
  __IOM uint32_t  EP2_FIFO_ENTRY;                           /*!< Offset: 0x180 RW EP2 FIFO ENTRY Register */
  __IOM uint32_t  EP2_FIFO_SIZE_ADDR;                       /*!< Offset: 0x184 RW EP2 FIFO SIZE ADDR Register */
  __IOM uint32_t  EP2_COM_CFG;                              /*!< Offset: 0x188 RW EP2 COM CFG Register */
  __IOM uint32_t  EP2_HUB_CFG;                              /*!< Offset: 0x18c RW EP2 HUB CFG Register */
  __IOM uint32_t  EP2_CFG;                                  /*!< Offset: 0x190 RW EP2 CFG Register */
  __IOM uint32_t  EP2_REQ_PKT_CNT;                          /*!< Offset: 0x194 RW EP2 REQ PKT CNT Register */
  __IOM uint32_t  EP2_EPX_TRAN;                             /*!< Offset: 0x198 RW EP2 EPX TRAN Register */
  __IM  uint32_t  RESERVECD103[1];                          /*!< Offset: 0x19c RO RESERVECD103[1] Register */
  __IOM uint32_t  EP2_RX_BYTES;                             /*!< Offset: 0x1a0 RW EP2 RX BYTES Register */
  __IOM uint32_t  EP2_TX_BYTES;                             /*!< Offset: 0x1a4 RW EP2 TX BYTES Register */
  __IOM uint32_t  EP2_DETAIL_INT_ST;                        /*!< Offset: 0x1a8 RW EP2 DETAIL INT ST Register */
  __IOM uint32_t  EP2_DETAIL_INT_EN;                        /*!< Offset: 0x1ac RW EP2 DETAIL INT EN Register */
  __IM  uint32_t  RESERVECD108[4];                          /*!< Offset: 0x1b0 RO RESERVECD108[4] Register */
  __IOM uint32_t  EP3_FIFO_ENTRY;                           /*!< Offset: 0x1c0 RW EP3 FIFO ENTRY Register */
  __IOM uint32_t  EP3_FIFO_SIZE_ADDR;                       /*!< Offset: 0x1c4 RW EP3 FIFO SIZE ADDR Register */
  __IOM uint32_t  EP3_COM_CFG;                              /*!< Offset: 0x1c8 RW EP3 COM CFG Register */
  __IOM uint32_t  EP3_HUB_CFG;                              /*!< Offset: 0x1cc RW EP3 HUB CFG Register */
  __IOM uint32_t  EP3_CFG;                                  /*!< Offset: 0x1d0 RW EP3 CFG Register */
  __IOM uint32_t  EP3_REQ_PKT_CNT;                          /*!< Offset: 0x1d4 RW EP3 REQ PKT CNT Register */
  __IOM uint32_t  EP3_EPX_TRAN;                             /*!< Offset: 0x1d8 RW EP3 EPX TRAN Register */
  __IM  uint32_t  RESERVECD119[1];                          /*!< Offset: 0x1dc RO RESERVECD119[1] Register */
  __IOM uint32_t  EP3_RX_BYTES;                             /*!< Offset: 0x1e0 RW EP3 RX BYTES Register */
  __IOM uint32_t  EP3_TX_BYTES;                             /*!< Offset: 0x1e4 RW EP3 TX BYTES Register */
  __IOM uint32_t  EP3_DETAIL_INT_ST;                        /*!< Offset: 0x1e8 RW EP3 DETAIL INT ST Register */
  __IOM uint32_t  EP3_DETAIL_INT_EN;                        /*!< Offset: 0x1ec RW EP3 DETAIL INT EN Register */
  __IM  uint32_t  RESERVECD124[4];                          /*!< Offset: 0x1f0 RO RESERVECD124[4] Register */
  __IOM uint32_t  EP4_FIFO_ENTRY;                           /*!< Offset: 0x200 RW EP4 FIFO ENTRY Register */
  __IOM uint32_t  EP4_FIFO_SIZE_ADDR;                       /*!< Offset: 0x204 RW EP4 FIFO SIZE ADDR Register */
  __IOM uint32_t  EP4_COM_CFG;                              /*!< Offset: 0x208 RW EP4 COM CFG Register */
  __IOM uint32_t  EP4_HUB_CFG;                              /*!< Offset: 0x20c RW EP4 HUB CFG Register */
  __IOM uint32_t  EP4_CFG;                                  /*!< Offset: 0x210 RW EP4 CFG Register */
  __IOM uint32_t  EP4_REQ_PKT_CNT;                          /*!< Offset: 0x214 RW EP4 REQ PKT CNT Register */
  __IOM uint32_t  EP4_EPX_TRAN;                             /*!< Offset: 0x218 RW EP4 EPX TRAN Register */
  __IM  uint32_t  RESERVECD135[1];                          /*!< Offset: 0x21c RO RESERVECD135[1] Register */
  __IOM uint32_t  EP4_RX_BYTES;                             /*!< Offset: 0x220 RW EP4 RX BYTES Register */
  __IOM uint32_t  EP4_TX_BYTES;                             /*!< Offset: 0x224 RW EP4 TX BYTES Register */
  __IOM uint32_t  EP4_DETAIL_INT_ST;                        /*!< Offset: 0x228 RW EP4 DETAIL INT ST Register */
  __IOM uint32_t  EP4_DETAIL_INT_EN;                        /*!< Offset: 0x22c RW EP4 DETAIL INT EN Register */
  __IM  uint32_t  RESERVECD140[4];                          /*!< Offset: 0x230 RO RESERVECD140[4] Register */
  __IOM uint32_t  EP5_FIFO_ENTRY;                           /*!< Offset: 0x240 RW EP5 FIFO ENTRY Register */
  __IOM uint32_t  EP5_FIFO_SIZE_ADDR;                       /*!< Offset: 0x244 RW EP5 FIFO SIZE ADDR Register */
  __IOM uint32_t  EP5_COM_CFG;                              /*!< Offset: 0x248 RW EP5 COM CFG Register */
  __IOM uint32_t  EP5_HUB_CFG;                              /*!< Offset: 0x24c RW EP5 HUB CFG Register */
  __IOM uint32_t  EP5_CFG;                                  /*!< Offset: 0x250 RW EP5 CFG Register */
  __IOM uint32_t  EP5_REQ_PKT_CNT;                          /*!< Offset: 0x254 RW EP5 REQ PKT CNT Register */
  __IOM uint32_t  EP5_EPX_TRAN;                             /*!< Offset: 0x258 RW EP5 EPX TRAN Register */
  __IM  uint32_t  RESERVECD151[1];                          /*!< Offset: 0x25c RO RESERVECD151[1] Register */
  __IOM uint32_t  EP5_RX_BYTES;                             /*!< Offset: 0x260 RW EP5 RX BYTES Register */
  __IOM uint32_t  EP5_TX_BYTES;                             /*!< Offset: 0x264 RW EP5 TX BYTES Register */
  __IOM uint32_t  EP5_DETAIL_INT_ST;                        /*!< Offset: 0x268 RW EP5 DETAIL INT ST Register */
  __IOM uint32_t  EP5_DETAIL_INT_EN;                        /*!< Offset: 0x26c RW EP5 DETAIL INT EN Register */
  __IM  uint32_t  RESERVECD156[4];                          /*!< Offset: 0x270 RO RESERVECD156[4] Register */
  __IOM uint32_t  EP6_FIFO_ENTRY;                           /*!< Offset: 0x280 RW EP6 FIFO ENTRY Register */
  __IOM uint32_t  EP6_FIFO_SIZE_ADDR;                       /*!< Offset: 0x284 RW EP6 FIFO SIZE ADDR Register */
  __IOM uint32_t  EP6_COM_CFG;                              /*!< Offset: 0x288 RW EP6 COM CFG Register */
  __IOM uint32_t  EP6_HUB_CFG;                              /*!< Offset: 0x28c RW EP6 HUB CFG Register */
  __IOM uint32_t  EP6_CFG;                                  /*!< Offset: 0x290 RW EP6 CFG Register */
  __IOM uint32_t  EP6_REQ_PKT_CNT;                          /*!< Offset: 0x294 RW EP6 REQ PKT CNT Register */
  __IOM uint32_t  EP6_EPX_TRAN;                             /*!< Offset: 0x298 RW EP6 EPX TRAN Register */
  __IM  uint32_t  RESERVECD167[1];                          /*!< Offset: 0x29c RO RESERVECD167[1] Register */
  __IOM uint32_t  EP6_RX_BYTES;                             /*!< Offset: 0x2a0 RW EP6 RX BYTES Register */
  __IOM uint32_t  EP6_TX_BYTES;                             /*!< Offset: 0x2a4 RW EP6 TX BYTES Register */
  __IOM uint32_t  EP6_DETAIL_INT_ST;                        /*!< Offset: 0x2a8 RW EP6 DETAIL INT ST Register */
  __IOM uint32_t  EP6_DETAIL_INT_EN;                        /*!< Offset: 0x2ac RW EP6 DETAIL INT EN Register */
  __IM  uint32_t  RESERVECD172[147];                        /*!< Offset: 0x2b0 RO RESERVECD172[147] Register */
  __IOM uint32_t  IP_VERSION;                               /*!< Offset: 0x4fc RW IP VERSION Register */
  __IOM uint32_t  IDMA_CHNL0_CTRL;                          /*!< Offset: 0x500 RW IDMA CHNL0 CTRL Register */
  __IOM uint32_t  IDMA_CHNL0_START_ADDR_L;                  /*!< Offset: 0x504 RW IDMA CHNL0 START ADDR L Register */
  __IOM uint32_t  IDMA_CHNL0_START_ADDR_H;                  /*!< Offset: 0x508 RW IDMA CHNL0 START ADDR H Register */
  __IOM uint32_t  DMA_CHNL0_COUNT;                          /*!< Offset: 0x50c RW DMA CHNL0 COUNT Register */
  __IOM uint32_t  DMA_CHNL0_INT_ST;                         /*!< Offset: 0x510 RW DMA CHNL0 INT ST Register */
  __IOM uint32_t  DMA_CHNL0_INT_EN;                         /*!< Offset: 0x514 RW DMA CHNL0 INT EN Register */
  __IM  uint32_t  RESERVECD326[2];                          /*!< Offset: 0x518 RO RESERVECD326[2] Register */
  __IOM uint32_t  IDMA_CHNL1_CTRL;                          /*!< Offset: 0x520 RW IDMA CHNL1 CTRL Register */
  __IOM uint32_t  IDMA_CHNL1_START_ADDR_L;                  /*!< Offset: 0x524 RW IDMA CHNL1 START ADDR L Register */
  __IOM uint32_t  IDMA_CHNL1_START_ADDR_H;                  /*!< Offset: 0x528 RW IDMA CHNL1 START ADDR H Register */
  __IOM uint32_t  DMA_CHNL1_COUNT;                          /*!< Offset: 0x52c RW DMA CHNL1 COUNT Register */
  __IOM uint32_t  DMA_CHNL1_INT_ST;                         /*!< Offset: 0x530 RW DMA CHNL1 INT ST Register */
  __IOM uint32_t  DMA_CHNL1_INT_EN;                         /*!< Offset: 0x534 RW DMA CHNL1 INT EN Register */
  __IM  uint32_t  RESERVECD334[2];                          /*!< Offset: 0x538 RO RESERVECD334[2] Register */
  __IOM uint32_t  IDMA_CHNL2_CTRL;                          /*!< Offset: 0x540 RW IDMA CHNL2 CTRL Register */
  __IOM uint32_t  IDMA_CHNL2_START_ADDR_L;                  /*!< Offset: 0x544 RW IDMA CHNL2 START ADDR L Register */
  __IOM uint32_t  IDMA_CHNL2_START_ADDR_H;                  /*!< Offset: 0x548 RW IDMA CHNL2 START ADDR H Register */
  __IOM uint32_t  DMA_CHNL2_COUNT;                          /*!< Offset: 0x54c RW DMA CHNL2 COUNT Register */
  __IOM uint32_t  DMA_CHNL2_INT_ST;                         /*!< Offset: 0x550 RW DMA CHNL2 INT ST Register */
  __IOM uint32_t  DMA_CHNL2_INT_EN;                         /*!< Offset: 0x554 RW DMA CHNL2 INT EN Register */
  __IM  uint32_t  RESERVECD342[2];                          /*!< Offset: 0x558 RO RESERVECD342[2] Register */
  __IOM uint32_t  IDMA_CHNL3_CTRL;                          /*!< Offset: 0x560 RW IDMA CHNL3 CTRL Register */
  __IOM uint32_t  IDMA_CHNL3_START_ADDR_L;                  /*!< Offset: 0x564 RW IDMA CHNL3 START ADDR L Register */
  __IOM uint32_t  IDMA_CHNL3_START_ADDR_H;                  /*!< Offset: 0x568 RW IDMA CHNL3 START ADDR H Register */
  __IOM uint32_t  DMA_CHNL3_COUNT;                          /*!< Offset: 0x56c RW DMA CHNL3 COUNT Register */
  __IOM uint32_t  DMA_CHNL3_INT_ST;                         /*!< Offset: 0x570 RW DMA CHNL3 INT ST Register */
  __IOM uint32_t  DMA_CHNL3_INT_EN;                         /*!< Offset: 0x574 RW DMA CHNL3 INT EN Register */
  __IM  uint32_t  RESERVECD350[2];                          /*!< Offset: 0x578 RO RESERVECD350[2] Register */
  __IOM uint32_t  IDMA_CHNL4_CTRL;                          /*!< Offset: 0x580 RW IDMA CHNL4 CTRL Register */
  __IOM uint32_t  IDMA_CHNL4_START_ADDR_L;                  /*!< Offset: 0x584 RW IDMA CHNL4 START ADDR L Register */
  __IOM uint32_t  IDMA_CHNL4_START_ADDR_H;                  /*!< Offset: 0x588 RW IDMA CHNL4 START ADDR H Register */
  __IOM uint32_t  DMA_CHNL4_COUNT;                          /*!< Offset: 0x58c RW DMA CHNL4 COUNT Register */
  __IOM uint32_t  DMA_CHNL4_INT_ST;                         /*!< Offset: 0x590 RW DMA CHNL4 INT ST Register */
  __IOM uint32_t  DMA_CHNL4_INT_EN;                         /*!< Offset: 0x594 RW DMA CHNL4 INT EN Register */
  __IM  uint32_t  RESERVECD358[2];                          /*!< Offset: 0x598 RO RESERVECD358[2] Register */
  __IOM uint32_t  IDMA_CHNL5_CTRL;                          /*!< Offset: 0x5a0 RW IDMA CHNL5 CTRL Register */
  __IOM uint32_t  IDMA_CHNL5_START_ADDR_L;                  /*!< Offset: 0x5a4 RW IDMA CHNL5 START ADDR L Register */
  __IOM uint32_t  IDMA_CHNL5_START_ADDR_H;                  /*!< Offset: 0x5a8 RW IDMA CHNL5 START ADDR H Register */
  __IOM uint32_t  DMA_CHNL5_COUNT;                          /*!< Offset: 0x5ac RW DMA CHNL5 COUNT Register */
  __IOM uint32_t  DMA_CHNL5_INT_ST;                         /*!< Offset: 0x5b0 RW DMA CHNL5 INT ST Register */
  __IOM uint32_t  DMA_CHNL5_INT_EN;                         /*!< Offset: 0x5b4 RW DMA CHNL5 INT EN Register */
  __IM  uint32_t  RESERVECD366[82];                         /*!< Offset: 0x5b8 RO RESERVECD366[82] Register */
  __IOM uint32_t  DMA_TIMEOUT;                              /*!< Offset: 0x700 RW DMA TIMEOUT Register */
  __IOM uint32_t  DMA_CHNL_INT_ST;                          /*!< Offset: 0x704 RW DMA CHNL INT ST Register */

}XUC_TypeDef;

/**
  * \brief  usb_top Register Structure definition
  */
typedef struct {
  __IOM uint32_t  USB_CFG0;                                 /*!< Offset: 0x0 RW USB CFG0 Register */
  __IOM uint32_t  USB_CFG1;                                 /*!< Offset: 0x4 RW USB CFG1 Register */
  __IOM uint32_t  USB_CFG2;                                 /*!< Offset: 0x8 RW USB CFG2 Register */
  __IOM uint32_t  USB_CFG3;                                 /*!< Offset: 0xc RW USB CFG3 Register */
  __IOM uint32_t  USB_CFG4;                                 /*!< Offset: 0x10 RW USB CFG4 Register */
  __IOM uint32_t  USB_CFG5;                                 /*!< Offset: 0x14 RW USB CFG5 Register */
    __IOM uint32_t  USB_CFG6;                            /*!< Offset: 0x18 RO RESERVECD6[1] Register */
  __IOM uint32_t  USB_ANA_STATUS;                           /*!< Offset: 0x1c RW USB ANA STATUS Register */

}USB_TOP_TypeDef;

/**
  * \brief  sdio Register Structure definition
  */
typedef struct {
  __IOM uint32_t  RX_SADDR;                                 /*!< Offset: 0x0 RW RX SADDR Register */
  __IOM uint32_t  RX_SIZE;                                  /*!< Offset: 0x4 RW RX SIZE Register */
  __IOM uint32_t  RX_CFG;                                   /*!< Offset: 0x8 RW RX CFG Register */
  __IOM uint32_t  CR;                                       /*!< Offset: 0xc RW CR Register */
  __IOM uint32_t  TX_SADDR;                                 /*!< Offset: 0x10 RW TX SADDR Register */
  __IOM uint32_t  TX_SIZE;                                  /*!< Offset: 0x14 RW TX SIZE Register */
  __IOM uint32_t  TX_CFG;                                   /*!< Offset: 0x18 RW TX CFG Register */
  __IOM uint32_t  VERSION;                                  /*!< Offset: 0x1c RW VERSION Register */
  __IOM uint32_t  CMD_OP;                                   /*!< Offset: 0x20 RW CMD OP Register */
  __IOM uint32_t  CMD_ARG;                                  /*!< Offset: 0x24 RW CMD ARG Register */
  __IOM uint32_t  DATA_SETUP;                               /*!< Offset: 0x28 RW DATA SETUP Register */
  __IOM uint32_t  START;                                    /*!< Offset: 0x2c RW START Register */
  __IOM uint32_t  RSP0;                                     /*!< Offset: 0x30 RW RSP0 Register */
  __IOM uint32_t  RSP1;                                     /*!< Offset: 0x34 RW RSP1 Register */
  __IOM uint32_t  RSP2;                                     /*!< Offset: 0x38 RW RSP2 Register */
  __IOM uint32_t  RSP3;                                     /*!< Offset: 0x3c RW RSP3 Register */
  __IOM uint32_t  CLK_DIV;                                  /*!< Offset: 0x40 RW CLK DIV Register */
  __IOM uint32_t  STATUS;                                   /*!< Offset: 0x44 RW STATUS Register */
  __IOM uint32_t  STOP_CMD_OP;                              /*!< Offset: 0x48 RW STOP CMD OP Register */
  __IOM uint32_t  STOP_CMD_ARG;                             /*!< Offset: 0x4c RW STOP CMD ARG Register */
  __IOM uint32_t  DATA_TIMEOUT;                             /*!< Offset: 0x50 RW DATA TIMEOUT Register */
  __IOM uint32_t  CMD_POWERUP;                              /*!< Offset: 0x54 RW CMD POWERUP Register */
  __IOM uint32_t  CMD_WAIT_RSP;                             /*!< Offset: 0x58 RW CMD WAIT RSP Register */
  __IOM uint32_t  CMD_WAIT_EOT;                             /*!< Offset: 0x5c RW CMD WAIT EOT Register */
  __IOM uint32_t  TX_DATA;                                  /*!< Offset: 0x60 RW TX DATA Register */
  __IOM uint32_t  RX_DATA;                                  /*!< Offset: 0x64 RW RX DATA Register */
  __IOM uint32_t  TX_MARK;                                  /*!< Offset: 0x68 RW TX MARK Register */
  __IOM uint32_t  RX_MARK;                                  /*!< Offset: 0x6c RW RX MARK Register */
  __IOM uint32_t  IP;                                       /*!< Offset: 0x70 RW IP Register */
  __IOM uint32_t  IE;                                       /*!< Offset: 0x74 RW IE Register */
  __IOM uint32_t  SAMPLE_DDR;                               /*!< Offset: 0x78 RW SAMPLE DDR Register */
  __IOM uint32_t  RX_SADDR_HI;                              /*!< Offset: 0x7c RW RX SADDR HI Register */
  __IOM uint32_t  TX_SADDR_HI;                              /*!< Offset: 0x80 RW TX SADDR HI Register */
  __IOM uint32_t  DATA_TX_DELAY;                            /*!< Offset: 0x84 RW DATA TX DELAY Register */
  __IOM uint32_t  DATA_CRC_TOKEN;                           /*!< Offset: 0x88 RW DATA CRC TOKEN Register */
  __IOM uint32_t  CRC_VALUE;                                /*!< Offset: 0x8c RW CRC VALUE Register */
  __IOM uint32_t  STATUS1;                                  /*!< Offset: 0x90 RW STATUS1 Register */
  __IOM uint32_t  STOP;                                     /*!< Offset: 0x94 RW STOP Register */
  __IOM uint32_t  PAD_CTRL;                                 /*!< Offset: 0x98 RW PAD CTRL Register */
  __IOM uint32_t  STATUS2;                                  /*!< Offset: 0x9c RW STATUS2 Register */
  __IOM uint32_t  STOP_RSP0;                                /*!< Offset: 0xa0 RW STOP RSP0 Register */
  __IOM uint32_t  STOP_RSP1;                                /*!< Offset: 0xa4 RW STOP RSP1 Register */
  __IOM uint32_t  STOP_RSP2;                                /*!< Offset: 0xa8 RW STOP RSP2 Register */
  __IOM uint32_t  STOP_RSP3;                                /*!< Offset: 0xac RW STOP RSP3 Register */
  __IOM uint32_t  RCA;                                      /*!< Offset: 0xb0 RW RCA Register */
  __IOM uint32_t  STATUS3;                                  /*!< Offset: 0xb4 RW STATUS3 Register */
  __IOM uint32_t  SLAVE_DATA_SETUP;                         /*!< Offset: 0xb8 RW SLAVE DATA SETUP Register */
}SDIO_TypeDef;

/**
  * \brief  hs_sdio Register Structure definition
  */
typedef struct {
  __IOM uint32_t  RX_SADDR;                                 /*!< Offset: 0x0 RW RX SADDR Register */
  __IOM uint32_t  RX_SIZE;                                  /*!< Offset: 0x4 RW RX SIZE Register */
  __IOM uint32_t  RX_CFG;                                   /*!< Offset: 0x8 RW RX CFG Register */
  __IOM uint32_t  CR;                                       /*!< Offset: 0xc RW CR Register */
  __IOM uint32_t  TX_SADDR;                                 /*!< Offset: 0x10 RW TX SADDR Register */
  __IOM uint32_t  TX_SIZE;                                  /*!< Offset: 0x14 RW TX SIZE Register */
  __IOM uint32_t  TX_CFG;                                   /*!< Offset: 0x18 RW TX CFG Register */
  __IOM uint32_t  VERSION;                                  /*!< Offset: 0x1c RW VERSION Register */
  __IOM uint32_t  CMD_OP;                                   /*!< Offset: 0x20 RW CMD OP Register */
  __IOM uint32_t  CMD_ARG;                                  /*!< Offset: 0x24 RW CMD ARG Register */
  __IOM uint32_t  DATA_SETUP;                               /*!< Offset: 0x28 RW DATA SETUP Register */
  __IOM uint32_t  START;                                    /*!< Offset: 0x2c RW START Register */
  __IOM uint32_t  RSP0;                                     /*!< Offset: 0x30 RW RSP0 Register */
  __IOM uint32_t  RSP1;                                     /*!< Offset: 0x34 RW RSP1 Register */
  __IOM uint32_t  RSP2;                                     /*!< Offset: 0x38 RW RSP2 Register */
  __IOM uint32_t  RSP3;                                     /*!< Offset: 0x3c RW RSP3 Register */
  __IOM uint32_t  CLK_DIV;                                  /*!< Offset: 0x40 RW CLK DIV Register */
  __IOM uint32_t  STATUS;                                   /*!< Offset: 0x44 RW STATUS Register */
  __IOM uint32_t  STOP_CMD_OP;                              /*!< Offset: 0x48 RW STOP CMD OP Register */
  __IOM uint32_t  STOP_CMD_ARG;                             /*!< Offset: 0x4c RW STOP CMD ARG Register */
  __IOM uint32_t  DATA_TIMEOUT;                             /*!< Offset: 0x50 RW DATA TIMEOUT Register */
  __IOM uint32_t  CMD_POWERUP;                              /*!< Offset: 0x54 RW CMD POWERUP Register */
  __IOM uint32_t  CMD_WAIT_RSP;                             /*!< Offset: 0x58 RW CMD WAIT RSP Register */
  __IOM uint32_t  CMD_WAIT_EOT;                             /*!< Offset: 0x5c RW CMD WAIT EOT Register */
  __IOM uint32_t  TX_DATA;                                  /*!< Offset: 0x60 RW TX DATA Register */
  __IOM uint32_t  RX_DATA;                                  /*!< Offset: 0x64 RW RX DATA Register */
  __IOM uint32_t  TX_MARK;                                  /*!< Offset: 0x68 RW TX MARK Register */
  __IOM uint32_t  RX_MARK;                                  /*!< Offset: 0x6c RW RX MARK Register */
  __IOM uint32_t  IP;                                       /*!< Offset: 0x70 RW IP Register */
  __IOM uint32_t  IE;                                       /*!< Offset: 0x74 RW IE Register */
  __IOM uint32_t  SAMPLE_DDR;                               /*!< Offset: 0x78 RW SAMPLE DDR Register */
  __IOM uint32_t  RX_SADDR_HI;                              /*!< Offset: 0x7c RW RX SADDR HI Register */
  __IOM uint32_t  TX_SADDR_HI;                              /*!< Offset: 0x80 RW TX SADDR HI Register */
  __IOM uint32_t  DATA_TX_DELAY;                            /*!< Offset: 0x84 RW DATA TX DELAY Register */
  __IOM uint32_t  DATA_CRC_TOKEN;                           /*!< Offset: 0x88 RW DATA CRC TOKEN Register */
  __IOM uint32_t  CRC_VALUE;                                /*!< Offset: 0x8c RW CRC VALUE Register */
  __IOM uint32_t  STATUS1;                                  /*!< Offset: 0x90 RW STATUS1 Register */
  __IOM uint32_t  STOP;                                     /*!< Offset: 0x94 RW STOP Register */
  __IOM uint32_t  PAD_CTRL;                                 /*!< Offset: 0x98 RW PAD CTRL Register */
  __IOM uint32_t  STATUS2;                                  /*!< Offset: 0x9c RW STATUS2 Register */
  __IOM uint32_t  STOP_RSP0;                                /*!< Offset: 0xa0 RW STOP RSP0 Register */
  __IOM uint32_t  STOP_RSP1;                                /*!< Offset: 0xa4 RW STOP RSP1 Register */
  __IOM uint32_t  STOP_RSP2;                                /*!< Offset: 0xa8 RW STOP RSP2 Register */
  __IOM uint32_t  STOP_RSP3;                                /*!< Offset: 0xac RW STOP RSP3 Register */
  __IOM uint32_t  RCA;                                      /*!< Offset: 0xb0 RW RCA Register */
  __IOM uint32_t  STATUS3;                                  /*!< Offset: 0xb4 RW STATUS3 Register */
  __IOM uint32_t  SDIO_SLAVE_DATA_SETUP;                    /*!< Offset: 0xb8 RW SDIO SLAVE DATA SETUP Register */

}HS_SDIO_TypeDef;

/**
  * \brief  dlyb_cfg Register Structure definition
  */
typedef struct {
  __IOM uint32_t  DLYB_CR;                                  /*!< Offset: 0x0 RW DLYB CR Register */
  __IOM uint32_t  DLYB_CFGR;                                /*!< Offset: 0x4 RW DLYB CFGR Register */
  __IOM uint32_t  DLYB_STA;                                 /*!< Offset: 0x8 RW DLYB STA Register */
  __IOM uint32_t  DLYB_VERSION;                             /*!< Offset: 0xc RW DLYB VERSION Register */

}HS_SDIO_DLYB_CFG_TypeDef;

/**
  * \brief  pcrc Register Structure definition
  */
typedef struct {
  __IOM uint32_t  DR;                                       /*!< Offset: 0x0 RW DR Register */
  __IOM uint32_t  IDR;                                      /*!< Offset: 0x4 RW IDR Register */
  __IOM uint32_t  CR;                                       /*!< Offset: 0x8 RW CR Register */
  __IOM uint32_t  INIT;                                     /*!< Offset: 0xc RW INIT Register */
  __IOM uint32_t  POLY;                                     /*!< Offset: 0x10 RW POLY Register */
  __IOM uint32_t  IP_VER;                                   /*!< Offset: 0x14 RW IP VER Register */
}PCRC_TypeDef;

/**
  * \brief  sai Register Structure definition
  */
typedef struct {
  __IOM uint32_t  GEN_CFG0;                                 /*!< Offset: 0x0 RW GEN CFG0 Register */
  __IOM uint32_t  GEN_CFG1;                                 /*!< Offset: 0x4 RW GEN CFG1 Register */
  __IOM uint32_t  PDMCFG;                                   /*!< Offset: 0x8 RW PDMCFG Register */
  __IOM uint32_t  AUDIOCTRL;                                /*!< Offset: 0xc RW AUDIOCTRL Register */
  __IOM uint32_t  FIFOCTRL;                                 /*!< Offset: 0x10 RW FIFOCTRL Register */
  __IOM uint32_t  FIFO_RDAT;                                /*!< Offset: 0x14 RW FIFO RDAT Register */
  __IOM uint32_t  INT_STATUS;                               /*!< Offset: 0x18 RW INT STATUS Register */
  __IOM uint32_t  INTR_ENB;                                 /*!< Offset: 0x1c RW INTR ENB Register */
  __IOM uint32_t  INT_CLR;                                  /*!< Offset: 0x20 RW INT CLR Register */
  __IOM uint32_t  CKCFG;                                    /*!< Offset: 0x24 RW CKCFG Register */
  __IOM uint32_t  MSK;                                      /*!< Offset: 0x28 RW MSK Register */
  __IOM uint32_t  IP_VER;                                   /*!< Offset: 0x2c RW IP VER Register */
  __IOM uint32_t  GIT_VER;                                  /*!< Offset: 0x30 RW GIT VER Register */
  __IOM uint32_t  VPP_CFG;                                  /*!< Offset: 0x34 RW VPP CFG Register */
}SAI_TypeDef;

/**
  * \brief  gmc Register Structure definition
  */
typedef struct {
  __IOM uint32_t  BCR0;                                     /*!< Offset: 0x0 RW BCR0 Register */
  __IOM uint32_t  BTR0;                                     /*!< Offset: 0x4 RW BTR0 Register */
  __IOM uint32_t  BCR1;                                     /*!< Offset: 0x8 RW BCR1 Register */
  __IOM uint32_t  BTR1;                                     /*!< Offset: 0xc RW BTR1 Register */
  __IOM uint32_t  BCR2;                                     /*!< Offset: 0x10 RW BCR2 Register */
  __IOM uint32_t  BTR2;                                     /*!< Offset: 0x14 RW BTR2 Register */
  __IOM uint32_t  BCR3;                                     /*!< Offset: 0x18 RW BCR3 Register */
  __IOM uint32_t  BTR3;                                     /*!< Offset: 0x1c RW BTR3 Register */
  __IOM uint32_t  BTRPRE0;                                  /*!< Offset: 0x20 RW BTRPRE0 Register */
  __IOM uint32_t  BWTR0;                                    /*!< Offset: 0x24 RW BWTR0 Register */
  __IOM uint32_t  BTRPRE1;                                  /*!< Offset: 0x28 RW BTRPRE1 Register */
  __IOM uint32_t  BWTR1;                                    /*!< Offset: 0x2c RW BWTR1 Register */
  __IOM uint32_t  BTRPRE2;                                  /*!< Offset: 0x30 RW BTRPRE2 Register */
  __IOM uint32_t  BWTR2;                                    /*!< Offset: 0x34 RW BWTR2 Register */
  __IOM uint32_t  BTRPRE3;                                  /*!< Offset: 0x38 RW BTRPRE3 Register */
  __IOM uint32_t  BWTR3;                                    /*!< Offset: 0x3c RW BWTR3 Register */
  __IM  uint32_t  RESERVECD16[4];                           /*!< Offset: 0x40 RO RESERVECD16[4] Register */
  __IOM uint32_t  BTO;                                      /*!< Offset: 0x50 RW BTO Register */
  __IM  uint32_t  RESERVECD21[3];                           /*!< Offset: 0x54 RO RESERVECD21[3] Register */
  __IOM uint32_t  SDCR0;                                    /*!< Offset: 0x60 RW SDCR0 Register */
  __IM  uint32_t  RESERVECD25[1];                           /*!< Offset: 0x64 RO RESERVECD25[1] Register */
  __IOM uint32_t  SDTR0;                                    /*!< Offset: 0x68 RW SDTR0 Register */
  __IM  uint32_t  RESERVECD27[1];                           /*!< Offset: 0x6c RO RESERVECD27[1] Register */
  __IOM uint32_t  SDCMR;                                    /*!< Offset: 0x70 RW SDCMR Register */
  __IOM uint32_t  SDEN;                                     /*!< Offset: 0x74 RW SDEN Register */
  __IOM uint32_t  SDRTR;                                    /*!< Offset: 0x78 RW SDRTR Register */
  __IOM uint32_t  SDSR;                                     /*!< Offset: 0x7c RW SDSR Register */
  __IOM uint32_t  MISC;                                     /*!< Offset: 0x80 RW MISC Register */
  __IOM uint32_t  VER;                                      /*!< Offset: 0x84 RW VER Register */
}GMC_TypeDef;

/**
  * \brief  g2d Register Structure definition
  */
typedef struct {
  __IOM uint32_t  CTL;                                      /*!< Offset: 0x0 RW CTL Register */
  __IOM uint32_t  INTF;                                     /*!< Offset: 0x4 RW INTF Register */
  __IOM uint32_t  INTC;                                     /*!< Offset: 0x8 RW INTC Register */
  __IOM uint32_t  FMADDR;                                   /*!< Offset: 0xc RW FMADDR Register */
  __IOM uint32_t  FMADDRH;                                  /*!< Offset: 0x10 RW FMADDRH Register */
  __IOM uint32_t  FLOFF;                                    /*!< Offset: 0x14 RW FLOFF Register */
  __IOM uint32_t  BMADDR;                                   /*!< Offset: 0x18 RW BMADDR Register */
  __IOM uint32_t  BMADDRH;                                  /*!< Offset: 0x1c RW BMADDRH Register */
  __IOM uint32_t  BLOFF;                                    /*!< Offset: 0x20 RW BLOFF Register */
  __IOM uint32_t  FPCTL;                                    /*!< Offset: 0x24 RW FPCTL Register */
  __IOM uint32_t  FPV;                                      /*!< Offset: 0x28 RW FPV Register */
  __IOM uint32_t  BPCTL;                                    /*!< Offset: 0x2c RW BPCTL Register */
  __IOM uint32_t  BPV;                                      /*!< Offset: 0x30 RW BPV Register */
  __IOM uint32_t  FLMADDR;                                  /*!< Offset: 0x34 RW FLMADDR Register */
  __IOM uint32_t  FLMADDRH;                                 /*!< Offset: 0x38 RW FLMADDRH Register */
  __IOM uint32_t  BLMADDR;                                  /*!< Offset: 0x3c RW BLMADDR Register */
  __IOM uint32_t  BLMADDRH;                                 /*!< Offset: 0x40 RW BLMADDRH Register */
  __IOM uint32_t  DPCTL;                                    /*!< Offset: 0x44 RW DPCTL Register */
  __IOM uint32_t  DPV;                                      /*!< Offset: 0x48 RW DPV Register */
  __IOM uint32_t  DMADDR;                                   /*!< Offset: 0x4c RW DMADDR Register */
  __IOM uint32_t  DMADDRH;                                  /*!< Offset: 0x50 RW DMADDRH Register */
  __IOM uint32_t  DLOFF;                                    /*!< Offset: 0x54 RW DLOFF Register */
  __IOM uint32_t  IMS;                                      /*!< Offset: 0x58 RW IMS Register */
  __IOM uint32_t  LM;                                       /*!< Offset: 0x5c RW LM Register */
  __IM  uint32_t  RESERVECD24[1];                           /*!< Offset: 0x60 RO RESERVECD24[1] Register */
  __IOM uint32_t  MIRMOD;                                   /*!< Offset: 0x64 RW MIRMOD Register */
  __IOM uint32_t  CWCTL0;                                   /*!< Offset: 0x68 RW CWCTL0 Register */
  __IOM uint32_t  CWCTL1;                                   /*!< Offset: 0x6c RW CWCTL1 Register */
  __IOM uint32_t  SAMCTL;                                   /*!< Offset: 0x70 RW SAMCTL Register */
  __IOM uint32_t  RGB;                                      /*!< Offset: 0x74 RW RGB Register */
  __IM  uint32_t  RESERVECD30[2];                           /*!< Offset: 0x78 RO RESERVECD30[2] Register */
  __IOM uint32_t  VER;                                      /*!< Offset: 0x80 RW VER Register */
}G2D_TypeDef;

/**
  * \brief  disp Register Structure definition
  */
typedef struct {
  __IM  uint32_t  RESERVECD[1];                             /*!< Offset: 0x0 RO RESERVECD[1] Register */
  __IOM uint32_t  VERSION;                                  /*!< Offset: 0x4 RW VERSION Register */
  __IOM uint32_t  SSCR;                                     /*!< Offset: 0x8 RW SSCR Register */
  __IOM uint32_t  BPCR;                                     /*!< Offset: 0xc RW BPCR Register */
  __IOM uint32_t  AWCR;                                     /*!< Offset: 0x10 RW AWCR Register */
  __IOM uint32_t  TWCR;                                     /*!< Offset: 0x14 RW TWCR Register */
  __IOM uint32_t  GCR;                                      /*!< Offset: 0x18 RW GCR Register */
  __IM  uint32_t  RESERVECD7[2];                            /*!< Offset: 0x1c RO RESERVECD7[2] Register */
  __IOM uint32_t  SRCR;                                     /*!< Offset: 0x24 RW SRCR Register */
  __IM  uint32_t  RESERVECD10[1];                           /*!< Offset: 0x28 RO RESERVECD10[1] Register */
  __IOM uint32_t  BCCR;                                     /*!< Offset: 0x2c RW BCCR Register */
  __IM  uint32_t  RESERVECD12[1];                           /*!< Offset: 0x30 RO RESERVECD12[1] Register */
  __IOM uint32_t  IER;                                      /*!< Offset: 0x34 RW IER Register */
  __IOM uint32_t  ISR;                                      /*!< Offset: 0x38 RW ISR Register */
  __IOM uint32_t  ICR;                                      /*!< Offset: 0x3c RW ICR Register */
  __IOM uint32_t  LIPCR;                                    /*!< Offset: 0x40 RW LIPCR Register */
  __IOM uint32_t  CPSR;                                     /*!< Offset: 0x44 RW CPSR Register */
  __IOM uint32_t  CDSR;                                     /*!< Offset: 0x48 RW CDSR Register */
  __IOM uint32_t  EAV;                                      /*!< Offset: 0x4c RW EAV Register */
  __IOM uint32_t  SAV;                                      /*!< Offset: 0x50 RW SAV Register */
  __IM  uint32_t  RESERVECD21[12];                          /*!< Offset: 0x54 RO RESERVECD21[12] Register */
  __IOM uint32_t  L0CR;                                     /*!< Offset: 0x84 RW L0CR Register */
  __IOM uint32_t  L0WHPCR;                                  /*!< Offset: 0x88 RW L0WHPCR Register */
  __IOM uint32_t  L0WVPCR;                                  /*!< Offset: 0x8c RW L0WVPCR Register */
  __IOM uint32_t  L0CKCR;                                   /*!< Offset: 0x90 RW L0CKCR Register */
  __IOM uint32_t  L0PFCR;                                   /*!< Offset: 0x94 RW L0PFCR Register */
  __IOM uint32_t  L0CACR;                                   /*!< Offset: 0x98 RW L0CACR Register */
  __IOM uint32_t  L0DCCR;                                   /*!< Offset: 0x9c RW L0DCCR Register */
  __IOM uint32_t  L0BFCR;                                   /*!< Offset: 0xa0 RW L0BFCR Register */
  __IOM uint32_t  L0MIR;                                    /*!< Offset: 0xa4 RW L0MIR Register */
  __IOM uint32_t  L0PIX_ALPHA;                              /*!< Offset: 0xa8 RW L0PIX ALPHA Register */
  __IOM uint32_t  L0CFBAR;                                  /*!< Offset: 0xac RW L0CFBAR Register */
  __IOM uint32_t  L0CFBLR;                                  /*!< Offset: 0xb0 RW L0CFBLR Register */
  __IOM uint32_t  L0CFBLNR;                                 /*!< Offset: 0xb4 RW L0CFBLNR Register */
  __IOM uint32_t  L0HIGH;                                   /*!< Offset: 0xb8 RW L0HIGH Register */
  __IM  uint32_t  RESERVECD47[18];                          /*!< Offset: 0xbc RO RESERVECD47[18] Register */
  __IOM uint32_t  L1CR;                                     /*!< Offset: 0x104 RW L1CR Register */
  __IOM uint32_t  L1WHPCR;                                  /*!< Offset: 0x108 RW L1WHPCR Register */
  __IOM uint32_t  L1WVPCR;                                  /*!< Offset: 0x10c RW L1WVPCR Register */
  __IOM uint32_t  L1CKCR;                                   /*!< Offset: 0x110 RW L1CKCR Register */
  __IOM uint32_t  L1PFCR;                                   /*!< Offset: 0x114 RW L1PFCR Register */
  __IOM uint32_t  L1CACR;                                   /*!< Offset: 0x118 RW L1CACR Register */
  __IOM uint32_t  L1DCCR;                                   /*!< Offset: 0x11c RW L1DCCR Register */
  __IOM uint32_t  L1BFCR;                                   /*!< Offset: 0x120 RW L1BFCR Register */
  __IOM uint32_t  L1MIR;                                    /*!< Offset: 0x124 RW L1MIR Register */
  __IOM uint32_t  L1PIX_ALPHA;                              /*!< Offset: 0x128 RW L1PIX ALPHA Register */
  __IOM uint32_t  L1CFBAR;                                  /*!< Offset: 0x12c RW L1CFBAR Register */
  __IOM uint32_t  L1CFBLR;                                  /*!< Offset: 0x130 RW L1CFBLR Register */
  __IOM uint32_t  L1CFBLNR;                                 /*!< Offset: 0x134 RW L1CFBLNR Register */
  __IOM uint32_t  L1HIGH;                                   /*!< Offset: 0x138 RW L1HIGH Register */
  __IM  uint32_t  RESERVECD79[70];                          /*!< Offset: 0x13c RO RESERVECD79[70] Register */
  __IOM uint32_t  L0CR_ACTIVE;                              /*!< Offset: 0x254 RW L0CR ACTIVE Register */
  __IOM uint32_t  L0WHPCR_ACTIVE;                           /*!< Offset: 0x258 RW L0WHPCR ACTIVE Register */
  __IOM uint32_t  L0WVPCR_ACTIVE;                           /*!< Offset: 0x25c RW L0WVPCR ACTIVE Register */
  __IOM uint32_t  L0CKCR_ACTIVE;                            /*!< Offset: 0x260 RW L0CKCR ACTIVE Register */
  __IOM uint32_t  L0PFCR_ACTIVE;                            /*!< Offset: 0x264 RW L0PFCR ACTIVE Register */
  __IOM uint32_t  L0CACR_ACTIVE;                            /*!< Offset: 0x268 RW L0CACR ACTIVE Register */
  __IOM uint32_t  L0DCCR_ACTIVE;                            /*!< Offset: 0x26c RW L0DCCR ACTIVE Register */
  __IOM uint32_t  L0BFCR_ACTIVE;                            /*!< Offset: 0x270 RW L0BFCR ACTIVE Register */
  __IOM uint32_t  L0MIR_ACTIVE;                             /*!< Offset: 0x274 RW L0MIR ACTIVE Register */
  __IOM uint32_t  L0PIX_ALPHA_ACTIVE;                       /*!< Offset: 0x278 RW L0PIX ALPHA ACTIVE Register */
  __IOM uint32_t  L0CFBAR_ACTIVE;                           /*!< Offset: 0x27c RW L0CFBAR ACTIVE Register */
  __IM  uint32_t  RESERVECD160[21];                         /*!< Offset: 0x280 RO RESERVECD160[21] Register */
  __IOM uint32_t  L1CR_ACTIVE;                              /*!< Offset: 0x2d4 RW L1CR ACTIVE Register */
  __IOM uint32_t  L1WHPCR_ACTIVE;                           /*!< Offset: 0x2d8 RW L1WHPCR ACTIVE Register */
  __IOM uint32_t  L1WVPCR_ACTIVE;                           /*!< Offset: 0x2dc RW L1WVPCR ACTIVE Register */
  __IOM uint32_t  L1CKCR_ACTIVE;                            /*!< Offset: 0x2e0 RW L1CKCR ACTIVE Register */
  __IOM uint32_t  L1PFCR_ACTIVE;                            /*!< Offset: 0x2e4 RW L1PFCR ACTIVE Register */
  __IOM uint32_t  L1CACR_ACTIVE;                            /*!< Offset: 0x2e8 RW L1CACR ACTIVE Register */
  __IOM uint32_t  L1DCCR_ACTIVE;                            /*!< Offset: 0x2ec RW L1DCCR ACTIVE Register */
  __IOM uint32_t  L1BFCR_ACTIVE;                            /*!< Offset: 0x2f0 RW L1BFCR ACTIVE Register */
  __IOM uint32_t  L1MIR_ACTIVE;                             /*!< Offset: 0x2f4 RW L1MIR ACTIVE Register */
  __IOM uint32_t  L1PIX_ALPHA_ACTIVE;                       /*!< Offset: 0x2f8 RW L1PIX ALPHA ACTIVE Register */
  __IOM uint32_t  L1CFBAR_ACTIVE;                           /*!< Offset: 0x2fc RW L1CFBAR ACTIVE Register */
  __IM  uint32_t  RESERVECD192[52];                         /*!< Offset: 0x300 RO RESERVECD192[52] Register */
  __IOM uint32_t  L0CFBLR_ACTIVE;                           /*!< Offset: 0x3d0 RW L0CFBLR ACTIVE Register */
  __IOM uint32_t  L0CFBLNR_ACTIVE;                          /*!< Offset: 0x3d4 RW L0CFBLNR ACTIVE Register */
  __IOM uint32_t  L0HIGH_ACTIVE;                            /*!< Offset: 0x3d8 RW L0HIGH ACTIVE Register */
  __IM  uint32_t  RESERVECD247[29];                         /*!< Offset: 0x3dc RO RESERVECD247[29] Register */
  __IOM uint32_t  L1CFBLR_ACTIVE;                           /*!< Offset: 0x450 RW L1CFBLR ACTIVE Register */
  __IOM uint32_t  L1CFBLNR_ACTIVE;                          /*!< Offset: 0x454 RW L1CFBLNR ACTIVE Register */
  __IOM uint32_t  L1HIGH_ACTIVE;                            /*!< Offset: 0x458 RW L1HIGH ACTIVE Register */
}DISP_TypeDef;

/**
  * \brief  dcmi Register Structure definition
  */
typedef struct {
  __IM  uint32_t  RESERVECD[2];                             /*!< Offset: 0x0 RO RESERVECD[2] Register */
  __IOM uint32_t  CTL;                                      /*!< Offset: 0x8 RW CTL Register */
  __IOM uint32_t  STAT;                                     /*!< Offset: 0xc RW STAT Register */
  __IOM uint32_t  INTEN;                                    /*!< Offset: 0x10 RW INTEN Register */
  __IOM uint32_t  INTF;                                     /*!< Offset: 0x14 RW INTF Register */
  __IOM uint32_t  INTC;                                     /*!< Offset: 0x18 RW INTC Register */
  __IOM uint32_t  SC;                                       /*!< Offset: 0x1c RW SC Register */
  __IOM uint32_t  SCUMSK;                                   /*!< Offset: 0x20 RW SCUMSK Register */
  __IOM uint32_t  CWSPOS;                                   /*!< Offset: 0x24 RW CWSPOS Register */
  __IOM uint32_t  CWSZ;                                     /*!< Offset: 0x28 RW CWSZ Register */
  __IOM uint32_t  DATA;                                     /*!< Offset: 0x2c RW DATA Register */
  __IOM uint32_t  OUT_CTL;                                  /*!< Offset: 0x30 RW OUT CTL Register */
  __IOM uint32_t  ADDR_HISTRLA;                             /*!< Offset: 0x34 RW ADDR HISTRLA Register */
  __IOM uint32_t  ADDR_HISTRLB;                             /*!< Offset: 0x38 RW ADDR HISTRLB Register */
  __IOM uint32_t  ADDR_HISTGLA;                             /*!< Offset: 0x3c RW ADDR HISTGLA Register */
  __IOM uint32_t  ADDR_HISTGLB;                             /*!< Offset: 0x40 RW ADDR HISTGLB Register */
  __IOM uint32_t  ADDR_HISTBLA;                             /*!< Offset: 0x44 RW ADDR HISTBLA Register */
  __IOM uint32_t  ADDR_HISTBLB;                             /*!< Offset: 0x48 RW ADDR HISTBLB Register */
  __IOM uint32_t  ADDR_RAWLA;                               /*!< Offset: 0x4c RW ADDR RAWLA Register */
  __IOM uint32_t  ADDR_RAWLB;                               /*!< Offset: 0x50 RW ADDR RAWLB Register */
  __IOM uint32_t  ADDR_JPGLA;                               /*!< Offset: 0x54 RW ADDR JPGLA Register */
  __IOM uint32_t  ADDR_JPGLB;                               /*!< Offset: 0x58 RW ADDR JPGLB Register */
  __IOM uint32_t  ADDR_RCHLA;                               /*!< Offset: 0x5c RW ADDR RCHLA Register */
  __IOM uint32_t  ADDR_RCHLB;                               /*!< Offset: 0x60 RW ADDR RCHLB Register */
  __IOM uint32_t  ADDR_GCHLA;                               /*!< Offset: 0x64 RW ADDR GCHLA Register */
  __IOM uint32_t  ADDR_GCHLB;                               /*!< Offset: 0x68 RW ADDR GCHLB Register */
  __IOM uint32_t  ADDR_BCHLA;                               /*!< Offset: 0x6c RW ADDR BCHLA Register */
  __IOM uint32_t  ADDR_BCHLB;                               /*!< Offset: 0x70 RW ADDR BCHLB Register */
  __IOM uint32_t  ADDR_ARGBLA;                              /*!< Offset: 0x74 RW ADDR ARGBLA Register */
  __IOM uint32_t  ADDR_ARGBLB;                              /*!< Offset: 0x78 RW ADDR ARGBLB Register */
  __IOM uint32_t  ADDR_RGB565LA;                            /*!< Offset: 0x7c RW ADDR RGB565LA Register */
  __IOM uint32_t  ADDR_RGB565LB;                            /*!< Offset: 0x80 RW ADDR RGB565LB Register */
  __IOM uint32_t  ADDR_GRAYLA;                              /*!< Offset: 0x84 RW ADDR GRAYLA Register */
  __IOM uint32_t  ADDR_GRAYLB;                              /*!< Offset: 0x88 RW ADDR GRAYLB Register */
  __IOM uint32_t  LENTH;                                    /*!< Offset: 0x8c RW LENTH Register */
  __IOM uint32_t  PIXNUM;                                   /*!< Offset: 0x90 RW PIXNUM Register */
  __IOM uint32_t  LINENUM;                                  /*!< Offset: 0x94 RW LINENUM Register */
  __IOM uint32_t  CAMDIV;                                   /*!< Offset: 0x98 RW CAMDIV Register */
  __IOM uint32_t  VERSION;                                  /*!< Offset: 0x9c RW VERSION Register */
  __IOM uint32_t  ADDR_HISTRHA;                             /*!< Offset: 0xa0 RW ADDR HISTRHA Register */
  __IOM uint32_t  ADDR_HISTRHB;                             /*!< Offset: 0xa4 RW ADDR HISTRHB Register */
  __IOM uint32_t  ADDR_HISTGHA;                             /*!< Offset: 0xa8 RW ADDR HISTGHA Register */
  __IOM uint32_t  ADDR_HISTGHB;                             /*!< Offset: 0xac RW ADDR HISTGHB Register */
  __IOM uint32_t  ADDR_HISTBHA;                             /*!< Offset: 0xb0 RW ADDR HISTBHA Register */
  __IOM uint32_t  ADDR_HISTBHB;                             /*!< Offset: 0xb4 RW ADDR HISTBHB Register */
  __IOM uint32_t  ADDR_RAWHA;                               /*!< Offset: 0xb8 RW ADDR RAWHA Register */
  __IOM uint32_t  ADDR_RAWHB;                               /*!< Offset: 0xbc RW ADDR RAWHB Register */
  __IOM uint32_t  ADDR_JPGHA;                               /*!< Offset: 0xc0 RW ADDR JPGHA Register */
  __IOM uint32_t  ADDR_JPGHB;                               /*!< Offset: 0xc4 RW ADDR JPGHB Register */
  __IOM uint32_t  ADDR_RCHHA;                               /*!< Offset: 0xc8 RW ADDR RCHHA Register */
  __IOM uint32_t  ADDR_RCHHB;                               /*!< Offset: 0xcc RW ADDR RCHHB Register */
  __IOM uint32_t  ADDR_GCHHA;                               /*!< Offset: 0xd0 RW ADDR GCHHA Register */
  __IOM uint32_t  ADDR_GCHHB;                               /*!< Offset: 0xd4 RW ADDR GCHHB Register */
  __IOM uint32_t  ADDR_BCHHA;                               /*!< Offset: 0xd8 RW ADDR BCHHA Register */
  __IOM uint32_t  ADDR_BCHHB;                               /*!< Offset: 0xdc RW ADDR BCHHB Register */
  __IOM uint32_t  ADDR_ARGBHA;                              /*!< Offset: 0xe0 RW ADDR ARGBHA Register */
  __IOM uint32_t  ADDR_ARGBHB;                              /*!< Offset: 0xe4 RW ADDR ARGBHB Register */
  __IOM uint32_t  ADDR_RGB565HA;                            /*!< Offset: 0xe8 RW ADDR RGB565HA Register */
  __IOM uint32_t  ADDR_RGB565HB;                            /*!< Offset: 0xec RW ADDR RGB565HB Register */
  __IOM uint32_t  ADDR_GRAYHA;                              /*!< Offset: 0xf0 RW ADDR GRAYHA Register */
  __IOM uint32_t  ADDR_GRAYHB;                              /*!< Offset: 0xf4 RW ADDR GRAYHB Register */
}DCMI_TypeDef;

/**
  * \brief  filter Register Structure definition
  */
typedef struct {
  __IOM uint32_t  TX_CH0_ADD;                               /*!< Offset: 0x0 RW TX CH0 ADD Register */
  __IOM uint32_t  TX_CH0_ADDH;                              /*!< Offset: 0x4 RW TX CH0 ADDH Register */
  __IOM uint32_t  TX_CH0_CFG;                               /*!< Offset: 0x8 RW TX CH0 CFG Register */
  __IOM uint32_t  TX_CH0_KERNEL_LEN;                        /*!< Offset: 0xc RW TX CH0 KERNEL LEN Register */
  __IOM uint32_t  TX_CH0_PACKAGE_LEN;                       /*!< Offset: 0x10 RW TX CH0 PACKAGE LEN Register */
  __IOM uint32_t  TX_CH0_DISTANCE_LEN;                      /*!< Offset: 0x14 RW TX CH0 DISTANCE LEN Register */
  __IOM uint32_t  TX_CH1_ADD;                               /*!< Offset: 0x18 RW TX CH1 ADD Register */
  __IOM uint32_t  TX_CH1_ADDH;                              /*!< Offset: 0x1c RW TX CH1 ADDH Register */
  __IOM uint32_t  TX_CH1_CFG;                               /*!< Offset: 0x20 RW TX CH1 CFG Register */
  __IOM uint32_t  TX_CH1_KERNEL_LEN;                        /*!< Offset: 0x24 RW TX CH1 KERNEL LEN Register */
  __IOM uint32_t  TX_CH1_PACKAGE_LEN;                       /*!< Offset: 0x28 RW TX CH1 PACKAGE LEN Register */
  __IOM uint32_t  TX_CH1_DISTANCE_LEN;                      /*!< Offset: 0x2c RW TX CH1 DISTANCE LEN Register */
  __IOM uint32_t  RX_ADD;                                   /*!< Offset: 0x30 RW RX ADD Register */
  __IOM uint32_t  RX_ADDH;                                  /*!< Offset: 0x34 RW RX ADDH Register */
  __IOM uint32_t  RX_CFG;                                   /*!< Offset: 0x38 RW RX CFG Register */
  __IOM uint32_t  RX_KERNEL_LEN;                            /*!< Offset: 0x3c RW RX KERNEL LEN Register */
  __IOM uint32_t  RX_PACKAGE_LEN;                           /*!< Offset: 0x40 RW RX PACKAGE LEN Register */
  __IOM uint32_t  RX_DISTANCE_LEN;                          /*!< Offset: 0x44 RW RX DISTANCE LEN Register */
  __IOM uint32_t  AU_CFG;                                   /*!< Offset: 0x48 RW AU CFG Register */
  __IOM uint32_t  AU_REG0;                                  /*!< Offset: 0x4c RW AU REG0 Register */
  __IOM uint32_t  AU_REG1;                                  /*!< Offset: 0x50 RW AU REG1 Register */
  __IOM uint32_t  BINCU_TH;                                 /*!< Offset: 0x54 RW BINCU TH Register */
  __IM  uint32_t  RESERVECD22[1];                           /*!< Offset: 0x58 RO RESERVECD22[1] Register */
  __IOM uint32_t  BINCU_I_CNT;                              /*!< Offset: 0x5c RW BINCU I CNT Register */
  __IOM uint32_t  BINCU_CNT;                                /*!< Offset: 0x60 RW BINCU CNT Register */
  __IOM uint32_t  MODE;                                     /*!< Offset: 0x64 RW MODE Register */
  __IOM uint32_t  CMD;                                      /*!< Offset: 0x68 RW CMD Register */
  __IOM uint32_t  STATUS;                                   /*!< Offset: 0x6c RW STATUS Register */
  __IOM uint32_t  LAST_CONTINUE;                            /*!< Offset: 0x70 RW LAST CONTINUE Register */
  __IOM uint32_t  LAST_CONTINUE_A_ADDR;                     /*!< Offset: 0x74 RW LAST CONTINUE A ADDR Register */
  __IOM uint32_t  LAST_CONTINUE_A_ADDRH;                    /*!< Offset: 0x78 RW LAST CONTINUE A ADDRH Register */
  __IOM uint32_t  LAST_CONTINUE_B_ADDR;                     /*!< Offset: 0x7c RW LAST CONTINUE B ADDR Register */
  __IOM uint32_t  LAST_CONTINUE_B_ADDRH;                    /*!< Offset: 0x80 RW LAST CONTINUE B ADDRH Register */
  __IOM uint32_t  LAST_CONTINUE_A_LEFT_DAT;                 /*!< Offset: 0x84 RW LAST CONTINUE A LEFT DAT Register */
  __IOM uint32_t  LAST_CONTINUE_B_LEFT_DAT;                 /*!< Offset: 0x88 RW LAST CONTINUE B LEFT DAT Register */
  __IOM uint32_t  INTR_EN;                                  /*!< Offset: 0x8c RW INTR EN Register */
  __IOM uint32_t  Q_CFG;                                    /*!< Offset: 0x90 RW Q CFG Register */
  __IM  uint32_t  RESERVECD37[27];                          /*!< Offset: 0x94 RO RESERVECD37[27] Register */
  __IOM uint32_t  VERSION;                                  /*!< Offset: 0x100 RW VERSION Register */
}FILTER_TypeDef;

/**
  * \brief  fft Register Structure definition
  */
typedef struct {
  __IOM uint32_t  CTRL;                                     /*!< Offset: 0x0 RW CTRL Register */
  __IOM uint32_t  INT_CTRL;                                 /*!< Offset: 0x4 RW INT CTRL Register */
  __IOM uint32_t  INT_STATUS;                               /*!< Offset: 0x8 RW INT STATUS Register */
  __IOM uint32_t  BUS_SRC_ADDR_H;                           /*!< Offset: 0xc RW BUS SRC ADDR H Register */
  __IOM uint32_t  BUS_DES_ADDR_H;                           /*!< Offset: 0x10 RW BUS DES ADDR H Register */
  __IOM uint32_t  BUS_SRC_ADDR;                             /*!< Offset: 0x14 RW BUS SRC ADDR Register */
  __IOM uint32_t  BUS_DES_ADDR;                             /*!< Offset: 0x18 RW BUS DES ADDR Register */
  __IOM uint32_t  CFG_DONE;                                 /*!< Offset: 0x1c RW CFG DONE Register */
  __IM  uint32_t  RESERVECD8[1];                            /*!< Offset: 0x20 RO RESERVECD8[1] Register */
  __IOM uint32_t  BUS_SRC_IMAGE_ADDR;                       /*!< Offset: 0x24 RW BUS SRC IMAGE ADDR Register */
  __IM  uint32_t  RESERVECD10[2];                           /*!< Offset: 0x28 RO RESERVECD10[2] Register */
  __IOM uint32_t  SRAM_SEL;                                 /*!< Offset: 0x30 RW SRAM SEL Register */
  __IM  uint32_t  RESERVECD13[19];                          /*!< Offset: 0x34 RO RESERVECD13[19] Register */
  __IOM uint32_t  IP_VER;                                   /*!< Offset: 0x80 RW IP VER Register */
}FFT_TypeDef;

/**
  * \brief  flt_macc Register Structure definition
  */
typedef struct {
  __IOM uint32_t  X1BUF_CFG;                                /*!< Offset: 0x0 RW X1BUF CFG Register */
  __IOM uint32_t  X2BUF_CFG;                                /*!< Offset: 0x4 RW X2BUF CFG Register */
  __IOM uint32_t  YBUF_CFG;                                 /*!< Offset: 0x8 RW YBUF CFG Register */
  __IOM uint32_t  PARAM0;                                   /*!< Offset: 0xc RW PARAM0 Register */
  __IOM uint32_t  PARAM1;                                   /*!< Offset: 0x10 RW PARAM1 Register */
  __IOM uint32_t  CR;                                       /*!< Offset: 0x14 RW CR Register */
  __IOM uint32_t  SR;                                       /*!< Offset: 0x18 RW SR Register */
  __IOM uint32_t  WDATA;                                    /*!< Offset: 0x1c RW WDATA Register */
  __IOM uint32_t  RDATA;                                    /*!< Offset: 0x20 RW RDATA Register */
  __IOM uint32_t  YWDATA;                                   /*!< Offset: 0x24 RW YWDATA Register */
  __IM  uint32_t  RESERVECD10[1];                           /*!< Offset: 0x28 RO RESERVECD10[1] Register */
  __IOM uint32_t  CFG;                                      /*!< Offset: 0x2c RW CFG Register */
  __IOM uint32_t  VER;                                      /*!< Offset: 0x30 RW VER Register */
}FLT_MACC_TypeDef;

/**
  * \brief  atb2axi Register Structure definition
  */
typedef struct {
  __IOM uint32_t  BASE_HI;                                  /*!< Offset: 0x0 RW BASE HI Register */
  __IOM uint32_t  BASE_LO;                                  /*!< Offset: 0x4 RW BASE LO Register */
  __IOM uint32_t  WLEN;                                     /*!< Offset: 0x8 RW WLEN Register */
  __IOM uint32_t  ENA;                                      /*!< Offset: 0xc RW ENA Register */
  __IOM uint32_t  INTERRUPT;                                /*!< Offset: 0x10 RW INTERRUPT Register */
  __IOM uint32_t  MAXTIME;                                  /*!< Offset: 0x14 RW MAXTIME Register */
  __IOM uint32_t  EARLY;                                    /*!< Offset: 0x18 RW EARLY Register */
  __IOM uint32_t  ATOVF;                                    /*!< Offset: 0x1c RW ATOVF Register */
  __IOM uint32_t  ENDOFSET;                                 /*!< Offset: 0x20 RW ENDOFSET Register */
  __IOM uint32_t  FLG;                                      /*!< Offset: 0x24 RW FLG Register */
  __IOM uint32_t  ONGOING;                                  /*!< Offset: 0x28 RW ONGOING Register */
  __IOM uint32_t  TIMEOUT;                                  /*!< Offset: 0x2c RW TIMEOUT Register */
  __IOM uint32_t  IDLE;                                     /*!< Offset: 0x30 RW IDLE Register */
  __IOM uint32_t  FIFO;                                     /*!< Offset: 0x34 RW FIFO Register */
  __IOM uint32_t  ATBDW;                                    /*!< Offset: 0x38 RW ATBDW Register */
  __IOM uint32_t  REISSUE;                                  /*!< Offset: 0x3c RW REISSUE Register */
  __IOM uint32_t  COMPACT;                                  /*!< Offset: 0x40 RW COMPACT Register */
}ATB2AXI_TypeDef;

/**
  * \brief  ddr_ctrl Register Structure definition
  */
typedef struct {
  __IOM uint32_t  VERSION;                                  /*!< Offset: 0x0 RW VERSION Register */
  __IOM uint32_t  MODE_CFG;                                 /*!< Offset: 0x4 RW MODE CFG Register */
  __IOM uint32_t  ZQC_CTRL;                                 /*!< Offset: 0x8 RW ZQC CTRL Register */
  __IOM uint32_t  DFI_LP_CTRL;                              /*!< Offset: 0xc RW DFI LP CTRL Register */
  __IOM uint32_t  DFI_CTRLUPD0;                             /*!< Offset: 0x10 RW DFI CTRLUPD0 Register */
  __IOM uint32_t  DFI_CTRLUPD1;                             /*!< Offset: 0x14 RW DFI CTRLUPD1 Register */
  __IOM uint32_t  DFI_PHYUPD;                               /*!< Offset: 0x18 RW DFI PHYUPD Register */
  __IOM uint32_t  DFI_PHYMSTR;                              /*!< Offset: 0x1c RW DFI PHYMSTR Register */
  __IOM uint32_t  DFI_INIT;                                 /*!< Offset: 0x20 RW DFI INIT Register */
  __IOM uint32_t  DFI_STATUS;                               /*!< Offset: 0x24 RW DFI STATUS Register */
  __IOM uint32_t  DDR_LP_CTRL;                              /*!< Offset: 0x28 RW DDR LP CTRL Register */
  __IOM uint32_t  REF_CTRL;                                 /*!< Offset: 0x2c RW REF CTRL Register */
  __IOM uint32_t  REF_TIMER0;                               /*!< Offset: 0x30 RW REF TIMER0 Register */
  __IM  uint32_t  RESERVECD13[2];                           /*!< Offset: 0x34 RO RESERVECD13[2] Register */
  __IOM uint32_t  ODT_CTRL;                                 /*!< Offset: 0x3c RW ODT CTRL Register */
  __IOM uint32_t  MR_CTRL0;                                 /*!< Offset: 0x40 RW MR CTRL0 Register */
  __IOM uint32_t  MR_CTRL1;                                 /*!< Offset: 0x44 RW MR CTRL1 Register */
  __IOM uint32_t  MR_CTRL2;                                 /*!< Offset: 0x48 RW MR CTRL2 Register */
  __IOM uint32_t  MR_STATUS;                                /*!< Offset: 0x4c RW MR STATUS Register */
  __IOM uint32_t  MR_RDATA0;                                /*!< Offset: 0x50 RW MR RDATA0 Register */
  __IM  uint32_t  RESERVECD21[3];                           /*!< Offset: 0x54 RO RESERVECD21[3] Register */
  __IOM uint32_t  DBI_CTRL;                                 /*!< Offset: 0x60 RW DBI CTRL Register */
  __IM  uint32_t  RESERVECD25[1];                           /*!< Offset: 0x64 RO RESERVECD25[1] Register */
  __IOM uint32_t  PARITY_CTRL;                              /*!< Offset: 0x68 RW PARITY CTRL Register */
  __IOM uint32_t  ALERT_CTRL;                               /*!< Offset: 0x6c RW ALERT CTRL Register */
  __IOM uint32_t  ALERT_STATUS;                             /*!< Offset: 0x70 RW ALERT STATUS Register */
  __IOM uint32_t  DERATE_CTRL;                              /*!< Offset: 0x74 RW DERATE CTRL Register */
  __IOM uint32_t  DERATE_STATUS;                            /*!< Offset: 0x78 RW DERATE STATUS Register */
  __IOM uint32_t  DIMM_CTRL;                                /*!< Offset: 0x7c RW DIMM CTRL Register */
  __IOM uint32_t  ECC_CTRL0;                                /*!< Offset: 0x80 RW ECC CTRL0 Register */
  __IOM uint32_t  ECC_CTRL1;                                /*!< Offset: 0x84 RW ECC CTRL1 Register */
  __IOM uint32_t  ECC_RPT_CTRL;                             /*!< Offset: 0x88 RW ECC RPT CTRL Register */
  __IOM uint32_t  ECC_STATUS;                               /*!< Offset: 0x8c RW ECC STATUS Register */
  __IOM uint32_t  ECC_ERR_CNT;                              /*!< Offset: 0x90 RW ECC ERR CNT Register */
  __IOM uint32_t  ECC_CORR_ADDR0;                           /*!< Offset: 0x94 RW ECC CORR ADDR0 Register */
  __IOM uint32_t  ECC_CORR_ADDR1;                           /*!< Offset: 0x98 RW ECC CORR ADDR1 Register */
  __IOM uint32_t  ECC_CORR_DATA_FLAG0;                      /*!< Offset: 0x9c RW ECC CORR DATA FLAG0 Register */
  __IOM uint32_t  ECC_CORR_DATA_FLAG1;                      /*!< Offset: 0xa0 RW ECC CORR DATA FLAG1 Register */
  __IOM uint32_t  ECC_CORR_ECC_FLAG;                        /*!< Offset: 0xa4 RW ECC CORR ECC FLAG Register */
  __IOM uint32_t  ECC_UNCORR_ADDR0;                         /*!< Offset: 0xa8 RW ECC UNCORR ADDR0 Register */
  __IOM uint32_t  ECC_UNCORR_ADDR1;                         /*!< Offset: 0xac RW ECC UNCORR ADDR1 Register */
  __IOM uint32_t  ECC_ERR_DATA0;                            /*!< Offset: 0xb0 RW ECC ERR DATA0 Register */
  __IOM uint32_t  ECC_ERR_DATA1;                            /*!< Offset: 0xb4 RW ECC ERR DATA1 Register */
  __IOM uint32_t  ECC_ERR_PARITY;                           /*!< Offset: 0xb8 RW ECC ERR PARITY Register */
  __IM  uint32_t  RESERVECD47[5];                           /*!< Offset: 0xbc RO RESERVECD47[5] Register */
  __IOM uint32_t  ECC_SCRB_CTRL;                            /*!< Offset: 0xd0 RW ECC SCRB CTRL Register */
  __IOM uint32_t  ECC_SCRB_STATUS;                          /*!< Offset: 0xd4 RW ECC SCRB STATUS Register */
  __IOM uint32_t  ECC_SCRB_ADDR0;                           /*!< Offset: 0xd8 RW ECC SCRB ADDR0 Register */
  __IOM uint32_t  ECC_SCRB_ADDR1;                           /*!< Offset: 0xdc RW ECC SCRB ADDR1 Register */
  __IOM uint32_t  ECC_SCRB_ADDR2;                           /*!< Offset: 0xe0 RW ECC SCRB ADDR2 Register */
  __IOM uint32_t  ECC_SCRB_ADDR3;                           /*!< Offset: 0xe4 RW ECC SCRB ADDR3 Register */
  __IOM uint32_t  ECC_SCRB_WDATA0;                          /*!< Offset: 0xe8 RW ECC SCRB WDATA0 Register */
  __IM  uint32_t  RESERVECD59[1];                           /*!< Offset: 0xec RO RESERVECD59[1] Register */
  __IOM uint32_t  BIST_ERR_DATA;                            /*!< Offset: 0xf0 RW BIST ERR DATA Register */
  __IOM uint32_t  BIST_EXP_DATA;                            /*!< Offset: 0xf4 RW BIST EXP DATA Register */
  __IM  uint32_t  RESERVECD62[2];                           /*!< Offset: 0xf8 RO RESERVECD62[2] Register */
  __IOM uint32_t  SCHD_CTRL;                                /*!< Offset: 0x100 RW SCHD CTRL Register */
  __IOM uint32_t  RDCAM_CTRL;                               /*!< Offset: 0x104 RW RDCAM CTRL Register */
  __IOM uint32_t  WRCAM_CTRL;                               /*!< Offset: 0x108 RW WRCAM CTRL Register */
  __IOM uint32_t  FSM_STATUS;                               /*!< Offset: 0x10c RW FSM STATUS Register */
  __IOM uint32_t  MISC_CTRL0;                               /*!< Offset: 0x110 RW MISC CTRL0 Register */
  __IOM uint32_t  MISC_CTRL1;                               /*!< Offset: 0x114 RW MISC CTRL1 Register */
  __IOM uint32_t  MISC_STATUS;                              /*!< Offset: 0x118 RW MISC STATUS Register */
  __IM  uint32_t  RESERVECD71[25];                          /*!< Offset: 0x11c RO RESERVECD71[25] Register */
  __IOM uint32_t  INIT_TMG0;                                /*!< Offset: 0x180 RW INIT TMG0 Register */
  __IOM uint32_t  INIT_TMG1;                                /*!< Offset: 0x184 RW INIT TMG1 Register */
  __IM  uint32_t  RESERVECD98[30];                          /*!< Offset: 0x188 RO RESERVECD98[30] Register */
  __IOM uint32_t  DDR_TMG0_F0;                              /*!< Offset: 0x200 RW DDR TMG0 F0 Register */
  __IOM uint32_t  DDR_TMG1_F0;                              /*!< Offset: 0x204 RW DDR TMG1 F0 Register */
  __IOM uint32_t  DDR_TMG2_F0;                              /*!< Offset: 0x208 RW DDR TMG2 F0 Register */
  __IOM uint32_t  DDR_TMG3_F0;                              /*!< Offset: 0x20c RW DDR TMG3 F0 Register */
  __IOM uint32_t  DDR_TMG4_F0;                              /*!< Offset: 0x210 RW DDR TMG4 F0 Register */
  __IOM uint32_t  DDR_TMG5_F0;                              /*!< Offset: 0x214 RW DDR TMG5 F0 Register */
  __IOM uint32_t  DDR_TMG6_F0;                              /*!< Offset: 0x218 RW DDR TMG6 F0 Register */
  __IOM uint32_t  DDR_TMG7_F0;                              /*!< Offset: 0x21c RW DDR TMG7 F0 Register */
  __IOM uint32_t  DDR_TMG8_F0;                              /*!< Offset: 0x220 RW DDR TMG8 F0 Register */
  __IOM uint32_t  DDR_TMG9_F0;                              /*!< Offset: 0x224 RW DDR TMG9 F0 Register */
  __IOM uint32_t  DDR_TMG10_F0;                             /*!< Offset: 0x228 RW DDR TMG10 F0 Register */
  __IOM uint32_t  DDR_TMG11_F0;                             /*!< Offset: 0x22c RW DDR TMG11 F0 Register */
  __IOM uint32_t  DDR_TMG12_F0;                             /*!< Offset: 0x230 RW DDR TMG12 F0 Register */
  __IM  uint32_t  RESERVECD141[3];                          /*!< Offset: 0x234 RO RESERVECD141[3] Register */
  __IOM uint32_t  ZQC_TMG0_F0;                              /*!< Offset: 0x240 RW ZQC TMG0 F0 Register */
  __IOM uint32_t  ZQC_TMG1_F0;                              /*!< Offset: 0x244 RW ZQC TMG1 F0 Register */
  __IM  uint32_t  RESERVECD146[2];                          /*!< Offset: 0x248 RO RESERVECD146[2] Register */
  __IOM uint32_t  DFI_TMG0_F0;                              /*!< Offset: 0x250 RW DFI TMG0 F0 Register */
  __IOM uint32_t  DFI_TMG1_F0;                              /*!< Offset: 0x254 RW DFI TMG1 F0 Register */
  __IOM uint32_t  DFI_TMG2_F0;                              /*!< Offset: 0x258 RW DFI TMG2 F0 Register */
  __IOM uint32_t  DFI_TMG3_F0;                              /*!< Offset: 0x25c RW DFI TMG3 F0 Register */
  __IM  uint32_t  RESERVECD152[4];                          /*!< Offset: 0x260 RO RESERVECD152[4] Register */
  __IOM uint32_t  REF_TMG0_F0;                              /*!< Offset: 0x270 RW REF TMG0 F0 Register */
  __IOM uint32_t  REF_TMG1_F0;                              /*!< Offset: 0x274 RW REF TMG1 F0 Register */
  __IM  uint32_t  RESERVECD158[2];                          /*!< Offset: 0x278 RO RESERVECD158[2] Register */
  __IOM uint32_t  MR_VAL0_F0;                               /*!< Offset: 0x280 RW MR VAL0 F0 Register */
  __IOM uint32_t  MR_VAL1_F0;                               /*!< Offset: 0x284 RW MR VAL1 F0 Register */
  __IOM uint32_t  MR_VAL2_F0;                               /*!< Offset: 0x288 RW MR VAL2 F0 Register */
  __IOM uint32_t  MR_VAL3_F0;                               /*!< Offset: 0x28c RW MR VAL3 F0 Register */
  __IM  uint32_t  RESERVECD164[4];                          /*!< Offset: 0x290 RO RESERVECD164[4] Register */
  __IOM uint32_t  RANK_TMG0_F0;                             /*!< Offset: 0x2a0 RW RANK TMG0 F0 Register */
  __IM  uint32_t  RESERVECD169[3];                          /*!< Offset: 0x2a4 RO RESERVECD169[3] Register */
  __IOM uint32_t  DERATE_TMG_F0;                            /*!< Offset: 0x2b0 RW DERATE TMG F0 Register */
  __IM  uint32_t  RESERVECD173[3];                          /*!< Offset: 0x2b4 RO RESERVECD173[3] Register */
  __IOM uint32_t  ODT_TMG_F0;                               /*!< Offset: 0x2c0 RW ODT TMG F0 Register */
  __IM  uint32_t  RESERVECD177[15];                         /*!< Offset: 0x2c4 RO RESERVECD177[15] Register */
  __IOM uint32_t  DDR_TMG0_F1;                              /*!< Offset: 0x300 RW DDR TMG0 F1 Register */
  __IOM uint32_t  DDR_TMG1_F1;                              /*!< Offset: 0x304 RW DDR TMG1 F1 Register */
  __IOM uint32_t  DDR_TMG2_F1;                              /*!< Offset: 0x308 RW DDR TMG2 F1 Register */
  __IOM uint32_t  DDR_TMG3_F1;                              /*!< Offset: 0x30c RW DDR TMG3 F1 Register */
  __IOM uint32_t  DDR_TMG4_F1;                              /*!< Offset: 0x310 RW DDR TMG4 F1 Register */
  __IOM uint32_t  DDR_TMG5_F1;                              /*!< Offset: 0x314 RW DDR TMG5 F1 Register */
  __IOM uint32_t  DDR_TMG6_F1;                              /*!< Offset: 0x318 RW DDR TMG6 F1 Register */
  __IOM uint32_t  DDR_TMG7_F1;                              /*!< Offset: 0x31c RW DDR TMG7 F1 Register */
  __IOM uint32_t  DDR_TMG8_F1;                              /*!< Offset: 0x320 RW DDR TMG8 F1 Register */
  __IOM uint32_t  DDR_TMG9_F1;                              /*!< Offset: 0x324 RW DDR TMG9 F1 Register */
  __IOM uint32_t  DDR_TMG10_F1;                             /*!< Offset: 0x328 RW DDR TMG10 F1 Register */
  __IOM uint32_t  DDR_TMG11_F1;                             /*!< Offset: 0x32c RW DDR TMG11 F1 Register */
  __IOM uint32_t  DDR_TMG12_F1;                             /*!< Offset: 0x330 RW DDR TMG12 F1 Register */
  __IM  uint32_t  RESERVECD205[3];                          /*!< Offset: 0x334 RO RESERVECD205[3] Register */
  __IOM uint32_t  ZQC_TMG0_F1;                              /*!< Offset: 0x340 RW ZQC TMG0 F1 Register */
  __IOM uint32_t  ZQC_TMG1_F1;                              /*!< Offset: 0x344 RW ZQC TMG1 F1 Register */
  __IM  uint32_t  RESERVECD210[2];                          /*!< Offset: 0x348 RO RESERVECD210[2] Register */
  __IOM uint32_t  DFI_TMG0_F1;                              /*!< Offset: 0x350 RW DFI TMG0 F1 Register */
  __IOM uint32_t  DFI_TMG1_F1;                              /*!< Offset: 0x354 RW DFI TMG1 F1 Register */
  __IOM uint32_t  DFI_TMG2_F1;                              /*!< Offset: 0x358 RW DFI TMG2 F1 Register */
  __IOM uint32_t  DFI_TMG3_F1;                              /*!< Offset: 0x35c RW DFI TMG3 F1 Register */
  __IM  uint32_t  RESERVECD216[4];                          /*!< Offset: 0x360 RO RESERVECD216[4] Register */
  __IOM uint32_t  REF_TMG0_F1;                              /*!< Offset: 0x370 RW REF TMG0 F1 Register */
  __IOM uint32_t  REF_TMG1_F1;                              /*!< Offset: 0x374 RW REF TMG1 F1 Register */
  __IM  uint32_t  RESERVECD222[2];                          /*!< Offset: 0x378 RO RESERVECD222[2] Register */
  __IOM uint32_t  MR_VAL0_F1;                               /*!< Offset: 0x380 RW MR VAL0 F1 Register */
  __IOM uint32_t  MR_VAL1_F1;                               /*!< Offset: 0x384 RW MR VAL1 F1 Register */
  __IOM uint32_t  MR_VAL2_F1;                               /*!< Offset: 0x388 RW MR VAL2 F1 Register */
  __IOM uint32_t  MR_VAL3_F1;                               /*!< Offset: 0x38c RW MR VAL3 F1 Register */
  __IM  uint32_t  RESERVECD228[4];                          /*!< Offset: 0x390 RO RESERVECD228[4] Register */
  __IOM uint32_t  RANK_TMG0_F1;                             /*!< Offset: 0x3a0 RW RANK TMG0 F1 Register */
  __IM  uint32_t  RESERVECD233[3];                          /*!< Offset: 0x3a4 RO RESERVECD233[3] Register */
  __IOM uint32_t  DERATE_TMG_F1;                            /*!< Offset: 0x3b0 RW DERATE TMG F1 Register */
  __IM  uint32_t  RESERVECD237[3];                          /*!< Offset: 0x3b4 RO RESERVECD237[3] Register */
  __IOM uint32_t  ODT_TMG_F1;                               /*!< Offset: 0x3c0 RW ODT TMG F1 Register */
  __IM  uint32_t  RESERVECD241[143];                        /*!< Offset: 0x3c4 RO RESERVECD241[143] Register */
  __IOM uint32_t  AXI_WR_CFG_t0;                            /*!< Offset: 0x600 RW AXI WR CFG t0 Register */
  __IOM uint32_t  AXI_RD_CFG_t0;                            /*!< Offset: 0x604 RW AXI RD CFG t0 Register */
  __IM  uint32_t  RESERVECD386[58];                         /*!< Offset: 0x608 RO RESERVECD386[58] Register */
  __IOM uint32_t  SCRB_WR_CFG;                              /*!< Offset: 0x6f0 RW SCRB WR CFG Register */
  __IOM uint32_t  SCRB_RD_CFG;                              /*!< Offset: 0x6f4 RW SCRB RD CFG Register */
  __IM  uint32_t  RESERVECD446[2];                          /*!< Offset: 0x6f8 RO RESERVECD446[2] Register */
  __IOM uint32_t  CIF2DEV_AMAP0;                            /*!< Offset: 0x700 RW CIF2DEV AMAP0 Register */
  __IOM uint32_t  CIF2DEV_AMAP1;                            /*!< Offset: 0x704 RW CIF2DEV AMAP1 Register */
  __IOM uint32_t  CIF2DEV_AMAP2;                            /*!< Offset: 0x708 RW CIF2DEV AMAP2 Register */
  __IOM uint32_t  CIF2DEV_AMAP3;                            /*!< Offset: 0x70c RW CIF2DEV AMAP3 Register */
  __IOM uint32_t  CIF2DEV_AMAP4;                            /*!< Offset: 0x710 RW CIF2DEV AMAP4 Register */
  __IOM uint32_t  CIF2DEV_AMAP5;                            /*!< Offset: 0x714 RW CIF2DEV AMAP5 Register */
  __IOM uint32_t  CIF2DEV_AMAP6;                            /*!< Offset: 0x718 RW CIF2DEV AMAP6 Register */
  __IOM uint32_t  CIF2DEV_AMAP7;                            /*!< Offset: 0x71c RW CIF2DEV AMAP7 Register */
  __IOM uint32_t  CIF2DEV_AMAP8;                            /*!< Offset: 0x720 RW CIF2DEV AMAP8 Register */
  __IOM uint32_t  CIF2DEV_AMAP9;                            /*!< Offset: 0x724 RW CIF2DEV AMAP9 Register */
  __IOM uint32_t  CIF2DEV_AMAP10;                           /*!< Offset: 0x728 RW CIF2DEV AMAP10 Register */
  __IM  uint32_t  RESERVECD459[21];                         /*!< Offset: 0x72c RO RESERVECD459[21] Register */
  __IOM uint32_t  DBG_CTRL;                                 /*!< Offset: 0x780 RW DBG CTRL Register */
  __IOM uint32_t  DBG_BUS0;                                 /*!< Offset: 0x784 RW DBG BUS0 Register */
  __IOM uint32_t  DBG_BUS1;                                 /*!< Offset: 0x788 RW DBG BUS1 Register */
  __IOM uint32_t  DBG_BUS2;                                 /*!< Offset: 0x78c RW DBG BUS2 Register */
  __IOM uint32_t  DBG_BUS3;                                 /*!< Offset: 0x790 RW DBG BUS3 Register */
  __IOM uint32_t  DBG_BUS4;                                 /*!< Offset: 0x794 RW DBG BUS4 Register */
  __IOM uint32_t  DBG_BUS5;                                 /*!< Offset: 0x798 RW DBG BUS5 Register */
  __IOM uint32_t  DBG_BUS6;                                 /*!< Offset: 0x79c RW DBG BUS6 Register */

}DDR_CTRL_TypeDef;

/**
  * \brief  ddr_phy_top Register Structure definition
  */
typedef struct {
  __IOM uint32_t  PHY_VER;                                  /*!< Offset: 0x0 RW PHY VER Register */
  __IOM uint32_t  DDR_TYPE;                                 /*!< Offset: 0x4 RW DDR TYPE Register */
  __IOM uint32_t  HM_DIS_CFG;                               /*!< Offset: 0x8 RW HM DIS CFG Register */
  __IM  uint32_t  RESERVECD3[1];                            /*!< Offset: 0xc RO RESERVECD3[1] Register */
  __IOM uint32_t  PAD_CAL_CFG;                              /*!< Offset: 0x10 RW PAD CAL CFG Register */
  __IOM uint32_t  PAD_CAL_CODE;                             /*!< Offset: 0x14 RW PAD CAL CODE Register */
  __IOM uint32_t  NXT_IO_PVT_CODE;                          /*!< Offset: 0x18 RW NXT IO PVT CODE Register */
  __IOM uint32_t  CUR_IO_PVT_CODE;                          /*!< Offset: 0x1c RW CUR IO PVT CODE Register */
  __IM  uint32_t  RESERVECD8[2];                            /*!< Offset: 0x20 RO RESERVECD8[2] Register */
  __IOM uint32_t  MCB_LPBK_CFG;                             /*!< Offset: 0x28 RW MCB LPBK CFG Register */
  __IM  uint32_t  RESERVECD11[1];                           /*!< Offset: 0x2c RO RESERVECD11[1] Register */
  __IOM uint32_t  MCB0_LPBK_STATUS;                         /*!< Offset: 0x30 RW MCB0 LPBK STATUS Register */
  __IM  uint32_t  RESERVECD13[7];                           /*!< Offset: 0x34 RO RESERVECD13[7] Register */
  __IOM uint32_t  CBT_CFG0;                                 /*!< Offset: 0x50 RW CBT CFG0 Register */
  __IOM uint32_t  CBT_CFG1;                                 /*!< Offset: 0x54 RW CBT CFG1 Register */
  __IOM uint32_t  CBT_CFG2;                                 /*!< Offset: 0x58 RW CBT CFG2 Register */
  __IOM uint32_t  CBT_CFG3;                                 /*!< Offset: 0x5c RW CBT CFG3 Register */
  __IOM uint32_t  CBT_CFG4;                                 /*!< Offset: 0x60 RW CBT CFG4 Register */
  __IOM uint32_t  CBT_CFG5;                                 /*!< Offset: 0x64 RW CBT CFG5 Register */
  __IOM uint32_t  CBT_CFG6;                                 /*!< Offset: 0x68 RW CBT CFG6 Register */
  __IOM uint32_t  CBT_CFG7;                                 /*!< Offset: 0x6c RW CBT CFG7 Register */
  __IOM uint32_t  CBT_CFG8;                                 /*!< Offset: 0x70 RW CBT CFG8 Register */
  __IOM uint32_t  CBT_STATUS;                               /*!< Offset: 0x74 RW CBT STATUS Register */
  __IM  uint32_t  RESERVECD30[2];                           /*!< Offset: 0x78 RO RESERVECD30[2] Register */
  __IOM uint32_t  MISC_CFG;                                 /*!< Offset: 0x80 RW MISC CFG Register */
  __IOM uint32_t  ACS4_MSTR_CFG;                            /*!< Offset: 0x84 RW ACS4 MSTR CFG Register */
  __IOM uint32_t  INTR_CFG;                                 /*!< Offset: 0x88 RW INTR CFG Register */
  __IOM uint32_t  INTR_STATUS;                              /*!< Offset: 0x8c RW INTR STATUS Register */
  __IOM uint32_t  TOP_F0_TMG;                               /*!< Offset: 0x90 RW TOP F0 TMG Register */
  __IOM uint32_t  TOP_F1_TMG;                               /*!< Offset: 0x94 RW TOP F1 TMG Register */
  __IM  uint32_t  RESERVECD38[10];                          /*!< Offset: 0x98 RO RESERVECD38[10] Register */
  __IOM uint32_t  CFG;                                      /*!< Offset: 0xc0 RW CFG Register */
  __IOM uint32_t  MISC_CTRL_OBS;                            /*!< Offset: 0xc4 RW MISC CTRL OBS Register */
  __IOM uint32_t  LP_OBS;                                   /*!< Offset: 0xc8 RW LP OBS Register */
  __IOM uint32_t  PAD_CAL_OBS;                              /*!< Offset: 0xcc RW PAD CAL OBS Register */
  __IM  uint32_t  RESERVECD52[3];                           /*!< Offset: 0xd0 RO RESERVECD52[3] Register */
  __IOM uint32_t  CBT_MISC_OBS;                             /*!< Offset: 0xdc RW CBT MISC OBS Register */
  __IOM uint32_t  CBT_CA_GRP0_LE_OBS;                       /*!< Offset: 0xe0 RW CBT CA GRP0 LE OBS Register */
  __IOM uint32_t  CBT_CA_GRP0_TE_OBS;                       /*!< Offset: 0xe4 RW CBT CA GRP0 TE OBS Register */
  __IM  uint32_t  RESERVECD58[6];                           /*!< Offset: 0xe8 RO RESERVECD58[6] Register */
  __IOM uint32_t  D34_AC_SWAP_CFG0;                         /*!< Offset: 0x100 RW D34 AC SWAP CFG0 Register */
  __IOM uint32_t  D34_AC_SWAP_CFG1;                         /*!< Offset: 0x104 RW D34 AC SWAP CFG1 Register */
  __IOM uint32_t  D34_AC_SWAP_CFG2;                         /*!< Offset: 0x108 RW D34 AC SWAP CFG2 Register */
  __IOM uint32_t  D34_AC_SWAP_CFG3;                         /*!< Offset: 0x10c RW D34 AC SWAP CFG3 Register */
  __IOM uint32_t  D34_AC_SWAP_CFG4;                         /*!< Offset: 0x110 RW D34 AC SWAP CFG4 Register */
  __IOM uint32_t  D34_AC_SWAP_CFG5;                         /*!< Offset: 0x114 RW D34 AC SWAP CFG5 Register */
  __IOM uint32_t  D34_AC_SWAP_CFG6;                         /*!< Offset: 0x118 RW D34 AC SWAP CFG6 Register */
  __IOM uint32_t  D34_AC_SWAP_CFG7;                         /*!< Offset: 0x11c RW D34 AC SWAP CFG7 Register */
  __IM  uint32_t  RESERVECD72[8];                           /*!< Offset: 0x120 RO RESERVECD72[8] Register */
  __IOM uint32_t  LP34_AC_SWAP_CFG0;                        /*!< Offset: 0x140 RW LP34 AC SWAP CFG0 Register */
  __IOM uint32_t  LP34_AC_SWAP_CFG1;                        /*!< Offset: 0x144 RW LP34 AC SWAP CFG1 Register */
  __IOM uint32_t  LP34_AC_SWAP_CFG2;                        /*!< Offset: 0x148 RW LP34 AC SWAP CFG2 Register */
  __IOM uint32_t  LP34_AC_SWAP_CFG3;                        /*!< Offset: 0x14c RW LP34 AC SWAP CFG3 Register */
  __IOM uint32_t  LP34_AC_SWAP_CFG4;                        /*!< Offset: 0x150 RW LP34 AC SWAP CFG4 Register */
  __IM  uint32_t  RESERVECD85[11];                          /*!< Offset: 0x154 RO RESERVECD85[11] Register */
  __IOM uint32_t  DB0_SWAP_CFG0;                            /*!< Offset: 0x180 RW DB0 SWAP CFG0 Register */
  __IOM uint32_t  DB0_SWAP_CFG1;                            /*!< Offset: 0x184 RW DB0 SWAP CFG1 Register */
  __IOM uint32_t  DB1_SWAP_CFG0;                            /*!< Offset: 0x188 RW DB1 SWAP CFG0 Register */
  __IOM uint32_t  DB1_SWAP_CFG1;                            /*!< Offset: 0x18c RW DB1 SWAP CFG1 Register */
  __IM  uint32_t  RESERVECD100[28];                         /*!< Offset: 0x190 RO RESERVECD100[28] Register */
  __IOM uint32_t  SLEW_CFG;                                 /*!< Offset: 0x200 RW SLEW CFG Register */
  __IOM uint32_t  RX_CAL_CFG;                               /*!< Offset: 0x204 RW RX CAL CFG Register */
  __IOM uint32_t  TSEL_CFG;                                 /*!< Offset: 0x208 RW TSEL CFG Register */
  __IOM uint32_t  MISC_PAD_CFG;                             /*!< Offset: 0x20c RW MISC PAD CFG Register */
  __IOM uint32_t  AC_PD_CFG0;                               /*!< Offset: 0x210 RW AC PD CFG0 Register */
  __IM  uint32_t  RESERVECD133[1];                          /*!< Offset: 0x214 RO RESERVECD133[1] Register */
  __IOM uint32_t  MISC_PD_CFG;                              /*!< Offset: 0x218 RW MISC PD CFG Register */
  __IOM uint32_t  DB_PD_CFG;                                /*!< Offset: 0x21c RW DB PD CFG Register */
  __IM  uint32_t  RESERVECD136[56];                         /*!< Offset: 0x220 RO RESERVECD136[56] Register */
  __IOM uint32_t  AC_ATB_CFG0;                              /*!< Offset: 0x300 RW AC ATB CFG0 Register */
  __IOM uint32_t  AC_ATB_CFG1;                              /*!< Offset: 0x304 RW AC ATB CFG1 Register */
  __IM  uint32_t  RESERVECD194[1];                          /*!< Offset: 0x308 RO RESERVECD194[1] Register */
  __IOM uint32_t  MISC_ATB_CFG;                             /*!< Offset: 0x30c RW MISC ATB CFG Register */
  __IOM uint32_t  DB_ATB_CFG0;                              /*!< Offset: 0x310 RW DB ATB CFG0 Register */
  __IOM uint32_t  DB_ATB_CFG1;                              /*!< Offset: 0x314 RW DB ATB CFG1 Register */
  __IM  uint32_t  RESERVECD198[10];                         /*!< Offset: 0x318 RO RESERVECD198[10] Register */
  __IOM uint32_t  AC_VREF_ATB_CFG;                          /*!< Offset: 0x340 RW AC VREF ATB CFG Register */
  __IOM uint32_t  DB_VREF_ATB_CFG;                          /*!< Offset: 0x344 RW DB VREF ATB CFG Register */

}DDR_PHY_TOP_TypeDef;

/**
  * \brief  ddr_phy_idt Register Structure definition
  */
typedef struct {
  __IOM uint32_t  GNRL_CFG;                                 /*!< Offset: 0x0 RW GNRL CFG Register */
  __IOM uint32_t  TRAIN_STEP_CFG;                           /*!< Offset: 0x4 RW TRAIN STEP CFG Register */
  __IOM uint32_t  TRAIN_MISC_CFG;                           /*!< Offset: 0x8 RW TRAIN MISC CFG Register */
  __IOM uint32_t  WDQLVL_CFG0;                              /*!< Offset: 0xc RW WDQLVL CFG0 Register */
  __IOM uint32_t  WDQLVL_CFG1;                              /*!< Offset: 0x10 RW WDQLVL CFG1 Register */
  __IOM uint32_t  DQ_VREF_CFG;                              /*!< Offset: 0x14 RW DQ VREF CFG Register */
  __IOM uint32_t  ODT_MAP;                                  /*!< Offset: 0x18 RW ODT MAP Register */
  __IOM uint32_t  CA_VREF_CFG;                              /*!< Offset: 0x1c RW CA VREF CFG Register */
  __IOM uint32_t  F0_VREF_RANGE_CFG;                        /*!< Offset: 0x20 RW F0 VREF RANGE CFG Register */
  __IOM uint32_t  F1_VREF_RANGE_CFG;                        /*!< Offset: 0x24 RW F1 VREF RANGE CFG Register */
  __IM  uint32_t  RESERVECD10[2];                           /*!< Offset: 0x28 RO RESERVECD10[2] Register */
  __IOM uint32_t  RETRAIN_CFG;                              /*!< Offset: 0x30 RW RETRAIN CFG Register */
  __IOM uint32_t  IDT_LVL_STATUS;                           /*!< Offset: 0x34 RW IDT LVL STATUS Register */
  __IM  uint32_t  RESERVECD14[2];                           /*!< Offset: 0x38 RO RESERVECD14[2] Register */
  __IOM uint32_t  CFG;                                      /*!< Offset: 0x40 RW CFG Register */
  __IOM uint32_t  DDR_INIT_OBS;                             /*!< Offset: 0x44 RW DDR INIT OBS Register */
  __IOM uint32_t  MR_SEQR_OBS;                              /*!< Offset: 0x48 RW MR SEQR OBS Register */
  __IOM uint32_t  WRLVL_CTRL_OBS;                           /*!< Offset: 0x4c RW WRLVL CTRL OBS Register */
  __IOM uint32_t  RDLVL_CTRL_OBS;                           /*!< Offset: 0x50 RW RDLVL CTRL OBS Register */
  __IOM uint32_t  WDQLVL_CTRL_OBS;                          /*!< Offset: 0x54 RW WDQLVL CTRL OBS Register */
  __IOM uint32_t  CALVL_CTRL_OBS;                           /*!< Offset: 0x58 RW CALVL CTRL OBS Register */
  __IOM uint32_t  PMI_CTRL_OBS;                             /*!< Offset: 0x5c RW PMI CTRL OBS Register */
  __IOM uint32_t  GLB_CTRL_OBS;                             /*!< Offset: 0x60 RW GLB CTRL OBS Register */
  __IOM uint32_t  FC_CTRL_OBS;                              /*!< Offset: 0x64 RW FC CTRL OBS Register */
  __IOM uint32_t  DFS_HDSHK_OBS;                            /*!< Offset: 0x68 RW DFS HDSHK OBS Register */
  __IOM uint32_t  REFM_OBS;                                 /*!< Offset: 0x6c RW REFM OBS Register */
  __IOM uint32_t  RSM_OBS;                                  /*!< Offset: 0x70 RW RSM OBS Register */
  __IOM uint32_t  MBIST_OBS;                                /*!< Offset: 0x74 RW MBIST OBS Register */
  __IM  uint32_t  RESERVECD30[2];                           /*!< Offset: 0x78 RO RESERVECD30[2] Register */
  __IOM uint32_t  MBIST_CTRL;                               /*!< Offset: 0x80 RW MBIST CTRL Register */
  __IOM uint32_t  MBIST_ADDR0;                              /*!< Offset: 0x84 RW MBIST ADDR0 Register */
  __IOM uint32_t  MBIST_ADDR1;                              /*!< Offset: 0x88 RW MBIST ADDR1 Register */
  __IOM uint32_t  MBIST_ADDR2;                              /*!< Offset: 0x8c RW MBIST ADDR2 Register */
  __IM  uint32_t  RESERVECD36[4];                           /*!< Offset: 0x90 RO RESERVECD36[4] Register */
  __IOM uint32_t  MBIST_STATUS;                             /*!< Offset: 0xa0 RW MBIST STATUS Register */
  __IOM uint32_t  MBIST_FAIL_ADDR0;                         /*!< Offset: 0xa4 RW MBIST FAIL ADDR0 Register */
  __IOM uint32_t  MBIST_FAIL_ADDR1;                         /*!< Offset: 0xa8 RW MBIST FAIL ADDR1 Register */
  __IM  uint32_t  RESERVECD43[1];                           /*!< Offset: 0xac RO RESERVECD43[1] Register */
  __IOM uint32_t  MBIST_FAIL_DB0;                           /*!< Offset: 0xb0 RW MBIST FAIL DB0 Register */
  __IOM uint32_t  MBIST_FAIL_DB1;                           /*!< Offset: 0xb4 RW MBIST FAIL DB1 Register */
  __IM  uint32_t  RESERVECD46[10];                          /*!< Offset: 0xb8 RO RESERVECD46[10] Register */
  __IOM uint32_t  AF_DDR_TMG0;                              /*!< Offset: 0xe0 RW AF DDR TMG0 Register */
  __IOM uint32_t  AF_DDR_TMG1;                              /*!< Offset: 0xe4 RW AF DDR TMG1 Register */
  __IOM uint32_t  AF_DFI_TMG0;                              /*!< Offset: 0xe8 RW AF DFI TMG0 Register */
  __IM  uint32_t  RESERVECD59[5];                           /*!< Offset: 0xec RO RESERVECD59[5] Register */
  __IOM uint32_t  F0_DDR_TMG0;                              /*!< Offset: 0x100 RW F0 DDR TMG0 Register */
  __IOM uint32_t  F0_DDR_TMG1;                              /*!< Offset: 0x104 RW F0 DDR TMG1 Register */
  __IOM uint32_t  F0_DDR_TMG2;                              /*!< Offset: 0x108 RW F0 DDR TMG2 Register */
  __IOM uint32_t  F0_DDR_TMG3;                              /*!< Offset: 0x10c RW F0 DDR TMG3 Register */
  __IOM uint32_t  F0_DDR_TMG4;                              /*!< Offset: 0x110 RW F0 DDR TMG4 Register */
  __IOM uint32_t  F0_DDR_TMG5;                              /*!< Offset: 0x114 RW F0 DDR TMG5 Register */
  __IOM uint32_t  F0_DDR_TMG6;                              /*!< Offset: 0x118 RW F0 DDR TMG6 Register */
  __IOM uint32_t  F0_DDR_TMG7;                              /*!< Offset: 0x11c RW F0 DDR TMG7 Register */
  __IOM uint32_t  F0_DFI_TMG0;                              /*!< Offset: 0x120 RW F0 DFI TMG0 Register */
  __IOM uint32_t  F0_DFI_TMG1;                              /*!< Offset: 0x124 RW F0 DFI TMG1 Register */
  __IOM uint32_t  F0_DFI_TMG2;                              /*!< Offset: 0x128 RW F0 DFI TMG2 Register */
  __IOM uint32_t  F0_DFI_TMG3;                              /*!< Offset: 0x12c RW F0 DFI TMG3 Register */
  __IOM uint32_t  F0_DFI_TMG4;                              /*!< Offset: 0x130 RW F0 DFI TMG4 Register */
  __IOM uint32_t  F0_DFI_TMG5;                              /*!< Offset: 0x134 RW F0 DFI TMG5 Register */
  __IOM uint32_t  F0_RETRAIN_TMG;                           /*!< Offset: 0x138 RW F0 RETRAIN TMG Register */
  __IOM uint32_t  F0_ODT_TMG;                               /*!< Offset: 0x13c RW F0 ODT TMG Register */
  __IOM uint32_t  F1_DDR_TMG0;                              /*!< Offset: 0x140 RW F1 DDR TMG0 Register */
  __IOM uint32_t  F1_DDR_TMG1;                              /*!< Offset: 0x144 RW F1 DDR TMG1 Register */
  __IOM uint32_t  F1_DDR_TMG2;                              /*!< Offset: 0x148 RW F1 DDR TMG2 Register */
  __IOM uint32_t  F1_DDR_TMG3;                              /*!< Offset: 0x14c RW F1 DDR TMG3 Register */
  __IOM uint32_t  F1_DDR_TMG4;                              /*!< Offset: 0x150 RW F1 DDR TMG4 Register */
  __IOM uint32_t  F1_DDR_TMG5;                              /*!< Offset: 0x154 RW F1 DDR TMG5 Register */
  __IOM uint32_t  F1_DDR_TMG6;                              /*!< Offset: 0x158 RW F1 DDR TMG6 Register */
  __IOM uint32_t  F1_DDR_TMG7;                              /*!< Offset: 0x15c RW F1 DDR TMG7 Register */
  __IOM uint32_t  F1_DFI_TMG0;                              /*!< Offset: 0x160 RW F1 DFI TMG0 Register */
  __IOM uint32_t  F1_DFI_TMG1;                              /*!< Offset: 0x164 RW F1 DFI TMG1 Register */
  __IOM uint32_t  F1_DFI_TMG2;                              /*!< Offset: 0x168 RW F1 DFI TMG2 Register */
  __IOM uint32_t  F1_DFI_TMG3;                              /*!< Offset: 0x16c RW F1 DFI TMG3 Register */
  __IOM uint32_t  F1_DFI_TMG4;                              /*!< Offset: 0x170 RW F1 DFI TMG4 Register */
  __IOM uint32_t  F1_DFI_TMG5;                              /*!< Offset: 0x174 RW F1 DFI TMG5 Register */
  __IOM uint32_t  F1_RETRAIN_TMG;                           /*!< Offset: 0x178 RW F1 RETRAIN TMG Register */
  __IOM uint32_t  F1_ODT_TMG;                               /*!< Offset: 0x17c RW F1 ODT TMG Register */
  __IM  uint32_t  RESERVECD96[32];                          /*!< Offset: 0x180 RO RESERVECD96[32] Register */
  __IOM uint32_t  F0_MR_CFG0;                               /*!< Offset: 0x200 RW F0 MR CFG0 Register */
  __IOM uint32_t  F0_MR_CFG1;                               /*!< Offset: 0x204 RW F0 MR CFG1 Register */
  __IOM uint32_t  F0_MR_CFG2;                               /*!< Offset: 0x208 RW F0 MR CFG2 Register */
  __IOM uint32_t  F0_MR_CFG3;                               /*!< Offset: 0x20c RW F0 MR CFG3 Register */
  __IOM uint32_t  F0_LP34_R0_MR_CFG0;                       /*!< Offset: 0x210 RW F0 LP34 R0 MR CFG0 Register */
  __IM  uint32_t  RESERVECD133[3];                          /*!< Offset: 0x214 RO RESERVECD133[3] Register */
  __IOM uint32_t  F0_LP34_R1_MR_CFG0;                       /*!< Offset: 0x220 RW F0 LP34 R1 MR CFG0 Register */
  __IM  uint32_t  RESERVECD137[8];                          /*!< Offset: 0x224 RO RESERVECD137[8] Register */
  __IOM uint32_t  F0_D34_R1_MR_CFG;                         /*!< Offset: 0x244 RW F0 D34 R1 MR CFG Register */
  __IM  uint32_t  RESERVECD146[6];                          /*!< Offset: 0x248 RO RESERVECD146[6] Register */
  __IOM uint32_t  F1_MR_CFG0;                               /*!< Offset: 0x260 RW F1 MR CFG0 Register */
  __IOM uint32_t  F1_MR_CFG1;                               /*!< Offset: 0x264 RW F1 MR CFG1 Register */
  __IOM uint32_t  F1_MR_CFG2;                               /*!< Offset: 0x268 RW F1 MR CFG2 Register */
  __IOM uint32_t  F1_MR_CFG3;                               /*!< Offset: 0x26c RW F1 MR CFG3 Register */
  __IOM uint32_t  F1_LP34_R0_MR_CFG0;                       /*!< Offset: 0x270 RW F1 LP34 R0 MR CFG0 Register */
  __IM  uint32_t  RESERVECD157[3];                          /*!< Offset: 0x274 RO RESERVECD157[3] Register */
  __IOM uint32_t  F1_LP34_R1_MR_CFG0;                       /*!< Offset: 0x280 RW F1 LP34 R1 MR CFG0 Register */
  __IM  uint32_t  RESERVECD161[8];                          /*!< Offset: 0x284 RO RESERVECD161[8] Register */
  __IOM uint32_t  F1_D34_R1_MR_CFG;                         /*!< Offset: 0x2a4 RW F1 D34 R1 MR CFG Register */
  __IM  uint32_t  RESERVECD170[62];                         /*!< Offset: 0x2a8 RO RESERVECD170[62] Register */
  __IOM uint32_t  AF_MR_CFG0;                               /*!< Offset: 0x3a0 RW AF MR CFG0 Register */
  __IOM uint32_t  AF_MR_CFG1;                               /*!< Offset: 0x3a4 RW AF MR CFG1 Register */
  __IM  uint32_t  RESERVECD234[2];                          /*!< Offset: 0x3a8 RO RESERVECD234[2] Register */
  __IOM uint32_t  AF_R0_FSP_CFG;                            /*!< Offset: 0x3b0 RW AF R0 FSP CFG Register */
  __IOM uint32_t  AF_R1_FSP_CFG;                            /*!< Offset: 0x3b4 RW AF R1 FSP CFG Register */
  __IM  uint32_t  RESERVECD238[2];                          /*!< Offset: 0x3b8 RO RESERVECD238[2] Register */
  __IOM uint32_t  BOOT_DDR_TMG0;                            /*!< Offset: 0x3c0 RW BOOT DDR TMG0 Register */
  __IOM uint32_t  BOOT_DDR_TMG1;                            /*!< Offset: 0x3c4 RW BOOT DDR TMG1 Register */
  __IOM uint32_t  BOOT_DDR_TMG2;                            /*!< Offset: 0x3c8 RW BOOT DDR TMG2 Register */
  __IM  uint32_t  RESERVECD243[1];                          /*!< Offset: 0x3cc RO RESERVECD243[1] Register */
  __IOM uint32_t  BOOT_DFI_TMG0;                            /*!< Offset: 0x3d0 RW BOOT DFI TMG0 Register */
  __IM  uint32_t  RESERVECD245[3];                          /*!< Offset: 0x3d4 RO RESERVECD245[3] Register */
  __IOM uint32_t  BOOT_MR_CFG0;                             /*!< Offset: 0x3e0 RW BOOT MR CFG0 Register */
  __IOM uint32_t  BOOT_MR_CFG1;                             /*!< Offset: 0x3e4 RW BOOT MR CFG1 Register */

}DDR_PHY_IDT_TypeDef;

/**
  * \brief  ddr_phy_dbyte Register Structure definition
  */
typedef struct {
  __IOM uint32_t  DB_GNRL_CFG;                              /*!< Offset: 0x0 RW DB GNRL CFG Register */
  __IOM uint32_t  DB_LPBK_CFG;                              /*!< Offset: 0x4 RW DB LPBK CFG Register */
  __IOM uint32_t  DB_LPBK_STATUS;                           /*!< Offset: 0x8 RW DB LPBK STATUS Register */
  __IM  uint32_t  RESERVECD3[1];                            /*!< Offset: 0xc RO RESERVECD3[1] Register */
  __IOM uint32_t  DB_MSTR_CFG;                              /*!< Offset: 0x10 RW DB MSTR CFG Register */
  __IOM uint32_t  DB_SW_CTRL_CFG;                           /*!< Offset: 0x14 RW DB SW CTRL CFG Register */
  __IOM uint32_t  DB_SWAP_CFG0;                             /*!< Offset: 0x18 RW DB SWAP CFG0 Register */
  __IOM uint32_t  DB_SWAP_CFG1;                             /*!< Offset: 0x1c RW DB SWAP CFG1 Register */
  __IOM uint32_t  DB_LVL_COM_CFG;                           /*!< Offset: 0x20 RW DB LVL COM CFG Register */
  __IOM uint32_t  DB_WRLVL_CFG;                             /*!< Offset: 0x24 RW DB WRLVL CFG Register */
  __IOM uint32_t  DB_GTLVL_CFG;                             /*!< Offset: 0x28 RW DB GTLVL CFG Register */
  __IOM uint32_t  DB_RDLVL_CFG0;                            /*!< Offset: 0x2c RW DB RDLVL CFG0 Register */
  __IOM uint32_t  DB_RDLVL_CFG1;                            /*!< Offset: 0x30 RW DB RDLVL CFG1 Register */
  __IOM uint32_t  DB_RDLVL_CFG2;                            /*!< Offset: 0x34 RW DB RDLVL CFG2 Register */
  __IM  uint32_t  RESERVECD14[2];                           /*!< Offset: 0x38 RO RESERVECD14[2] Register */
  __IOM uint32_t  DB_WDQLVL_CFG0;                           /*!< Offset: 0x40 RW DB WDQLVL CFG0 Register */
  __IOM uint32_t  DB_WDQLVL_CFG1;                           /*!< Offset: 0x44 RW DB WDQLVL CFG1 Register */
  __IOM uint32_t  DB_WDQLVL_CFG2;                           /*!< Offset: 0x48 RW DB WDQLVL CFG2 Register */
  __IOM uint32_t  DB_WDQLVL_CFG3;                           /*!< Offset: 0x4c RW DB WDQLVL CFG3 Register */
  __IOM uint32_t  DB_LVL_STATUS;                            /*!< Offset: 0x50 RW DB LVL STATUS Register */
  __IOM uint32_t  DB_RX_CAL_CFG;                            /*!< Offset: 0x54 RW DB RX CAL CFG Register */
  __IOM uint32_t  DB_DQ0_RX_CAL_CODE;                       /*!< Offset: 0x58 RW DB DQ0 RX CAL CODE Register */
  __IOM uint32_t  DB_DQ1_RX_CAL_CODE;                       /*!< Offset: 0x5c RW DB DQ1 RX CAL CODE Register */
  __IOM uint32_t  DB_DQ2_RX_CAL_CODE;                       /*!< Offset: 0x60 RW DB DQ2 RX CAL CODE Register */
  __IOM uint32_t  DB_DQ3_RX_CAL_CODE;                       /*!< Offset: 0x64 RW DB DQ3 RX CAL CODE Register */
  __IOM uint32_t  DB_DQ4_RX_CAL_CODE;                       /*!< Offset: 0x68 RW DB DQ4 RX CAL CODE Register */
  __IOM uint32_t  DB_DQ5_RX_CAL_CODE;                       /*!< Offset: 0x6c RW DB DQ5 RX CAL CODE Register */
  __IOM uint32_t  DB_DQ6_RX_CAL_CODE;                       /*!< Offset: 0x70 RW DB DQ6 RX CAL CODE Register */
  __IOM uint32_t  DB_DQ7_RX_CAL_CODE;                       /*!< Offset: 0x74 RW DB DQ7 RX CAL CODE Register */
  __IOM uint32_t  DB_DQ8_RX_CAL_CODE;                       /*!< Offset: 0x78 RW DB DQ8 RX CAL CODE Register */
  __IOM uint32_t  DB_DQS_RX_CAL_CODE;                       /*!< Offset: 0x7c RW DB DQS RX CAL CODE Register */
  __IM  uint32_t  RESERVECD32[1];                           /*!< Offset: 0x80 RO RESERVECD32[1] Register */
  __IOM uint32_t  DB_TSEL_CFG;                              /*!< Offset: 0x84 RW DB TSEL CFG Register */
  __IM  uint32_t  RESERVECD34[6];                           /*!< Offset: 0x88 RO RESERVECD34[6] Register */
  __IOM uint32_t  DB_OBS_CFG;                               /*!< Offset: 0xa0 RW DB OBS CFG Register */
  __IOM uint32_t  DB_MSTR_OBS;                              /*!< Offset: 0xa4 RW DB MSTR OBS Register */
  __IOM uint32_t  DB_SLV_WRDQS_OBS;                         /*!< Offset: 0xa8 RW DB SLV WRDQS OBS Register */
  __IOM uint32_t  DB_SLV_WRDQ_OBS;                          /*!< Offset: 0xac RW DB SLV WRDQ OBS Register */
  __IOM uint32_t  DB_SLV_RDDQS_OBS;                         /*!< Offset: 0xb0 RW DB SLV RDDQS OBS Register */
  __IOM uint32_t  DB_SLV_RDDQS_GT_OBS;                      /*!< Offset: 0xb4 RW DB SLV RDDQS GT OBS Register */
  __IOM uint32_t  DB_SLV_MISC_OBS;                          /*!< Offset: 0xb8 RW DB SLV MISC OBS Register */
  __IOM uint32_t  DB_WRLVL_OBS;                             /*!< Offset: 0xbc RW DB WRLVL OBS Register */
  __IM  uint32_t  RESERVECD48[1];                           /*!< Offset: 0xc0 RO RESERVECD48[1] Register */
  __IOM uint32_t  DB_WRLVL_MISC_OBS;                        /*!< Offset: 0xc4 RW DB WRLVL MISC OBS Register */
  __IOM uint32_t  DB_GTLVL_OBS;                             /*!< Offset: 0xc8 RW DB GTLVL OBS Register */
  __IM  uint32_t  RESERVECD51[1];                           /*!< Offset: 0xcc RO RESERVECD51[1] Register */
  __IOM uint32_t  DB_GTLVL_MISC_OBS;                        /*!< Offset: 0xd0 RW DB GTLVL MISC OBS Register */
  __IOM uint32_t  DB_RDLVL_DQS_R_OBS;                       /*!< Offset: 0xd4 RW DB RDLVL DQS R OBS Register */
  __IOM uint32_t  DB_RDLVL_DQS_F_OBS;                       /*!< Offset: 0xd8 RW DB RDLVL DQS F OBS Register */
  __IOM uint32_t  DB_RDLVL_MISC_OBS;                        /*!< Offset: 0xdc RW DB RDLVL MISC OBS Register */
  __IOM uint32_t  DB_WDQLVL_OBS;                            /*!< Offset: 0xe0 RW DB WDQLVL OBS Register */
  __IOM uint32_t  DB_WDQLVL_MISC_OBS;                       /*!< Offset: 0xe4 RW DB WDQLVL MISC OBS Register */
  __IOM uint32_t  DB_RX_CAL_OBS;                            /*!< Offset: 0xe8 RW DB RX CAL OBS Register */
  __IOM uint32_t  DB_RD_FIFO_OBS;                           /*!< Offset: 0xec RW DB RD FIFO OBS Register */
  __IOM uint32_t  DB_LPBK_OBS;                              /*!< Offset: 0xf0 RW DB LPBK OBS Register */
  __IM  uint32_t  RESERVECD61[3];                           /*!< Offset: 0xf4 RO RESERVECD61[3] Register */
  __IOM uint32_t  DB_F0_MISC_CFG;                           /*!< Offset: 0x100 RW DB F0 MISC CFG Register */
  __IOM uint32_t  DB_F1_MISC_CFG;                           /*!< Offset: 0x104 RW DB F1 MISC CFG Register */
  __IM  uint32_t  RESERVECD66[2];                           /*!< Offset: 0x108 RO RESERVECD66[2] Register */
  __IOM uint32_t  DB_F0_TMG;                                /*!< Offset: 0x110 RW DB F0 TMG Register */
  __IOM uint32_t  DB_F1_TMG;                                /*!< Offset: 0x114 RW DB F1 TMG Register */
  __IM  uint32_t  RESERVECD70[2];                           /*!< Offset: 0x118 RO RESERVECD70[2] Register */
  __IOM uint32_t  DB_F0_TMG1;                               /*!< Offset: 0x120 RW DB F0 TMG1 Register */
  __IOM uint32_t  DB_F1_TMG1;                               /*!< Offset: 0x124 RW DB F1 TMG1 Register */
  __IM  uint32_t  RESERVECD74[2];                           /*!< Offset: 0x128 RO RESERVECD74[2] Register */
  __IOM uint32_t  DB_F0_VREF_CFG;                           /*!< Offset: 0x130 RW DB F0 VREF CFG Register */
  __IOM uint32_t  DB_F1_VREF_CFG;                           /*!< Offset: 0x134 RW DB F1 VREF CFG Register */
  __IM  uint32_t  RESERVECD78[2];                           /*!< Offset: 0x138 RO RESERVECD78[2] Register */
  __IOM uint32_t  DB_F0_VREFSEL_CFG;                        /*!< Offset: 0x140 RW DB F0 VREFSEL CFG Register */
  __IOM uint32_t  DB_F1_VREFSEL_CFG;                        /*!< Offset: 0x144 RW DB F1 VREFSEL CFG Register */
  __IM  uint32_t  RESERVECD82[46];                          /*!< Offset: 0x148 RO RESERVECD82[46] Register */
  __IOM uint32_t  DB_F0_R0_WRDQS_INIT_CFG;                  /*!< Offset: 0x200 RW DB F0 R0 WRDQS INIT CFG Register */
  __IOM uint32_t  DB_F0_R0_WRDQS_CFG;                       /*!< Offset: 0x204 RW DB F0 R0 WRDQS CFG Register */
  __IOM uint32_t  DB_F0_R0_RDDQS_GT_START_CFG;              /*!< Offset: 0x208 RW DB F0 R0 RDDQS GT START CFG Register */
  __IOM uint32_t  DB_F0_R0_RDDQS_GT_CFG;                    /*!< Offset: 0x20c RW DB F0 R0 RDDQS GT CFG Register */
  __IM  uint32_t  RESERVECD132[4];                          /*!< Offset: 0x210 RO RESERVECD132[4] Register */
  __IOM uint32_t  DB_F0_R0_RDDQS_DQ0_CFG;                   /*!< Offset: 0x220 RW DB F0 R0 RDDQS DQ0 CFG Register */
  __IOM uint32_t  DB_F0_R0_RDDQS_DQ1_CFG;                   /*!< Offset: 0x224 RW DB F0 R0 RDDQS DQ1 CFG Register */
  __IOM uint32_t  DB_F0_R0_RDDQS_DQ2_CFG;                   /*!< Offset: 0x228 RW DB F0 R0 RDDQS DQ2 CFG Register */
  __IOM uint32_t  DB_F0_R0_RDDQS_DQ3_CFG;                   /*!< Offset: 0x22c RW DB F0 R0 RDDQS DQ3 CFG Register */
  __IOM uint32_t  DB_F0_R0_RDDQS_DQ4_CFG;                   /*!< Offset: 0x230 RW DB F0 R0 RDDQS DQ4 CFG Register */
  __IOM uint32_t  DB_F0_R0_RDDQS_DQ5_CFG;                   /*!< Offset: 0x234 RW DB F0 R0 RDDQS DQ5 CFG Register */
  __IOM uint32_t  DB_F0_R0_RDDQS_DQ6_CFG;                   /*!< Offset: 0x238 RW DB F0 R0 RDDQS DQ6 CFG Register */
  __IOM uint32_t  DB_F0_R0_RDDQS_DQ7_CFG;                   /*!< Offset: 0x23c RW DB F0 R0 RDDQS DQ7 CFG Register */
  __IOM uint32_t  DB_F0_R0_RDDQS_DQ8_CFG;                   /*!< Offset: 0x240 RW DB F0 R0 RDDQS DQ8 CFG Register */
  __IOM uint32_t  DB_F0_R0_WRDQ0_CFG;                       /*!< Offset: 0x244 RW DB F0 R0 WRDQ0 CFG Register */
  __IOM uint32_t  DB_F0_R0_WRDQ1_CFG;                       /*!< Offset: 0x248 RW DB F0 R0 WRDQ1 CFG Register */
  __IOM uint32_t  DB_F0_R0_WRDQ2_CFG;                       /*!< Offset: 0x24c RW DB F0 R0 WRDQ2 CFG Register */
  __IOM uint32_t  DB_F0_R0_WRDQ3_CFG;                       /*!< Offset: 0x250 RW DB F0 R0 WRDQ3 CFG Register */
  __IOM uint32_t  DB_F0_R0_WRDQ4_CFG;                       /*!< Offset: 0x254 RW DB F0 R0 WRDQ4 CFG Register */
  __IOM uint32_t  DB_F0_R0_WRDQ5_CFG;                       /*!< Offset: 0x258 RW DB F0 R0 WRDQ5 CFG Register */
  __IOM uint32_t  DB_F0_R0_WRDQ6_CFG;                       /*!< Offset: 0x25c RW DB F0 R0 WRDQ6 CFG Register */
  __IOM uint32_t  DB_F0_R0_WRDQ7_CFG;                       /*!< Offset: 0x260 RW DB F0 R0 WRDQ7 CFG Register */
  __IOM uint32_t  DB_F0_R0_WRDQ8_CFG;                       /*!< Offset: 0x264 RW DB F0 R0 WRDQ8 CFG Register */
  __IOM uint32_t  DB_F0_R0_WRDQS_SW_CFG;                    /*!< Offset: 0x268 RW DB F0 R0 WRDQS SW CFG Register */
  __IM  uint32_t  RESERVECD155[1];                          /*!< Offset: 0x26c RO RESERVECD155[1] Register */
  __IOM uint32_t  DB_F0_R0_WRDQ_SW_CFG;                     /*!< Offset: 0x270 RW DB F0 R0 WRDQ SW CFG Register */
  __IOM uint32_t  DB_F0_R0_WRDQ0_SW_CFG;                    /*!< Offset: 0x274 RW DB F0 R0 WRDQ0 SW CFG Register */
  __IOM uint32_t  DB_F0_R0_WRDQ1_SW_CFG;                    /*!< Offset: 0x278 RW DB F0 R0 WRDQ1 SW CFG Register */
  __IOM uint32_t  DB_F0_R0_WRDQ2_SW_CFG;                    /*!< Offset: 0x27c RW DB F0 R0 WRDQ2 SW CFG Register */
  __IOM uint32_t  DB_F0_R0_WRDQ3_SW_CFG;                    /*!< Offset: 0x280 RW DB F0 R0 WRDQ3 SW CFG Register */
  __IOM uint32_t  DB_F0_R0_WRDQ4_SW_CFG;                    /*!< Offset: 0x284 RW DB F0 R0 WRDQ4 SW CFG Register */
  __IOM uint32_t  DB_F0_R0_WRDQ5_SW_CFG;                    /*!< Offset: 0x288 RW DB F0 R0 WRDQ5 SW CFG Register */
  __IOM uint32_t  DB_F0_R0_WRDQ6_SW_CFG;                    /*!< Offset: 0x28c RW DB F0 R0 WRDQ6 SW CFG Register */
  __IOM uint32_t  DB_F0_R0_WRDQ7_SW_CFG;                    /*!< Offset: 0x290 RW DB F0 R0 WRDQ7 SW CFG Register */
  __IOM uint32_t  DB_F0_R0_WRDQ8_SW_CFG;                    /*!< Offset: 0x294 RW DB F0 R0 WRDQ8 SW CFG Register */
  __IOM uint32_t  DB_F0_R0_RDDQS_SW_CFG;                    /*!< Offset: 0x298 RW DB F0 R0 RDDQS SW CFG Register */
  __IOM uint32_t  DB_F0_R0_RDDQS_DQ0_SW_CFG;                /*!< Offset: 0x29c RW DB F0 R0 RDDQS DQ0 SW CFG Register */
  __IOM uint32_t  DB_F0_R0_RDDQS_DQ1_SW_CFG;                /*!< Offset: 0x2a0 RW DB F0 R0 RDDQS DQ1 SW CFG Register */
  __IOM uint32_t  DB_F0_R0_RDDQS_DQ2_SW_CFG;                /*!< Offset: 0x2a4 RW DB F0 R0 RDDQS DQ2 SW CFG Register */
  __IOM uint32_t  DB_F0_R0_RDDQS_DQ3_SW_CFG;                /*!< Offset: 0x2a8 RW DB F0 R0 RDDQS DQ3 SW CFG Register */
  __IOM uint32_t  DB_F0_R0_RDDQS_DQ4_SW_CFG;                /*!< Offset: 0x2ac RW DB F0 R0 RDDQS DQ4 SW CFG Register */
  __IOM uint32_t  DB_F0_R0_RDDQS_DQ5_SW_CFG;                /*!< Offset: 0x2b0 RW DB F0 R0 RDDQS DQ5 SW CFG Register */
  __IOM uint32_t  DB_F0_R0_RDDQS_DQ6_SW_CFG;                /*!< Offset: 0x2b4 RW DB F0 R0 RDDQS DQ6 SW CFG Register */
  __IOM uint32_t  DB_F0_R0_RDDQS_DQ7_SW_CFG;                /*!< Offset: 0x2b8 RW DB F0 R0 RDDQS DQ7 SW CFG Register */
  __IOM uint32_t  DB_F0_R0_RDDQS_DQ8_SW_CFG;                /*!< Offset: 0x2bc RW DB F0 R0 RDDQS DQ8 SW CFG Register */
  __IOM uint32_t  DB_F0_R0_RDDQS_GT_SW_CFG;                 /*!< Offset: 0x2c0 RW DB F0 R0 RDDQS GT SW CFG Register */
  __IM  uint32_t  RESERVECD177[15];                         /*!< Offset: 0x2c4 RO RESERVECD177[15] Register */
  __IOM uint32_t  DB_F0_R1_WRDQS_INIT_CFG;                  /*!< Offset: 0x300 RW DB F0 R1 WRDQS INIT CFG Register */
  __IOM uint32_t  DB_F0_R1_WRDQS_CFG;                       /*!< Offset: 0x304 RW DB F0 R1 WRDQS CFG Register */
  __IOM uint32_t  DB_F0_R1_RDDQS_GT_START_CFG;              /*!< Offset: 0x308 RW DB F0 R1 RDDQS GT START CFG Register */
  __IOM uint32_t  DB_F0_R1_RDDQS_GT_CFG;                    /*!< Offset: 0x30c RW DB F0 R1 RDDQS GT CFG Register */
  __IM  uint32_t  RESERVECD196[4];                          /*!< Offset: 0x310 RO RESERVECD196[4] Register */
  __IOM uint32_t  DB_F0_R1_RDDQS_DQ0_CFG;                   /*!< Offset: 0x320 RW DB F0 R1 RDDQS DQ0 CFG Register */
  __IOM uint32_t  DB_F0_R1_RDDQS_DQ1_CFG;                   /*!< Offset: 0x324 RW DB F0 R1 RDDQS DQ1 CFG Register */
  __IOM uint32_t  DB_F0_R1_RDDQS_DQ2_CFG;                   /*!< Offset: 0x328 RW DB F0 R1 RDDQS DQ2 CFG Register */
  __IOM uint32_t  DB_F0_R1_RDDQS_DQ3_CFG;                   /*!< Offset: 0x32c RW DB F0 R1 RDDQS DQ3 CFG Register */
  __IOM uint32_t  DB_F0_R1_RDDQS_DQ4_CFG;                   /*!< Offset: 0x330 RW DB F0 R1 RDDQS DQ4 CFG Register */
  __IOM uint32_t  DB_F0_R1_RDDQS_DQ5_CFG;                   /*!< Offset: 0x334 RW DB F0 R1 RDDQS DQ5 CFG Register */
  __IOM uint32_t  DB_F0_R1_RDDQS_DQ6_CFG;                   /*!< Offset: 0x338 RW DB F0 R1 RDDQS DQ6 CFG Register */
  __IOM uint32_t  DB_F0_R1_RDDQS_DQ7_CFG;                   /*!< Offset: 0x33c RW DB F0 R1 RDDQS DQ7 CFG Register */
  __IOM uint32_t  DB_F0_R1_RDDQS_DQ8_CFG;                   /*!< Offset: 0x340 RW DB F0 R1 RDDQS DQ8 CFG Register */
  __IOM uint32_t  DB_F0_R1_WRDQ0_CFG;                       /*!< Offset: 0x344 RW DB F0 R1 WRDQ0 CFG Register */
  __IOM uint32_t  DB_F0_R1_WRDQ1_CFG;                       /*!< Offset: 0x348 RW DB F0 R1 WRDQ1 CFG Register */
  __IOM uint32_t  DB_F0_R1_WRDQ2_CFG;                       /*!< Offset: 0x34c RW DB F0 R1 WRDQ2 CFG Register */
  __IOM uint32_t  DB_F0_R1_WRDQ3_CFG;                       /*!< Offset: 0x350 RW DB F0 R1 WRDQ3 CFG Register */
  __IOM uint32_t  DB_F0_R1_WRDQ4_CFG;                       /*!< Offset: 0x354 RW DB F0 R1 WRDQ4 CFG Register */
  __IOM uint32_t  DB_F0_R1_WRDQ5_CFG;                       /*!< Offset: 0x358 RW DB F0 R1 WRDQ5 CFG Register */
  __IOM uint32_t  DB_F0_R1_WRDQ6_CFG;                       /*!< Offset: 0x35c RW DB F0 R1 WRDQ6 CFG Register */
  __IOM uint32_t  DB_F0_R1_WRDQ7_CFG;                       /*!< Offset: 0x360 RW DB F0 R1 WRDQ7 CFG Register */
  __IOM uint32_t  DB_F0_R1_WRDQ8_CFG;                       /*!< Offset: 0x364 RW DB F0 R1 WRDQ8 CFG Register */
  __IOM uint32_t  DB_F0_R1_WRDQS_SW_CFG;                    /*!< Offset: 0x368 RW DB F0 R1 WRDQS SW CFG Register */
  __IM  uint32_t  RESERVECD219[1];                          /*!< Offset: 0x36c RO RESERVECD219[1] Register */
  __IOM uint32_t  DB_F0_R1_WRDQ_SW_CFG;                     /*!< Offset: 0x370 RW DB F0 R1 WRDQ SW CFG Register */
  __IOM uint32_t  DB_F0_R1_WRDQ0_SW_CFG;                    /*!< Offset: 0x374 RW DB F0 R1 WRDQ0 SW CFG Register */
  __IOM uint32_t  DB_F0_R1_WRDQ1_SW_CFG;                    /*!< Offset: 0x378 RW DB F0 R1 WRDQ1 SW CFG Register */
  __IOM uint32_t  DB_F0_R1_WRDQ2_SW_CFG;                    /*!< Offset: 0x37c RW DB F0 R1 WRDQ2 SW CFG Register */
  __IOM uint32_t  DB_F0_R1_WRDQ3_SW_CFG;                    /*!< Offset: 0x380 RW DB F0 R1 WRDQ3 SW CFG Register */
  __IOM uint32_t  DB_F0_R1_WRDQ4_SW_CFG;                    /*!< Offset: 0x384 RW DB F0 R1 WRDQ4 SW CFG Register */
  __IOM uint32_t  DB_F0_R1_WRDQ5_SW_CFG;                    /*!< Offset: 0x388 RW DB F0 R1 WRDQ5 SW CFG Register */
  __IOM uint32_t  DB_F0_R1_WRDQ6_SW_CFG;                    /*!< Offset: 0x38c RW DB F0 R1 WRDQ6 SW CFG Register */
  __IOM uint32_t  DB_F0_R1_WRDQ7_SW_CFG;                    /*!< Offset: 0x390 RW DB F0 R1 WRDQ7 SW CFG Register */
  __IOM uint32_t  DB_F0_R1_WRDQ8_SW_CFG;                    /*!< Offset: 0x394 RW DB F0 R1 WRDQ8 SW CFG Register */
  __IOM uint32_t  DB_F0_R1_RDDQS_SW_CFG;                    /*!< Offset: 0x398 RW DB F0 R1 RDDQS SW CFG Register */
  __IOM uint32_t  DB_F0_R1_RDDQS_DQ0_SW_CFG;                /*!< Offset: 0x39c RW DB F0 R1 RDDQS DQ0 SW CFG Register */
  __IOM uint32_t  DB_F0_R1_RDDQS_DQ1_SW_CFG;                /*!< Offset: 0x3a0 RW DB F0 R1 RDDQS DQ1 SW CFG Register */
  __IOM uint32_t  DB_F0_R1_RDDQS_DQ2_SW_CFG;                /*!< Offset: 0x3a4 RW DB F0 R1 RDDQS DQ2 SW CFG Register */
  __IOM uint32_t  DB_F0_R1_RDDQS_DQ3_SW_CFG;                /*!< Offset: 0x3a8 RW DB F0 R1 RDDQS DQ3 SW CFG Register */
  __IOM uint32_t  DB_F0_R1_RDDQS_DQ4_SW_CFG;                /*!< Offset: 0x3ac RW DB F0 R1 RDDQS DQ4 SW CFG Register */
  __IOM uint32_t  DB_F0_R1_RDDQS_DQ5_SW_CFG;                /*!< Offset: 0x3b0 RW DB F0 R1 RDDQS DQ5 SW CFG Register */
  __IOM uint32_t  DB_F0_R1_RDDQS_DQ6_SW_CFG;                /*!< Offset: 0x3b4 RW DB F0 R1 RDDQS DQ6 SW CFG Register */
  __IOM uint32_t  DB_F0_R1_RDDQS_DQ7_SW_CFG;                /*!< Offset: 0x3b8 RW DB F0 R1 RDDQS DQ7 SW CFG Register */
  __IOM uint32_t  DB_F0_R1_RDDQS_DQ8_SW_CFG;                /*!< Offset: 0x3bc RW DB F0 R1 RDDQS DQ8 SW CFG Register */
  __IOM uint32_t  DB_F0_R1_RDDQS_GT_SW_CFG;                 /*!< Offset: 0x3c0 RW DB F0 R1 RDDQS GT SW CFG Register */
  __IM  uint32_t  RESERVECD241[15];                         /*!< Offset: 0x3c4 RO RESERVECD241[15] Register */
  __IOM uint32_t  DB_F1_R0_WRDQS_INIT_CFG;                  /*!< Offset: 0x400 RW DB F1 R0 WRDQS INIT CFG Register */
  __IOM uint32_t  DB_F1_R0_WRDQS_CFG;                       /*!< Offset: 0x404 RW DB F1 R0 WRDQS CFG Register */
  __IOM uint32_t  DB_F1_R0_RDDQS_GT_START_CFG;              /*!< Offset: 0x408 RW DB F1 R0 RDDQS GT START CFG Register */
  __IOM uint32_t  DB_F1_R0_RDDQS_GT_CFG;                    /*!< Offset: 0x40c RW DB F1 R0 RDDQS GT CFG Register */
  __IM  uint32_t  RESERVECD260[4];                          /*!< Offset: 0x410 RO RESERVECD260[4] Register */
  __IOM uint32_t  DB_F1_R0_RDDQS_DQ0_CFG;                   /*!< Offset: 0x420 RW DB F1 R0 RDDQS DQ0 CFG Register */
  __IOM uint32_t  DB_F1_R0_RDDQS_DQ1_CFG;                   /*!< Offset: 0x424 RW DB F1 R0 RDDQS DQ1 CFG Register */
  __IOM uint32_t  DB_F1_R0_RDDQS_DQ2_CFG;                   /*!< Offset: 0x428 RW DB F1 R0 RDDQS DQ2 CFG Register */
  __IOM uint32_t  DB_F1_R0_RDDQS_DQ3_CFG;                   /*!< Offset: 0x42c RW DB F1 R0 RDDQS DQ3 CFG Register */
  __IOM uint32_t  DB_F1_R0_RDDQS_DQ4_CFG;                   /*!< Offset: 0x430 RW DB F1 R0 RDDQS DQ4 CFG Register */
  __IOM uint32_t  DB_F1_R0_RDDQS_DQ5_CFG;                   /*!< Offset: 0x434 RW DB F1 R0 RDDQS DQ5 CFG Register */
  __IOM uint32_t  DB_F1_R0_RDDQS_DQ6_CFG;                   /*!< Offset: 0x438 RW DB F1 R0 RDDQS DQ6 CFG Register */
  __IOM uint32_t  DB_F1_R0_RDDQS_DQ7_CFG;                   /*!< Offset: 0x43c RW DB F1 R0 RDDQS DQ7 CFG Register */
  __IOM uint32_t  DB_F1_R0_RDDQS_DQ8_CFG;                   /*!< Offset: 0x440 RW DB F1 R0 RDDQS DQ8 CFG Register */
  __IOM uint32_t  DB_F1_R0_WRDQ0_CFG;                       /*!< Offset: 0x444 RW DB F1 R0 WRDQ0 CFG Register */
  __IOM uint32_t  DB_F1_R0_WRDQ1_CFG;                       /*!< Offset: 0x448 RW DB F1 R0 WRDQ1 CFG Register */
  __IOM uint32_t  DB_F1_R0_WRDQ2_CFG;                       /*!< Offset: 0x44c RW DB F1 R0 WRDQ2 CFG Register */
  __IOM uint32_t  DB_F1_R0_WRDQ3_CFG;                       /*!< Offset: 0x450 RW DB F1 R0 WRDQ3 CFG Register */
  __IOM uint32_t  DB_F1_R0_WRDQ4_CFG;                       /*!< Offset: 0x454 RW DB F1 R0 WRDQ4 CFG Register */
  __IOM uint32_t  DB_F1_R0_WRDQ5_CFG;                       /*!< Offset: 0x458 RW DB F1 R0 WRDQ5 CFG Register */
  __IOM uint32_t  DB_F1_R0_WRDQ6_CFG;                       /*!< Offset: 0x45c RW DB F1 R0 WRDQ6 CFG Register */
  __IOM uint32_t  DB_F1_R0_WRDQ7_CFG;                       /*!< Offset: 0x460 RW DB F1 R0 WRDQ7 CFG Register */
  __IOM uint32_t  DB_F1_R0_WRDQ8_CFG;                       /*!< Offset: 0x464 RW DB F1 R0 WRDQ8 CFG Register */
  __IOM uint32_t  DB_F1_R0_WRDQS_SW_CFG;                    /*!< Offset: 0x468 RW DB F1 R0 WRDQS SW CFG Register */
  __IM  uint32_t  RESERVECD283[1];                          /*!< Offset: 0x46c RO RESERVECD283[1] Register */
  __IOM uint32_t  DB_F1_R0_WRDQ_SW_CFG;                     /*!< Offset: 0x470 RW DB F1 R0 WRDQ SW CFG Register */
  __IOM uint32_t  DB_F1_R0_WRDQ0_SW_CFG;                    /*!< Offset: 0x474 RW DB F1 R0 WRDQ0 SW CFG Register */
  __IOM uint32_t  DB_F1_R0_WRDQ1_SW_CFG;                    /*!< Offset: 0x478 RW DB F1 R0 WRDQ1 SW CFG Register */
  __IOM uint32_t  DB_F1_R0_WRDQ2_SW_CFG;                    /*!< Offset: 0x47c RW DB F1 R0 WRDQ2 SW CFG Register */
  __IOM uint32_t  DB_F1_R0_WRDQ3_SW_CFG;                    /*!< Offset: 0x480 RW DB F1 R0 WRDQ3 SW CFG Register */
  __IOM uint32_t  DB_F1_R0_WRDQ4_SW_CFG;                    /*!< Offset: 0x484 RW DB F1 R0 WRDQ4 SW CFG Register */
  __IOM uint32_t  DB_F1_R0_WRDQ5_SW_CFG;                    /*!< Offset: 0x488 RW DB F1 R0 WRDQ5 SW CFG Register */
  __IOM uint32_t  DB_F1_R0_WRDQ6_SW_CFG;                    /*!< Offset: 0x48c RW DB F1 R0 WRDQ6 SW CFG Register */
  __IOM uint32_t  DB_F1_R0_WRDQ7_SW_CFG;                    /*!< Offset: 0x490 RW DB F1 R0 WRDQ7 SW CFG Register */
  __IOM uint32_t  DB_F1_R0_WRDQ8_SW_CFG;                    /*!< Offset: 0x494 RW DB F1 R0 WRDQ8 SW CFG Register */
  __IOM uint32_t  DB_F1_R0_RDDQS_SW_CFG;                    /*!< Offset: 0x498 RW DB F1 R0 RDDQS SW CFG Register */
  __IOM uint32_t  DB_F1_R0_RDDQS_DQ0_SW_CFG;                /*!< Offset: 0x49c RW DB F1 R0 RDDQS DQ0 SW CFG Register */
  __IOM uint32_t  DB_F1_R0_RDDQS_DQ1_SW_CFG;                /*!< Offset: 0x4a0 RW DB F1 R0 RDDQS DQ1 SW CFG Register */
  __IOM uint32_t  DB_F1_R0_RDDQS_DQ2_SW_CFG;                /*!< Offset: 0x4a4 RW DB F1 R0 RDDQS DQ2 SW CFG Register */
  __IOM uint32_t  DB_F1_R0_RDDQS_DQ3_SW_CFG;                /*!< Offset: 0x4a8 RW DB F1 R0 RDDQS DQ3 SW CFG Register */
  __IOM uint32_t  DB_F1_R0_RDDQS_DQ4_SW_CFG;                /*!< Offset: 0x4ac RW DB F1 R0 RDDQS DQ4 SW CFG Register */
  __IOM uint32_t  DB_F1_R0_RDDQS_DQ5_SW_CFG;                /*!< Offset: 0x4b0 RW DB F1 R0 RDDQS DQ5 SW CFG Register */
  __IOM uint32_t  DB_F1_R0_RDDQS_DQ6_SW_CFG;                /*!< Offset: 0x4b4 RW DB F1 R0 RDDQS DQ6 SW CFG Register */
  __IOM uint32_t  DB_F1_R0_RDDQS_DQ7_SW_CFG;                /*!< Offset: 0x4b8 RW DB F1 R0 RDDQS DQ7 SW CFG Register */
  __IOM uint32_t  DB_F1_R0_RDDQS_DQ8_SW_CFG;                /*!< Offset: 0x4bc RW DB F1 R0 RDDQS DQ8 SW CFG Register */
  __IOM uint32_t  DB_F1_R0_RDDQS_GT_SW_CFG;                 /*!< Offset: 0x4c0 RW DB F1 R0 RDDQS GT SW CFG Register */
  __IM  uint32_t  RESERVECD305[15];                         /*!< Offset: 0x4c4 RO RESERVECD305[15] Register */
  __IOM uint32_t  DB_F1_R1_WRDQS_INIT_CFG;                  /*!< Offset: 0x500 RW DB F1 R1 WRDQS INIT CFG Register */
  __IOM uint32_t  DB_F1_R1_WRDQS_CFG;                       /*!< Offset: 0x504 RW DB F1 R1 WRDQS CFG Register */
  __IOM uint32_t  DB_F1_R1_RDDQS_GT_START_CFG;              /*!< Offset: 0x508 RW DB F1 R1 RDDQS GT START CFG Register */
  __IOM uint32_t  DB_F1_R1_RDDQS_GT_CFG;                    /*!< Offset: 0x50c RW DB F1 R1 RDDQS GT CFG Register */
  __IM  uint32_t  RESERVECD324[4];                          /*!< Offset: 0x510 RO RESERVECD324[4] Register */
  __IOM uint32_t  DB_F1_R1_RDDQS_DQ0_CFG;                   /*!< Offset: 0x520 RW DB F1 R1 RDDQS DQ0 CFG Register */
  __IOM uint32_t  DB_F1_R1_RDDQS_DQ1_CFG;                   /*!< Offset: 0x524 RW DB F1 R1 RDDQS DQ1 CFG Register */
  __IOM uint32_t  DB_F1_R1_RDDQS_DQ2_CFG;                   /*!< Offset: 0x528 RW DB F1 R1 RDDQS DQ2 CFG Register */
  __IOM uint32_t  DB_F1_R1_RDDQS_DQ3_CFG;                   /*!< Offset: 0x52c RW DB F1 R1 RDDQS DQ3 CFG Register */
  __IOM uint32_t  DB_F1_R1_RDDQS_DQ4_CFG;                   /*!< Offset: 0x530 RW DB F1 R1 RDDQS DQ4 CFG Register */
  __IOM uint32_t  DB_F1_R1_RDDQS_DQ5_CFG;                   /*!< Offset: 0x534 RW DB F1 R1 RDDQS DQ5 CFG Register */
  __IOM uint32_t  DB_F1_R1_RDDQS_DQ6_CFG;                   /*!< Offset: 0x538 RW DB F1 R1 RDDQS DQ6 CFG Register */
  __IOM uint32_t  DB_F1_R1_RDDQS_DQ7_CFG;                   /*!< Offset: 0x53c RW DB F1 R1 RDDQS DQ7 CFG Register */
  __IOM uint32_t  DB_F1_R1_RDDQS_DQ8_CFG;                   /*!< Offset: 0x540 RW DB F1 R1 RDDQS DQ8 CFG Register */
  __IOM uint32_t  DB_F1_R1_WRDQ0_CFG;                       /*!< Offset: 0x544 RW DB F1 R1 WRDQ0 CFG Register */
  __IOM uint32_t  DB_F1_R1_WRDQ1_CFG;                       /*!< Offset: 0x548 RW DB F1 R1 WRDQ1 CFG Register */
  __IOM uint32_t  DB_F1_R1_WRDQ2_CFG;                       /*!< Offset: 0x54c RW DB F1 R1 WRDQ2 CFG Register */
  __IOM uint32_t  DB_F1_R1_WRDQ3_CFG;                       /*!< Offset: 0x550 RW DB F1 R1 WRDQ3 CFG Register */
  __IOM uint32_t  DB_F1_R1_WRDQ4_CFG;                       /*!< Offset: 0x554 RW DB F1 R1 WRDQ4 CFG Register */
  __IOM uint32_t  DB_F1_R1_WRDQ5_CFG;                       /*!< Offset: 0x558 RW DB F1 R1 WRDQ5 CFG Register */
  __IOM uint32_t  DB_F1_R1_WRDQ6_CFG;                       /*!< Offset: 0x55c RW DB F1 R1 WRDQ6 CFG Register */
  __IOM uint32_t  DB_F1_R1_WRDQ7_CFG;                       /*!< Offset: 0x560 RW DB F1 R1 WRDQ7 CFG Register */
  __IOM uint32_t  DB_F1_R1_WRDQ8_CFG;                       /*!< Offset: 0x564 RW DB F1 R1 WRDQ8 CFG Register */
  __IOM uint32_t  DB_F1_R1_WRDQS_SW_CFG;                    /*!< Offset: 0x568 RW DB F1 R1 WRDQS SW CFG Register */
  __IM  uint32_t  RESERVECD347[1];                          /*!< Offset: 0x56c RO RESERVECD347[1] Register */
  __IOM uint32_t  DB_F1_R1_WRDQ_SW_CFG;                     /*!< Offset: 0x570 RW DB F1 R1 WRDQ SW CFG Register */
  __IOM uint32_t  DB_F1_R1_WRDQ0_SW_CFG;                    /*!< Offset: 0x574 RW DB F1 R1 WRDQ0 SW CFG Register */
  __IOM uint32_t  DB_F1_R1_WRDQ1_SW_CFG;                    /*!< Offset: 0x578 RW DB F1 R1 WRDQ1 SW CFG Register */
  __IOM uint32_t  DB_F1_R1_WRDQ2_SW_CFG;                    /*!< Offset: 0x57c RW DB F1 R1 WRDQ2 SW CFG Register */
  __IOM uint32_t  DB_F1_R1_WRDQ3_SW_CFG;                    /*!< Offset: 0x580 RW DB F1 R1 WRDQ3 SW CFG Register */
  __IOM uint32_t  DB_F1_R1_WRDQ4_SW_CFG;                    /*!< Offset: 0x584 RW DB F1 R1 WRDQ4 SW CFG Register */
  __IOM uint32_t  DB_F1_R1_WRDQ5_SW_CFG;                    /*!< Offset: 0x588 RW DB F1 R1 WRDQ5 SW CFG Register */
  __IOM uint32_t  DB_F1_R1_WRDQ6_SW_CFG;                    /*!< Offset: 0x58c RW DB F1 R1 WRDQ6 SW CFG Register */
  __IOM uint32_t  DB_F1_R1_WRDQ7_SW_CFG;                    /*!< Offset: 0x590 RW DB F1 R1 WRDQ7 SW CFG Register */
  __IOM uint32_t  DB_F1_R1_WRDQ8_SW_CFG;                    /*!< Offset: 0x594 RW DB F1 R1 WRDQ8 SW CFG Register */
  __IOM uint32_t  DB_F1_R1_RDDQS_SW_CFG;                    /*!< Offset: 0x598 RW DB F1 R1 RDDQS SW CFG Register */
  __IOM uint32_t  DB_F1_R1_RDDQS_DQ0_SW_CFG;                /*!< Offset: 0x59c RW DB F1 R1 RDDQS DQ0 SW CFG Register */
  __IOM uint32_t  DB_F1_R1_RDDQS_DQ1_SW_CFG;                /*!< Offset: 0x5a0 RW DB F1 R1 RDDQS DQ1 SW CFG Register */
  __IOM uint32_t  DB_F1_R1_RDDQS_DQ2_SW_CFG;                /*!< Offset: 0x5a4 RW DB F1 R1 RDDQS DQ2 SW CFG Register */
  __IOM uint32_t  DB_F1_R1_RDDQS_DQ3_SW_CFG;                /*!< Offset: 0x5a8 RW DB F1 R1 RDDQS DQ3 SW CFG Register */
  __IOM uint32_t  DB_F1_R1_RDDQS_DQ4_SW_CFG;                /*!< Offset: 0x5ac RW DB F1 R1 RDDQS DQ4 SW CFG Register */
  __IOM uint32_t  DB_F1_R1_RDDQS_DQ5_SW_CFG;                /*!< Offset: 0x5b0 RW DB F1 R1 RDDQS DQ5 SW CFG Register */
  __IOM uint32_t  DB_F1_R1_RDDQS_DQ6_SW_CFG;                /*!< Offset: 0x5b4 RW DB F1 R1 RDDQS DQ6 SW CFG Register */
  __IOM uint32_t  DB_F1_R1_RDDQS_DQ7_SW_CFG;                /*!< Offset: 0x5b8 RW DB F1 R1 RDDQS DQ7 SW CFG Register */
  __IOM uint32_t  DB_F1_R1_RDDQS_DQ8_SW_CFG;                /*!< Offset: 0x5bc RW DB F1 R1 RDDQS DQ8 SW CFG Register */
  __IOM uint32_t  DB_F1_R1_RDDQS_GT_SW_CFG;                 /*!< Offset: 0x5c0 RW DB F1 R1 RDDQS GT SW CFG Register */
  __IM  uint32_t  RESERVECD369[783];                        /*!< Offset: 0x5c4 RO RESERVECD369[783] Register */
  __IOM uint32_t  DB_BOOT_TMG;                              /*!< Offset: 0x1200 RW DB BOOT TMG Register */
  __IOM uint32_t  DB_BOOT_TMG1;                             /*!< Offset: 0x1204 RW DB BOOT TMG1 Register */
  __IOM uint32_t  DB_BOOT_VREF_CFG;                         /*!< Offset: 0x1208 RW DB BOOT VREF CFG Register */
  __IM  uint32_t  RESERVECD1155[1];                         /*!< Offset: 0x120c RO RESERVECD1155[1] Register */
  __IOM uint32_t  DB_BOOT_WRDQS_CFG;                        /*!< Offset: 0x1210 RW DB BOOT WRDQS CFG Register */
  __IOM uint32_t  DB_BOOT_RDDQS_GT_CFG;                     /*!< Offset: 0x1214 RW DB BOOT RDDQS GT CFG Register */
  __IOM uint32_t  DB_BOOT_RDDQ_CFG;                         /*!< Offset: 0x1218 RW DB BOOT RDDQ CFG Register */
  __IOM uint32_t  DB_BOOT_WRDQ_CFG;                         /*!< Offset: 0x121c RW DB BOOT WRDQ CFG Register */

}DDR_PHY_DBYTE_TypeDef;

/**
  * \brief  xkan Register Structure definition
  */
typedef struct {
  __IOM uint32_t  RELEASE;                                  /*!< Offset: 0x0 RW RELEASE Register */
  __IOM uint32_t  CFG_MCR;                                  /*!< Offset: 0x4 RW CFG MCR Register */
  __IOM uint32_t  CFG_TEST;                                 /*!< Offset: 0x8 RW CFG TEST Register */
  __IOM uint32_t  CFG_PSR;                                  /*!< Offset: 0xc RW CFG PSR Register */
  __IOM uint32_t  CFG_MSR;                                  /*!< Offset: 0x10 RW CFG MSR Register */
  __IOM uint32_t  CFG_GLOBAL_FILTER;                        /*!< Offset: 0x14 RW CFG GLOBAL FILTER Register */
  __IOM uint32_t  CFG_ST_FILTER;                            /*!< Offset: 0x18 RW CFG ST FILTER Register */
  __IOM uint32_t  CFG_EX_FILTER;                            /*!< Offset: 0x1c RW CFG EX FILTER Register */
  __IOM uint32_t  CFG_STIDM;                                /*!< Offset: 0x20 RW CFG STIDM Register */
  __IOM uint32_t  CFG_EXIDM;                                /*!< Offset: 0x24 RW CFG EXIDM Register */
  __IOM uint32_t  CFG_NBTR;                                 /*!< Offset: 0x28 RW CFG NBTR Register */
  __IOM uint32_t  CFG_DBTR;                                 /*!< Offset: 0x2c RW CFG DBTR Register */
  __IOM uint32_t  CFG_ISO_MODE;                             /*!< Offset: 0x30 RW CFG ISO MODE Register */
  __IM  uint32_t  RESERVECD13[3];                           /*!< Offset: 0x34 RO RESERVECD13[3] Register */
  __IOM uint32_t  CFG_RXDATL_RSP;                           /*!< Offset: 0x40 RW CFG RXDATL RSP Register */
  __IOM uint32_t  CFG_RXDATH_RSP;                           /*!< Offset: 0x44 RW CFG RXDATH RSP Register */
  __IOM uint32_t  CFG_RXFIFO0;                              /*!< Offset: 0x48 RW CFG RXFIFO0 Register */
  __IOM uint32_t  CFG_RXFIFO0_STATUS;                       /*!< Offset: 0x4c RW CFG RXFIFO0 STATUS Register */
  __IOM uint32_t  CFG_RXFIFO0_ACK;                          /*!< Offset: 0x50 RW CFG RXFIFO0 ACK Register */
  __IOM uint32_t  CFG_RXBUF;                                /*!< Offset: 0x54 RW CFG RXBUF Register */
  __IOM uint32_t  CFG_RXFIFO1;                              /*!< Offset: 0x58 RW CFG RXFIFO1 Register */
  __IOM uint32_t  CFG_RXFIFO1_STATUS;                       /*!< Offset: 0x5c RW CFG RXFIFO1 STATUS Register */
  __IOM uint32_t  CFG_RXFIFO1_ACK;                          /*!< Offset: 0x60 RW CFG RXFIFO1 ACK Register */
  __IOM uint32_t  CFG_RX_DSIZE;                             /*!< Offset: 0x64 RW CFG RX DSIZE Register */
  __IM  uint32_t  RESERVECD26[2];                           /*!< Offset: 0x68 RO RESERVECD26[2] Register */
  __IOM uint32_t  CFG_TXBUF;                                /*!< Offset: 0x70 RW CFG TXBUF Register */
  __IOM uint32_t  CFG_TXFIFO_STATUS;                        /*!< Offset: 0x74 RW CFG TXFIFO STATUS Register */
  __IOM uint32_t  CFG_TX_DSIZE;                             /*!< Offset: 0x78 RW CFG TX DSIZE Register */
  __IOM uint32_t  CFG_TXBAR;                                /*!< Offset: 0x7c RW CFG TXBAR Register */
  __IOM uint32_t  CFG_TXABORT_REQ;                          /*!< Offset: 0x80 RW CFG TXABORT REQ Register */
  __IOM uint32_t  CFG_TXABORT_FINISH;                       /*!< Offset: 0x84 RW CFG TXABORT FINISH Register */
  __IOM uint32_t  CFG_TXREQ_PENDING;                        /*!< Offset: 0x88 RW CFG TXREQ PENDING Register */
  __IOM uint32_t  CFG_TXB_TRANS;                            /*!< Offset: 0x8c RW CFG TXB TRANS Register */
  __IOM uint32_t  CFG_TIME_STAMP;                           /*!< Offset: 0x90 RW CFG TIME STAMP Register */
  __IOM uint32_t  CFG_TIME_DIV;                             /*!< Offset: 0x94 RW CFG TIME DIV Register */
  __IOM uint32_t  CFG_TRANS_DELAY_COMP;                     /*!< Offset: 0x98 RW CFG TRANS DELAY COMP Register */
  __IOM uint32_t  CFG_ESR;                                  /*!< Offset: 0x9c RW CFG ESR Register */
  __IOM uint32_t  CFG_TRANS_ERR;                            /*!< Offset: 0xa0 RW CFG TRANS ERR Register */
  __IM  uint32_t  RESERVECD41[4];                           /*!< Offset: 0xa4 RO RESERVECD41[4] Register */
  __IOM uint32_t  CFG_INT_EN;                               /*!< Offset: 0xb4 RW CFG INT EN Register */
  __IOM uint32_t  CFG_INT_STATUS;                           /*!< Offset: 0xb8 RW CFG INT STATUS Register */
}XKAN_TypeDef;

/**
  * @brief JPEG Codec Register Structure definition
  */
typedef struct
{
    __IOM uint32_t CFG0;            /*!< JPEG Codec Control Register (JPEG_CFG0),          Address offset: 00h       */
    __IOM uint32_t CFG1;            /*!< JPEG Codec Control Register (JPEG_CFG1),          Address offset: 04h       */
    __IOM uint32_t CFG2;            /*!< JPEG Codec Control Register (JPEG_CFG2),          Address offset: 08h       */
    __IOM uint32_t CFG3;            /*!< JPEG Codec Control Register (JPEG_CFG3),          Address offset: 0Ch       */
    __IO  uint32_t Reserved0[4];    /*!< Reserved                                          Address offset: 10h-1ch   */
    __IOM uint32_t CFG4;            /*!< JPEG Codec Control Register (JPEG_CFG4),          Address offset: 20h       */
    __IOM uint32_t CFG5;            /*!< JPEG Codec Control Register (JPEG_CFG5),          Address offset: 24h       */
    __IOM uint32_t CFG6;            /*!< JPEG Codec Control Register (JPEG_CFG6),          Address offset: 28h       */
    __IOM uint32_t CFG7;            /*!< JPEG Codec Control Register (JPEG_CFG7),          Address offset: 2Ch       */
    __IOM uint32_t CR;              /*!< JPEG Control Register (JPEG_CR),                  Address offset: 30h       */
    __IOM uint32_t SR;              /*!< JPEG Status Register (JPEG_SR),                   Address offset: 34h       */
    __IOM uint32_t CFR;             /*!< JPEG Clear Flag Register (JPEG_CFR),              Address offset: 38h       */
    __IO  uint32_t Reserved1[1];    /* Reserved                                            Address offset: 3Ch       */
    __IOM uint32_t DIR;             /*!< JPEG Data Input Register (JPEG_DIR),              Address offset: 40h       */

    __IO  uint32_t Reserved2[3];    /* Reserved                                            Address offset: 48h-4Ch   */
    __IOM uint32_t QMEM0[16];       /*!< JPEG quantization tables 0,                       Address offset: 50h-8Ch   */
    __IOM uint32_t QMEM1[16];       /*!< JPEG quantization tables 1,                       Address offset: 90h-CCh   */
    __IOM uint32_t QMEM2[16];       /*!< JPEG quantization tables 2,                       Address offset: D0h-10Ch  */
    __IOM uint32_t QMEM3[16];       /*!< JPEG quantization tables 3,                       Address offset: 110h-14Ch */
    __IOM uint32_t HUFFMIN[16];     /*!< JPEG HuffMin tables,                              Address offset: 150h-18Ch */
    __IOM uint32_t HUFFBASE[32];    /*!< JPEG HuffSymb tables,                             Address offset: 190h-20Ch */
    __IOM uint32_t HUFFSYMB[84];    /*!< JPEG HUFFSYMB tables,                             Address offset: 210h-35Ch */
    __IOM uint32_t DHTMEM[103];     /*!< JPEG DHTMem tables,                               Address offset: 360h-4F8h */
    __IO  uint32_t Reserved3[1];    /* Reserved                                            Address offset: 4FCh      */
    __IOM uint32_t HUFFENC_AC0[88]; /*!< JPEG encodor, AC Huffman table 0,                 Address offset: 500h-65Ch */
    __IOM uint32_t HUFFENC_AC1[88]; /*!< JPEG encodor, AC Huffman table 1,                 Address offset: 660h-7BCh */
    __IOM uint32_t HUFFENC_DC0[8];  /*!< JPEG encodor, DC Huffman table 0,                 Address offset: 7C0h-7DCh */
    __IOM uint32_t HUFFENC_DC1[8];  /*!< JPEG encodor, DC Huffman table 1,                 Address offset: 7E0h-7FCh */
    __IOM uint32_t HUFFMAX[16];     /*!< JPEG HuffMax tables,                              Address offset: 800h-83Ch */
    __IO uint32_t  Reserved4[234];  /* Reserved                                            Address offset: 840H-BE4Ch*/
    __IOM uint32_t MODE;            /* !< JPEG transfer mode,                              Address offset: BE8h      */
    __IOM uint32_t IN_CFG_L;        /* !< JPEG input start address in active trans mode,   Address offset: BECh      */
    __IOM uint32_t IN_CFG_H;        /* !< JPEG input start address in active trans mode,   Address offset: BF0h      */
    __IOM uint32_t Reserved5[7];    /* !< Reserved                                         Address offset: C10h-C30h */
    __IOM uint32_t OUT_CFG_L;       /* !< JPEG input start address in active trans mode,   Address offset: C10h      */
    __IOM uint32_t OUT_CFG_H;       /* !< JPEG input start address in active trans mode,   Address offset: C14h      */
} JPEG_TypeDef;

/**
  * \brief  mdios Register Structure definition
  */
typedef struct {
  __IOM uint32_t  CR;                                       /*!< Offset: 0x0 RW CR Register */
  __IOM uint32_t  WRFR;                                     /*!< Offset: 0x4 RW WRFR Register */
  __IOM uint32_t  CWRFR;                                    /*!< Offset: 0x8 RW CWRFR Register */
  __IOM uint32_t  RDFR;                                     /*!< Offset: 0xc RW RDFR Register */
  __IOM uint32_t  CRDFR;                                    /*!< Offset: 0x10 RW CRDFR Register */
  __IOM uint32_t  SR;                                       /*!< Offset: 0x14 RW SR Register */
  __IOM uint32_t  CLRFR;                                    /*!< Offset: 0x18 RW CLRFR Register */
  __IM  uint32_t  RESERVECD7[57];                           /*!< Offset: 0x1c RO RESERVECD7[57] Register */
  __IOM uint32_t  DINR[32];                                 /*!< Offset: 0x100-0x17c RW DINR 0-31 Register */
  __IOM uint32_t  DOUTR[32];                                /*!< Offset: 0x180-0x1fc RW DOUTR 0-31 Register */
  __IM  uint32_t  RESERVECD128[124];                        /*!< Offset: 0x200 RO RESERVECD128[124] Register */
  __IOM uint32_t  HWCFGR;                                   /*!< Offset: 0x3f0 RW HWCFGR Register */
  __IOM uint32_t  VERR;                                     /*!< Offset: 0x3f4 RW VERR Register */
  __IOM uint32_t  IPIDR;                                    /*!< Offset: 0x3f8 RW IPIDR Register */
  __IOM uint32_t  SIDR;                                     /*!< Offset: 0x3fc RW SIDR Register */
}MDIOS_TypeDef;

/**
  * \brief  cec Register Structure definition
  */
typedef struct {
  __IOM uint32_t  IP_VER;                                   /*!< Offset: 0x0 RW IP VER Register */
  __IOM uint32_t  GIT_VER;                                  /*!< Offset: 0x4 RW GIT VER Register */
  __IOM uint32_t  CEC_CR;                                   /*!< Offset: 0x8 RW CEC CR Register */
  __IOM uint32_t  CEC_CFGR;                                 /*!< Offset: 0xc RW CEC CFGR Register */
  __IOM uint32_t  CEC_TXDR;                                 /*!< Offset: 0x10 RW CEC TXDR Register */
  __IOM uint32_t  CEC_RXDR;                                 /*!< Offset: 0x14 RW CEC RXDR Register */
  __IOM uint32_t  CEC_ISR;                                  /*!< Offset: 0x18 RW CEC ISR Register */
  __IOM uint32_t  CEC_IER;                                  /*!< Offset: 0x1c RW CEC IER Register */
}CEC_TypeDef;

/**
  * \brief  ctc Register Structure definition
  */
typedef struct {
  __IOM uint32_t  RELEASE;                                  /*!< Offset: 0x0 RW RELEASE Register */
  __IOM uint32_t  CFG;                                      /*!< Offset: 0x4 RW CFG Register */
  __IOM uint32_t  INIT;                                     /*!< Offset: 0x8 RW INIT Register */
  __IOM uint32_t  CNT;                                      /*!< Offset: 0xc RW CNT Register */
}CTC_TypeDef;

/**
  * \brief  swpmi Register Structure definition
  */
typedef struct {
  __IOM uint32_t  IP_VER;                                   /*!< Offset: 0x0 RW IP VER Register */
  __IOM uint32_t  GIT_VER;                                  /*!< Offset: 0x4 RW GIT VER Register */
  __IOM uint32_t  SWPMI_CR;                                 /*!< Offset: 0x8 RW SWPMI CR Register */
  __IOM uint32_t  SWPMI_BRR;                                /*!< Offset: 0xc RW SWPMI BRR Register */
  __IOM uint32_t  SWPMI_ISR;                                /*!< Offset: 0x10 RW SWPMI ISR Register */
  __IOM uint32_t  SWPMI_IER;                                /*!< Offset: 0x14 RW SWPMI IER Register */
  __IOM uint32_t  SWPMI_RFL;                                /*!< Offset: 0x18 RW SWPMI RFL Register */
  __IOM uint32_t  SWPMI_TDR;                                /*!< Offset: 0x1c RW SWPMI TDR Register */
  __IOM uint32_t  SWPMI_RDR;                                /*!< Offset: 0x20 RW SWPMI RDR Register */
  __IOM uint32_t  SWPMI_OR;                                 /*!< Offset: 0x24 RW SWPMI OR Register */
}SWPMI_TypeDef;

/**
  * \brief  capc Register Structure definition
  */
typedef struct {
  __IOM uint32_t  CH0_ABS_CNT0;                             /*!< Offset: 0x0 RW CH0 ABS CNT0 Register */
  __IOM uint32_t  CH0_ABS_CNT1;                             /*!< Offset: 0x4 RW CH0 ABS CNT1 Register */
  __IOM uint32_t  CH0_ABS_CNT2;                             /*!< Offset: 0x8 RW CH0 ABS CNT2 Register */
  __IOM uint32_t  CH0_ABS_CNT3;                             /*!< Offset: 0xc RW CH0 ABS CNT3 Register */
  __IOM uint32_t  CH0_REL_CNT0;                             /*!< Offset: 0x10 RW CH0 REL CNT0 Register */
  __IOM uint32_t  CH0_REL_CNT1;                             /*!< Offset: 0x14 RW CH0 REL CNT1 Register */
  __IOM uint32_t  CH0_REL_CNT2;                             /*!< Offset: 0x18 RW CH0 REL CNT2 Register */
  __IOM uint32_t  CH0_REL_CNT3;                             /*!< Offset: 0x1c RW CH0 REL CNT3 Register */
  __IOM uint32_t  CH0_ABS_DCNT0;                            /*!< Offset: 0x20 RW CH0 ABS DCNT0 Register */
  __IOM uint32_t  CH0_ABS_DCNT1;                            /*!< Offset: 0x24 RW CH0 ABS DCNT1 Register */
  __IOM uint32_t  CH0_ABS_DCNT2;                            /*!< Offset: 0x28 RW CH0 ABS DCNT2 Register */
  __IOM uint32_t  CH0_ABS_DCNT3;                            /*!< Offset: 0x2c RW CH0 ABS DCNT3 Register */
  __IOM uint32_t  CH0_ISR;                                  /*!< Offset: 0x30 RW CH0 ISR Register */
  __IOM uint32_t  CH0_ICR;                                  /*!< Offset: 0x34 RW CH0 ICR Register */
  __IOM uint32_t  CH0_IE;                                   /*!< Offset: 0x38 RW CH0 IE Register */
  __IOM uint32_t  CH0_SMP_CFG;                              /*!< Offset: 0x3c RW CH0 SMP CFG Register */
  __IOM uint32_t  CH1_ABS_CNT0;                             /*!< Offset: 0x40 RW CH1 ABS CNT0 Register */
  __IOM uint32_t  CH1_ABS_CNT1;                             /*!< Offset: 0x44 RW CH1 ABS CNT1 Register */
  __IOM uint32_t  CH1_ABS_CNT2;                             /*!< Offset: 0x48 RW CH1 ABS CNT2 Register */
  __IOM uint32_t  CH1_ABS_CNT3;                             /*!< Offset: 0x4c RW CH1 ABS CNT3 Register */
  __IOM uint32_t  CH1_REL_CNT0;                             /*!< Offset: 0x50 RW CH1 REL CNT0 Register */
  __IOM uint32_t  CH1_REL_CNT1;                             /*!< Offset: 0x54 RW CH1 REL CNT1 Register */
  __IOM uint32_t  CH1_REL_CNT2;                             /*!< Offset: 0x58 RW CH1 REL CNT2 Register */
  __IOM uint32_t  CH1_REL_CNT3;                             /*!< Offset: 0x5c RW CH1 REL CNT3 Register */
  __IOM uint32_t  CH1_ABS_DCNT0;                            /*!< Offset: 0x60 RW CH1 ABS DCNT0 Register */
  __IOM uint32_t  CH1_ABS_DCNT1;                            /*!< Offset: 0x64 RW CH1 ABS DCNT1 Register */
  __IOM uint32_t  CH1_ABS_DCNT2;                            /*!< Offset: 0x68 RW CH1 ABS DCNT2 Register */
  __IOM uint32_t  CH1_ABS_DCNT3;                            /*!< Offset: 0x6c RW CH1 ABS DCNT3 Register */
  __IOM uint32_t  CH1_ISR;                                  /*!< Offset: 0x70 RW CH1 ISR Register */
  __IOM uint32_t  CH1_ICR;                                  /*!< Offset: 0x74 RW CH1 ICR Register */
  __IOM uint32_t  CH1_IE;                                   /*!< Offset: 0x78 RW CH1 IE Register */
  __IOM uint32_t  CH1_SMP_CFG;                              /*!< Offset: 0x7c RW CH1 SMP CFG Register */
  __IOM uint32_t  CH2_ABS_CNT0;                             /*!< Offset: 0x80 RW CH2 ABS CNT0 Register */
  __IOM uint32_t  CH2_ABS_CNT1;                             /*!< Offset: 0x84 RW CH2 ABS CNT1 Register */
  __IOM uint32_t  CH2_ABS_CNT2;                             /*!< Offset: 0x88 RW CH2 ABS CNT2 Register */
  __IOM uint32_t  CH2_ABS_CNT3;                             /*!< Offset: 0x8c RW CH2 ABS CNT3 Register */
  __IOM uint32_t  CH2_REL_CNT0;                             /*!< Offset: 0x90 RW CH2 REL CNT0 Register */
  __IOM uint32_t  CH2_REL_CNT1;                             /*!< Offset: 0x94 RW CH2 REL CNT1 Register */
  __IOM uint32_t  CH2_REL_CNT2;                             /*!< Offset: 0x98 RW CH2 REL CNT2 Register */
  __IOM uint32_t  CH2_REL_CNT3;                             /*!< Offset: 0x9c RW CH2 REL CNT3 Register */
  __IOM uint32_t  CH2_ABS_DCNT0;                            /*!< Offset: 0xa0 RW CH2 ABS DCNT0 Register */
  __IOM uint32_t  CH2_ABS_DCNT1;                            /*!< Offset: 0xa4 RW CH2 ABS DCNT1 Register */
  __IOM uint32_t  CH2_ABS_DCNT2;                            /*!< Offset: 0xa8 RW CH2 ABS DCNT2 Register */
  __IOM uint32_t  CH2_ABS_DCNT3;                            /*!< Offset: 0xac RW CH2 ABS DCNT3 Register */
  __IOM uint32_t  CH2_ISR;                                  /*!< Offset: 0xb0 RW CH2 ISR Register */
  __IOM uint32_t  CH2_ICR;                                  /*!< Offset: 0xb4 RW CH2 ICR Register */
  __IOM uint32_t  CH2_IE;                                   /*!< Offset: 0xb8 RW CH2 IE Register */
  __IOM uint32_t  CH2_SMP_CFG;                              /*!< Offset: 0xbc RW CH2 SMP CFG Register */
  __IOM uint32_t  CH3_ABS_CNT0;                             /*!< Offset: 0xc0 RW CH3 ABS CNT0 Register */
  __IOM uint32_t  CH3_ABS_CNT1;                             /*!< Offset: 0xc4 RW CH3 ABS CNT1 Register */
  __IOM uint32_t  CH3_ABS_CNT2;                             /*!< Offset: 0xc8 RW CH3 ABS CNT2 Register */
  __IOM uint32_t  CH3_ABS_CNT3;                             /*!< Offset: 0xcc RW CH3 ABS CNT3 Register */
  __IOM uint32_t  CH3_REL_CNT0;                             /*!< Offset: 0xd0 RW CH3 REL CNT0 Register */
  __IOM uint32_t  CH3_REL_CNT1;                             /*!< Offset: 0xd4 RW CH3 REL CNT1 Register */
  __IOM uint32_t  CH3_REL_CNT2;                             /*!< Offset: 0xd8 RW CH3 REL CNT2 Register */
  __IOM uint32_t  CH3_REL_CNT3;                             /*!< Offset: 0xdc RW CH3 REL CNT3 Register */
  __IOM uint32_t  CH3_ABS_DCNT0;                            /*!< Offset: 0xe0 RW CH3 ABS DCNT0 Register */
  __IOM uint32_t  CH3_ABS_DCNT1;                            /*!< Offset: 0xe4 RW CH3 ABS DCNT1 Register */
  __IOM uint32_t  CH3_ABS_DCNT2;                            /*!< Offset: 0xe8 RW CH3 ABS DCNT2 Register */
  __IOM uint32_t  CH3_ABS_DCNT3;                            /*!< Offset: 0xec RW CH3 ABS DCNT3 Register */
  __IOM uint32_t  CH3_ISR;                                  /*!< Offset: 0xf0 RW CH3 ISR Register */
  __IOM uint32_t  CH3_ICR;                                  /*!< Offset: 0xf4 RW CH3 ICR Register */
  __IOM uint32_t  CH3_IE;                                   /*!< Offset: 0xf8 RW CH3 IE Register */
  __IOM uint32_t  CH3_SMP_CFG;                              /*!< Offset: 0xfc RW CH3 SMP CFG Register */
  __IOM uint32_t  CH4_ABS_CNT0;                             /*!< Offset: 0x100 RW CH4 ABS CNT0 Register */
  __IOM uint32_t  CH4_ABS_CNT1;                             /*!< Offset: 0x104 RW CH4 ABS CNT1 Register */
  __IOM uint32_t  CH4_ABS_CNT2;                             /*!< Offset: 0x108 RW CH4 ABS CNT2 Register */
  __IOM uint32_t  CH4_ABS_CNT3;                             /*!< Offset: 0x10c RW CH4 ABS CNT3 Register */
  __IOM uint32_t  CH4_REL_CNT0;                             /*!< Offset: 0x110 RW CH4 REL CNT0 Register */
  __IOM uint32_t  CH4_REL_CNT1;                             /*!< Offset: 0x114 RW CH4 REL CNT1 Register */
  __IOM uint32_t  CH4_REL_CNT2;                             /*!< Offset: 0x118 RW CH4 REL CNT2 Register */
  __IOM uint32_t  CH4_REL_CNT3;                             /*!< Offset: 0x11c RW CH4 REL CNT3 Register */
  __IOM uint32_t  CH4_ABS_DCNT0;                            /*!< Offset: 0x120 RW CH4 ABS DCNT0 Register */
  __IOM uint32_t  CH4_ABS_DCNT1;                            /*!< Offset: 0x124 RW CH4 ABS DCNT1 Register */
  __IOM uint32_t  CH4_ABS_DCNT2;                            /*!< Offset: 0x128 RW CH4 ABS DCNT2 Register */
  __IOM uint32_t  CH4_ABS_DCNT3;                            /*!< Offset: 0x12c RW CH4 ABS DCNT3 Register */
  __IOM uint32_t  CH4_ISR;                                  /*!< Offset: 0x130 RW CH4 ISR Register */
  __IOM uint32_t  CH4_ICR;                                  /*!< Offset: 0x134 RW CH4 ICR Register */
  __IOM uint32_t  CH4_IE;                                   /*!< Offset: 0x138 RW CH4 IE Register */
  __IOM uint32_t  CH4_SMP_CFG;                              /*!< Offset: 0x13c RW CH4 SMP CFG Register */
  __IOM uint32_t  CH5_ABS_CNT0;                             /*!< Offset: 0x140 RW CH5 ABS CNT0 Register */
  __IOM uint32_t  CH5_ABS_CNT1;                             /*!< Offset: 0x144 RW CH5 ABS CNT1 Register */
  __IOM uint32_t  CH5_ABS_CNT2;                             /*!< Offset: 0x148 RW CH5 ABS CNT2 Register */
  __IOM uint32_t  CH5_ABS_CNT3;                             /*!< Offset: 0x14c RW CH5 ABS CNT3 Register */
  __IOM uint32_t  CH5_REL_CNT0;                             /*!< Offset: 0x150 RW CH5 REL CNT0 Register */
  __IOM uint32_t  CH5_REL_CNT1;                             /*!< Offset: 0x154 RW CH5 REL CNT1 Register */
  __IOM uint32_t  CH5_REL_CNT2;                             /*!< Offset: 0x158 RW CH5 REL CNT2 Register */
  __IOM uint32_t  CH5_REL_CNT3;                             /*!< Offset: 0x15c RW CH5 REL CNT3 Register */
  __IOM uint32_t  CH5_ABS_DCNT0;                            /*!< Offset: 0x160 RW CH5 ABS DCNT0 Register */
  __IOM uint32_t  CH5_ABS_DCNT1;                            /*!< Offset: 0x164 RW CH5 ABS DCNT1 Register */
  __IOM uint32_t  CH5_ABS_DCNT2;                            /*!< Offset: 0x168 RW CH5 ABS DCNT2 Register */
  __IOM uint32_t  CH5_ABS_DCNT3;                            /*!< Offset: 0x16c RW CH5 ABS DCNT3 Register */
  __IOM uint32_t  CH5_ISR;                                  /*!< Offset: 0x170 RW CH5 ISR Register */
  __IOM uint32_t  CH5_ICR;                                  /*!< Offset: 0x174 RW CH5 ICR Register */
  __IOM uint32_t  CH5_IE;                                   /*!< Offset: 0x178 RW CH5 IE Register */
  __IOM uint32_t  CH5_SMP_CFG;                              /*!< Offset: 0x17c RW CH5 SMP CFG Register */
  __IOM uint32_t  CH6_ABS_CNT0;                             /*!< Offset: 0x180 RW CH6 ABS CNT0 Register */
  __IOM uint32_t  CH6_ABS_CNT1;                             /*!< Offset: 0x184 RW CH6 ABS CNT1 Register */
  __IOM uint32_t  CH6_ABS_CNT2;                             /*!< Offset: 0x188 RW CH6 ABS CNT2 Register */
  __IOM uint32_t  CH6_ABS_CNT3;                             /*!< Offset: 0x18c RW CH6 ABS CNT3 Register */
  __IOM uint32_t  CH6_REL_CNT0;                             /*!< Offset: 0x190 RW CH6 REL CNT0 Register */
  __IOM uint32_t  CH6_REL_CNT1;                             /*!< Offset: 0x194 RW CH6 REL CNT1 Register */
  __IOM uint32_t  CH6_REL_CNT2;                             /*!< Offset: 0x198 RW CH6 REL CNT2 Register */
  __IOM uint32_t  CH6_REL_CNT3;                             /*!< Offset: 0x19c RW CH6 REL CNT3 Register */
  __IOM uint32_t  CH6_ABS_DCNT0;                            /*!< Offset: 0x1a0 RW CH6 ABS DCNT0 Register */
  __IOM uint32_t  CH6_ABS_DCNT1;                            /*!< Offset: 0x1a4 RW CH6 ABS DCNT1 Register */
  __IOM uint32_t  CH6_ABS_DCNT2;                            /*!< Offset: 0x1a8 RW CH6 ABS DCNT2 Register */
  __IOM uint32_t  CH6_ABS_DCNT3;                            /*!< Offset: 0x1ac RW CH6 ABS DCNT3 Register */
  __IOM uint32_t  CH6_ISR;                                  /*!< Offset: 0x1b0 RW CH6 ISR Register */
  __IOM uint32_t  CH6_ICR;                                  /*!< Offset: 0x1b4 RW CH6 ICR Register */
  __IOM uint32_t  CH6_IE;                                   /*!< Offset: 0x1b8 RW CH6 IE Register */
  __IOM uint32_t  CH6_SMP_CFG;                              /*!< Offset: 0x1bc RW CH6 SMP CFG Register */
  __IOM uint32_t  CH7_ABS_CNT0;                             /*!< Offset: 0x1c0 RW CH7 ABS CNT0 Register */
  __IOM uint32_t  CH7_ABS_CNT1;                             /*!< Offset: 0x1c4 RW CH7 ABS CNT1 Register */
  __IOM uint32_t  CH7_ABS_CNT2;                             /*!< Offset: 0x1c8 RW CH7 ABS CNT2 Register */
  __IOM uint32_t  CH7_ABS_CNT3;                             /*!< Offset: 0x1cc RW CH7 ABS CNT3 Register */
  __IOM uint32_t  CH7_REL_CNT0;                             /*!< Offset: 0x1d0 RW CH7 REL CNT0 Register */
  __IOM uint32_t  CH7_REL_CNT1;                             /*!< Offset: 0x1d4 RW CH7 REL CNT1 Register */
  __IOM uint32_t  CH7_REL_CNT2;                             /*!< Offset: 0x1d8 RW CH7 REL CNT2 Register */
  __IOM uint32_t  CH7_REL_CNT3;                             /*!< Offset: 0x1dc RW CH7 REL CNT3 Register */
  __IOM uint32_t  CH7_ABS_DCNT0;                            /*!< Offset: 0x1e0 RW CH7 ABS DCNT0 Register */
  __IOM uint32_t  CH7_ABS_DCNT1;                            /*!< Offset: 0x1e4 RW CH7 ABS DCNT1 Register */
  __IOM uint32_t  CH7_ABS_DCNT2;                            /*!< Offset: 0x1e8 RW CH7 ABS DCNT2 Register */
  __IOM uint32_t  CH7_ABS_DCNT3;                            /*!< Offset: 0x1ec RW CH7 ABS DCNT3 Register */
  __IOM uint32_t  CH7_ISR;                                  /*!< Offset: 0x1f0 RW CH7 ISR Register */
  __IOM uint32_t  CH7_ICR;                                  /*!< Offset: 0x1f4 RW CH7 ICR Register */
  __IOM uint32_t  CH7_IE;                                   /*!< Offset: 0x1f8 RW CH7 IE Register */
  __IOM uint32_t  CH7_SMP_CFG;                              /*!< Offset: 0x1fc RW CH7 SMP CFG Register */
  __IOM uint32_t  CFG;                                      /*!< Offset: 0x200 RW CFG Register */
  __IM  uint32_t  RESERVECD129[63];                         /*!< Offset: 0x204 RO RESERVECD129[63] Register */
  __IOM uint32_t  CH0_FLT_CFG;                              /*!< Offset: 0x300 RW CH0 FLT CFG Register */
  __IOM uint32_t  CH1_FLT_CFG;                              /*!< Offset: 0x304 RW CH1 FLT CFG Register */
  __IOM uint32_t  CH2_FLT_CFG;                              /*!< Offset: 0x308 RW CH2 FLT CFG Register */
  __IOM uint32_t  CH3_FLT_CFG;                              /*!< Offset: 0x30c RW CH3 FLT CFG Register */
  __IOM uint32_t  CH4_FLT_CFG;                              /*!< Offset: 0x310 RW CH4 FLT CFG Register */
  __IOM uint32_t  CH5_FLT_CFG;                              /*!< Offset: 0x314 RW CH5 FLT CFG Register */
  __IOM uint32_t  CH6_FLT_CFG;                              /*!< Offset: 0x318 RW CH6 FLT CFG Register */
  __IOM uint32_t  CH7_FLT_CFG;                              /*!< Offset: 0x31c RW CH7 FLT CFG Register */
  __IM  uint32_t  RESERVECD200[40];                         /*!< Offset: 0x320 RO RESERVECD200[40] Register */
  __IOM uint32_t  VER;                                      /*!< Offset: 0x3c0 RW VER Register */
}CAPC_TypeDef;

/* =========================================  End of section using anonymous unions  ========================================= */
#if defined (__GNUC__)
  /* anonymous unions are enabled by default */
#else
  #warning Not supported compiler type
#endif

/* =========================================================================================================================== */
/* ================                          Device Specific Peripheral Address Map                           ================ */
/* =========================================================================================================================== */

/* ToDo: add here your device peripherals base addresses
         following is an example for timer */
/** @addtogroup Device_Peripheral_peripheralAddr
  * @{
  */
/* Peripheral and SRAM base address */
#define QSPI_FLASH_BASE                           (0xfb0000000ULL)     /*!< (FLASH     ) Base Address */
#define ONCHIP_ILM_BASE                       (0xf98100000ULL)          /*!< (ILM       ) Base Address */
#define ONCHIP_ILM_SIZE                       (0x8000)
#define ONCHIP_DLM_BASE                       (0xf98108000ULL)          /*!< (DLM       ) Base Address */
#define ONCHIP_DLM_SIZE                       (0x8000)

/* Peripheral memory map */

#define MISC_CTL_BASE                             (0xf9c100000ULL)

#define PID0_CFG_RO_BASE                          (0xf9c290000ULL)

#define PID0_CFG_WO_BASE                          (0xf9c290000ULL)

#define ADC_BASE                                  (0xf9c400000ULL)

#define TSENS_BASE                                (0xf9c402000ULL)

#define DAC_BASE                                  (0xf9c401000ULL)

#define VREF_BASE                                 (0xf9c403000ULL)

#define COMP_BASE                                 (0xf9c404000ULL)

#define OPAMP_BASE                                (0xf9c405000ULL)

#define LDO_1A_BASE                               (0xf9c030000ULL)

#define LSI_BASE                                  (0xf9c040000ULL)

#define PVD_BASE                                  (0xf9c860000ULL)

#define CORE0_SLV_LM_BASE                         (0xf88000000ULL)

#define CLUSTER2_CORE0_SLV_LM_BASE                (0xf98100000ULL)

#define CLUSTER2_CORE1_SLV_LM_BASE                (0xf98110000ULL)

#define CLUSTER2_IOCP0_SLV_BASE                   (0x0ULL)

#define CLUSTER2_IOCP1_SLV_BASE                   (0x0ULL)

#define USART0_BASE                               (0xf9c250000ULL)

#define USART1_BASE                               (0xf9c251000ULL)

#define USART2_BASE                               (0xf9c252000ULL)

#define USART3_BASE                               (0xf9c253000ULL)

#define USART4_BASE                               (0xf9c254000ULL)

#define USART5_BASE                               (0xf9c430000ULL)

#define USART6_BASE                               (0xf9c431000ULL)

#define USART7_BASE                               (0xf9c432000ULL)

#define USART8_BASE                               (0xf9c433000ULL)

#define USART9_BASE                               (0xf9c830000ULL)

#define USART10_BASE                              (0xf9c831000ULL)

#define USART11_BASE                              (0xf9cd50000ULL)

#define USART12_BASE                              (0xf9cd51000ULL)

#define I2C0_BASE                                 (0xf9c280000ULL)

#define I2C1_BASE                                 (0xf9c281000ULL)

#define I2C2_BASE                                 (0xf9c460000ULL)

#define I2C3_BASE                                 (0xf9c461000ULL)

#define QSPI_XIP0_FRTDEC_BASE                     (0xf89020000ULL)

#define QSPI_XIP0_FRTDEC_XIP_BASE                 (0xfa0000000ULL)

#define QSPI_XIP2_FRTDEC_BASE                     (0xf89030000ULL)

#define QSPI_XIP2_FRTDEC_XIP_BASE                 (0xfb8000000ULL)

#define QSPI_XIP0_BASE                            (0xf9c200000ULL)

#define QSPI_XIP1_BASE                            (0xf9c201000ULL)

#define QSPI_XIP1_MEM_BASE                        (0xfb0000000ULL)

#define QSPI_XIP1_XIP_BASE                        (0xfb0000000ULL)

#define QSPI_XIP2_BASE                            (0xf9cd90000ULL)

#define QSPI3_BASE                                (0xf9c450000ULL)

#define QSPI4_BASE                                (0xf9c451000ULL)

#define QSPI5_BASE                                (0xf9c850000ULL)

#define QSPI6_BASE                                (0xf9cd70000ULL)

#define XKAN0_BASE                                (0xf9c270000ULL)

#define XKAN0_RAM_BASE                            (0xf9e080000ULL)

#define XKAN0_RAM_SIZE                            (0x2000ULL)
#define XKAN0_RAM_MASK                            (BITS(31,13))

#define XKAN1_BASE                                (0xf9c271000ULL)

#define XKAN1_RAM_BASE                            (0xf9e090000ULL)

#define XKAN1_RAM_SIZE                            (0x2000ULL)
#define XKAN1_RAM_MASK                            (BITS(31,13))

#define XKAN2_BASE                                (0xf9c272000ULL)

#define XKAN2_RAM_BASE                            (0xf9e0a0000ULL)

#define XKAN2_RAM_SIZE                            (0x2000ULL)
#define XKAN2_RAM_MASK                            (BITS(31,13))

#define SAI0_S0_CFG_A_BASE                        (0xf9c230000ULL)

#define SAI0_S0_CFG_B_BASE                        (0xf9c231000ULL)

#define SAI0_S1_CFG_A_BASE                        (0xf9c420000ULL)

#define SAI0_S1_CFG_B_BASE                        (0xf9c421000ULL)

#define SAI0_S2_CFG_A_BASE                        (0xf9c820000ULL)

#define SAI0_S2_CFG_B_BASE                        (0xf9c821000ULL)

#define SAI0_S3_CFG_A_BASE                        (0xf9cd60000ULL)

#define SAI0_S3_CFG_B_BASE                        (0xf9cd61000ULL)

#define ADVANCED_TIMER0_BASE                      (0xf9c260000ULL)

#define ADVANCED_TIMER1_BASE                      (0xf9c261000ULL)

#define ADVANCED_TIMER2_BASE                      (0xf9c262000ULL)

#define ADVANCED_TIMER3_BASE                      (0xf9c440000ULL)

#define ADVANCED_TIMER4_BASE                      (0xf9c441000ULL)

#define ADVANCED_TIMER5_BASE                      (0xf9c840000ULL)

#define ADVANCED_TIMER6_BASE                      (0xf9cd40000ULL)

#define ADVANCED_TIMER7_BASE                      (0xf9cd41000ULL)

#define ADVANCED_TIMER8_BASE                      (0xf9c263000ULL)

#define ADVANCED_TIMER9_BASE                      (0xf9c264000ULL)

#define ADVANCED_TIMER10_BASE                     (0xf9c265000ULL)

#define ADVANCED_TIMER11_BASE                     (0xf9c442000ULL)

#define ADVANCED_TIMER12_BASE                     (0xf9c443000ULL)

#define ADVANCED_TIMER13_BASE                     (0xf9c841000ULL)

#define ADVANCED_TIMER14_BASE                     (0xf9cd42000ULL)

#define ADVANCED_TIMER15_BASE                     (0xf9cd43000ULL)

#define LGPIO0_BASE                               (0xf9c480000ULL)

#define DISP0_BASE                                (0xf9c410000ULL)

#define DISP0_RAM_BASE                            (0xf9e010000ULL)

#define DISP0_RAM_SIZE                            (0x800ULL)
#define DISP0_RAM_MASK                            (BITS(31,11))

#define DCMI0_BASE                                (0xf9c800000ULL)

#define DCMI0_RAM_BASE                            (0xf9e020000ULL)

#define DCMI0_RAM_SIZE                            (0x1000ULL)
#define DCMI0_RAM_MASK                            (BITS(31,12))

#define G2D0_BASE                                 (0xf9cd80000ULL)

#define G2D0_RAM_BASE                             (0xf9e030000ULL)

#define G2D0_RAM_SIZE                             (0x800ULL)
#define G2D0_RAM_MASK                             (BITS(31,11))

#define JPEG0_BASE                                (0xf9c470000ULL)

#define JPEG0_RAM_BASE                            (0xf9e040000ULL)

#define JPEG0_RAM_SIZE                            (0x1000ULL)
#define JPEG0_RAM_MASK                            (BITS(31,12))

#define NACC0_BASE                                (0xf99f02000ULL)

#define NACC0_RAM_BASE                            (0xf9e060000ULL)

#define NACC0_RAM_SIZE                            (0x20000ULL)
#define NACC0_RAM_MASK                            (BITS(31,17))

#define FILTER0_BASE                              (0xf9c8c0000ULL)

#define FLT_MACC0_BASE                            (0xf99f03000ULL)

#define FLT_MACC0_RAM_BASE                        (0xf9e200000ULL)

#define FLT_MACC0_RAM_SIZE                        (0x4000ULL)
#define FLT_MACC0_RAM_MASK                        (BITS(31,14))

#define FFT0_BASE                                 (0xf99f01000ULL)

#define FFT0_RAM_BASE                             (0xf9e100000ULL)

#define FFT0_RAM_SIZE                             (0x20000ULL)
#define FFT0_RAM_MASK                             (BITS(31,17))

#define GMC0_BASE                                 (0xf9c220000ULL)

#define GMC0_MEM_BASE                             (0xfc0000000ULL)

#define XEC_GEN20_BASE                            (0xf9c210000ULL)

#define XEC_GEN21_BASE                            (0xf9cdc0000ULL)

#define XUC0_BASE                                 (0xf9c810000ULL)

#define USB_TOP0_BASE                             (0xf9c8d0000ULL)

#define USB_TOP0_CFG_PHY_BASE                     (0xf9c8e0000ULL)

#define ddr_top0_BASE                             (0xf9c600000ULL)

#define ddr_top0_PORT0_BASE                       (0x0ULL)

#define BASIC_TIMER0_BASE                         (0xf8900c000ULL)

#define IDU_BASE                                  (0xf9c870000ULL)

#define SOC_GLUE_BASE                             (0xf9c8b0000ULL)

#define PCRC0_BASE                                (0xf9c940000ULL)

#define CORE0_PPI_RAM_BASE                        (0xf9b000000ULL)

#define CORE0_PPI_RAM_SIZE                        (0x4000ULL)
#define CORE0_PPI_RAM_MASK                        (BITS(31,14))

#define HSM_UDMA_BASE                             (0xf89000000ULL)

#define EFUSE0_BASE                               (0xf89001000ULL)

#define EFUSE0_PR_BASE                            (0xf8c100000ULL)

#define BROM_MEM_BASE                             (0xf8c000000ULL)

#define BROM_BASE                                 (0xf89002000ULL)

#define BROM_CFG_ECC_BASE                         (0xf89003000ULL)

#define TRNG0_BASE                                (0xf89004000ULL)

#define ACRYP0_BASE                               (0xf89005000ULL)

#define ACRYP0_RAM_BASE                           (0xf8c200000ULL)

#define ACRYP0_RAM_SIZE                           (0x2000ULL)
#define ACRYP0_RAM_MASK                           (BITS(31,13))

#define CRYP0_BASE                                (0xf89006000ULL)

#define HASH0_BASE                                (0xf89007000ULL)

#define WWDG0_BASE                                (0xf89008000ULL)

#define WWDG1_BASE                                (0xf9c951000ULL)

#define SYS_UDMA_BASE                             (0xf9c900000ULL)

#define IOMUX_BASE                                (0xf9ca00000ULL)

#define SDIO0_BASE                                (0xf99f04000ULL)

#define SDIO0_CFG_DMA_BASE                        (0xf99f05000ULL)

#define HS_SDIO0_BASE                             (0xf9cda1000ULL)

#define HS_SDIO0_CFG_DMA_BASE                     (0xf9cda2000ULL)

#define HS_SDIO0_CFG_DLYB_BASE                    (0xf9cda0000ULL)

#define I3C0_BASE                                 (0xf9cd30000ULL)

#define I3C0_CFG_DMA_BASE                         (0xf9cd31000ULL)

#define MDIOS0_BASE                               (0xf9cd00000ULL)

#define CORDIC0_BASE                              (0xf9c8a0000ULL)

#define SPDIFRX0_BASE                             (0xf9c2b0000ULL)

#define SWPMI0_BASE                               (0xf9c2a0000ULL)

#define CEC0_BASE                                 (0xf9cd20000ULL)

#define DFSDM0_BASE                               (0xf9c240000ULL)

#define CAPC0_BASE                                (0xf9cd10000ULL)

#define CTC0_BASE                                 (0xf9c8f0000ULL)

#define RTC0_BASE                                 (0xf9c000000ULL)

#define RTC1_BASE                                 (0xf8900d000ULL)

#define BKUP_RAM_MEM_BASE                         (0xf9c010000ULL)

#define BKUP_RAM_MEM_SIZE                         (0x1000ULL)
#define BKUP_RAM_MEM_MASK                         (BITS(31,12))

#define IWDG0_BASE                                (0xf9c020000ULL)

#define PMU_BASE                                  (0xf9c050000ULL)

#define ACC_UDMA0_BASE                            (0xf9c910000ULL)

#define FLT_MACC_UDMA_BASE                        (0xf99f00000ULL)

#define ACC_UDMA1_BASE                            (0xf9c920000ULL)

#define SYS_CACHE_BASE                            (0xf9c490000ULL)

#define SYS_CACHE_SLM_SLV_BASE                    (0xf9a000000ULL)

#define SYS_CACHE_PORT0_BASE                      (0xfa0000000ULL)

#define SYS_CACHE_PORT1_BASE                      (0xfc0000000ULL)

#define SYS_CACHE_PORT2_BASE                      (0x0ULL)

#define ATB2AXI0_BASE                             (0xf9c930000ULL)

#define IOMUX_AOND_BASE                           (0xf9c200000ULL)

#define HSM_UDMA_CH0_M2M_CFG_BASE                 (HSM_UDMA_BASE + 0x8)
#define HSM_UDMA_CH0_M2M_IRQ_BASE                 (HSM_UDMA_BASE + 0x800)

#define HSM_UDMA_CH0_PA2M_CFG_BASE                (HSM_UDMA_BASE + 0x400)
#define HSM_UDMA_CH0_PA2M_IRQ_BASE              (HSM_UDMA_BASE + 0xa00)
#define HSM_UDMA_CH1_PA2M_CFG_BASE                (HSM_UDMA_BASE + 0x418)
#define HSM_UDMA_CH1_PA2M_IRQ_BASE              (HSM_UDMA_BASE + 0xa0c)
#define HSM_UDMA_CH2_PA2M_CFG_BASE                (HSM_UDMA_BASE + 0x430)
#define HSM_UDMA_CH2_PA2M_IRQ_BASE              (HSM_UDMA_BASE + 0xa18)
#define HSM_UDMA_CH3_PA2M_CFG_BASE                (HSM_UDMA_BASE + 0x448)
#define HSM_UDMA_CH3_PA2M_IRQ_BASE              (HSM_UDMA_BASE + 0xa24)

#define SYS_UDMA_CH0_M2M_CFG_BASE                 (SYS_UDMA_BASE + 0x8)
#define SYS_UDMA_CH0_M2M_IRQ_BASE                 (SYS_UDMA_BASE + 0x800)
#define SYS_UDMA_CH1_M2M_CFG_BASE                 (SYS_UDMA_BASE + 0x30)
#define SYS_UDMA_CH1_M2M_IRQ_BASE                 (SYS_UDMA_BASE + 0x80c)
#define SYS_UDMA_CH2_M2M_CFG_BASE                 (SYS_UDMA_BASE + 0x58)
#define SYS_UDMA_CH2_M2M_IRQ_BASE                 (SYS_UDMA_BASE + 0x818)
#define SYS_UDMA_CH3_M2M_CFG_BASE                 (SYS_UDMA_BASE + 0x80)
#define SYS_UDMA_CH3_M2M_IRQ_BASE                 (SYS_UDMA_BASE + 0x824)
#define SYS_UDMA_CH4_M2M_CFG_BASE                 (SYS_UDMA_BASE + 0xA8)
#define SYS_UDMA_CH4_M2M_IRQ_BASE                 (SYS_UDMA_BASE + 0x830)
#define SYS_UDMA_CH5_M2M_CFG_BASE                 (SYS_UDMA_BASE + 0xD0)
#define SYS_UDMA_CH5_M2M_IRQ_BASE                 (SYS_UDMA_BASE + 0x83c)
#define SYS_UDMA_CH6_M2M_CFG_BASE                 (SYS_UDMA_BASE + 0xF8)
#define SYS_UDMA_CH6_M2M_IRQ_BASE                 (SYS_UDMA_BASE + 0x848)
#define SYS_UDMA_CH7_M2M_CFG_BASE                 (SYS_UDMA_BASE + 0x120)
#define SYS_UDMA_CH7_M2M_IRQ_BASE                 (SYS_UDMA_BASE + 0x854)

#define ACC_UDMA0_CH0_M2M_CFG_BASE                 (ACC_UDMA0_BASE + 0x8)
#define ACC_UDMA0_CH0_M2M_IRQ_BASE                 (ACC_UDMA0_BASE + 0x800)
#define ACC_UDMA0_CH1_M2M_CFG_BASE                 (ACC_UDMA0_BASE + 0x30)
#define ACC_UDMA0_CH1_M2M_IRQ_BASE                 (ACC_UDMA0_BASE + 0x80c)

#define ACC_UDMA0_CH0_PA2M_CFG_BASE                (ACC_UDMA0_BASE + 0x400)
#define ACC_UDMA0_CH0_PA2M_IRQ_BASE              (ACC_UDMA0_BASE + 0xa00)
#define ACC_UDMA0_CH1_PA2M_CFG_BASE                (ACC_UDMA0_BASE + 0x418)
#define ACC_UDMA0_CH1_PA2M_IRQ_BASE              (ACC_UDMA0_BASE + 0xa0c)
#define ACC_UDMA0_CH2_PA2M_CFG_BASE                (ACC_UDMA0_BASE + 0x430)
#define ACC_UDMA0_CH2_PA2M_IRQ_BASE              (ACC_UDMA0_BASE + 0xa18)
#define ACC_UDMA0_CH3_PA2M_CFG_BASE                (ACC_UDMA0_BASE + 0x448)
#define ACC_UDMA0_CH3_PA2M_IRQ_BASE              (ACC_UDMA0_BASE + 0xa24)
#define ACC_UDMA0_CH4_PA2M_CFG_BASE                (ACC_UDMA0_BASE + 0x460)
#define ACC_UDMA0_CH4_PA2M_IRQ_BASE              (ACC_UDMA0_BASE + 0xa30)
#define ACC_UDMA0_CH5_PA2M_CFG_BASE                (ACC_UDMA0_BASE + 0x478)
#define ACC_UDMA0_CH5_PA2M_IRQ_BASE              (ACC_UDMA0_BASE + 0xa3c)
#define ACC_UDMA0_CH6_PA2M_CFG_BASE                (ACC_UDMA0_BASE + 0x490)
#define ACC_UDMA0_CH6_PA2M_IRQ_BASE              (ACC_UDMA0_BASE + 0xa48)
#define ACC_UDMA0_CH7_PA2M_CFG_BASE                (ACC_UDMA0_BASE + 0x4a8)
#define ACC_UDMA0_CH7_PA2M_IRQ_BASE              (ACC_UDMA0_BASE + 0xa54)
#define ACC_UDMA0_CH8_PA2M_CFG_BASE                (ACC_UDMA0_BASE + 0x4c0)
#define ACC_UDMA0_CH8_PA2M_IRQ_BASE              (ACC_UDMA0_BASE + 0xa60)
#define ACC_UDMA0_CH9_PA2M_CFG_BASE                (ACC_UDMA0_BASE + 0x4d8)
#define ACC_UDMA0_CH9_PA2M_IRQ_BASE              (ACC_UDMA0_BASE + 0xa6c)
#define ACC_UDMA0_CH10_PA2M_CFG_BASE                (ACC_UDMA0_BASE + 0x4f0)
#define ACC_UDMA0_CH10_PA2M_IRQ_BASE              (ACC_UDMA0_BASE + 0xa78)
#define ACC_UDMA0_CH11_PA2M_CFG_BASE                (ACC_UDMA0_BASE + 0x508)
#define ACC_UDMA0_CH11_PA2M_IRQ_BASE              (ACC_UDMA0_BASE + 0xa84)
#define ACC_UDMA0_CH12_PA2M_CFG_BASE                (ACC_UDMA0_BASE + 0x520)
#define ACC_UDMA0_CH12_PA2M_IRQ_BASE              (ACC_UDMA0_BASE + 0xa90)

#define FLT_MACC_UDMA_CH0_PA2M_CFG_BASE                (FLT_MACC_UDMA_BASE + 0x400)
#define FLT_MACC_UDMA_CH0_PA2M_IRQ_BASE              (FLT_MACC_UDMA_BASE + 0xa00)
#define FLT_MACC_UDMA_CH1_PA2M_CFG_BASE                (FLT_MACC_UDMA_BASE + 0x418)
#define FLT_MACC_UDMA_CH1_PA2M_IRQ_BASE              (FLT_MACC_UDMA_BASE + 0xa0c)
#define FLT_MACC_UDMA_CH2_PA2M_CFG_BASE                (FLT_MACC_UDMA_BASE + 0x430)
#define FLT_MACC_UDMA_CH2_PA2M_IRQ_BASE              (FLT_MACC_UDMA_BASE + 0xa18)

#define ACC_UDMA1_CH0_M2M_CFG_BASE                 (ACC_UDMA1_BASE + 0x8)
#define ACC_UDMA1_CH0_M2M_IRQ_BASE                 (ACC_UDMA1_BASE + 0x800)
#define ACC_UDMA1_CH1_M2M_CFG_BASE                 (ACC_UDMA1_BASE + 0x30)
#define ACC_UDMA1_CH1_M2M_IRQ_BASE                 (ACC_UDMA1_BASE + 0x80c)

#define ACC_UDMA1_CH0_PA2M_CFG_BASE                (ACC_UDMA1_BASE + 0x400)
#define ACC_UDMA1_CH0_PA2M_IRQ_BASE              (ACC_UDMA1_BASE + 0xa00)
#define ACC_UDMA1_CH1_PA2M_CFG_BASE                (ACC_UDMA1_BASE + 0x418)
#define ACC_UDMA1_CH1_PA2M_IRQ_BASE              (ACC_UDMA1_BASE + 0xa0c)
#define ACC_UDMA1_CH2_PA2M_CFG_BASE                (ACC_UDMA1_BASE + 0x430)
#define ACC_UDMA1_CH2_PA2M_IRQ_BASE              (ACC_UDMA1_BASE + 0xa18)
#define ACC_UDMA1_CH3_PA2M_CFG_BASE                (ACC_UDMA1_BASE + 0x448)
#define ACC_UDMA1_CH3_PA2M_IRQ_BASE              (ACC_UDMA1_BASE + 0xa24)
#define ACC_UDMA1_CH4_PA2M_CFG_BASE                (ACC_UDMA1_BASE + 0x460)
#define ACC_UDMA1_CH4_PA2M_IRQ_BASE              (ACC_UDMA1_BASE + 0xa30)
#define ACC_UDMA1_CH5_PA2M_CFG_BASE                (ACC_UDMA1_BASE + 0x478)
#define ACC_UDMA1_CH5_PA2M_IRQ_BASE              (ACC_UDMA1_BASE + 0xa3c)
#define ACC_UDMA1_CH6_PA2M_CFG_BASE                (ACC_UDMA1_BASE + 0x490)
#define ACC_UDMA1_CH6_PA2M_IRQ_BASE              (ACC_UDMA1_BASE + 0xa48)
#define ACC_UDMA1_CH7_PA2M_CFG_BASE                (ACC_UDMA1_BASE + 0x4a8)
#define ACC_UDMA1_CH7_PA2M_IRQ_BASE              (ACC_UDMA1_BASE + 0xa54)
#define ACC_UDMA1_CH8_PA2M_CFG_BASE                (ACC_UDMA1_BASE + 0x4c0)
#define ACC_UDMA1_CH8_PA2M_IRQ_BASE              (ACC_UDMA1_BASE + 0xa60)
#define ACC_UDMA1_CH9_PA2M_CFG_BASE                (ACC_UDMA1_BASE + 0x4d8)
#define ACC_UDMA1_CH9_PA2M_IRQ_BASE              (ACC_UDMA1_BASE + 0xa6c)
#define ACC_UDMA1_CH10_PA2M_CFG_BASE                (ACC_UDMA1_BASE + 0x4f0)
#define ACC_UDMA1_CH10_PA2M_IRQ_BASE              (ACC_UDMA1_BASE + 0xa78)
#define ACC_UDMA1_CH11_PA2M_CFG_BASE                (ACC_UDMA1_BASE + 0x508)
#define ACC_UDMA1_CH11_PA2M_IRQ_BASE              (ACC_UDMA1_BASE + 0xa84)

#define SDIO0_CH0_P2M_IRQ_BASE                 (SDIO0_CFG_DMA_BASE + 0xc00)

#define HS_SDIO0_CH0_P2M_IRQ_BASE                 (HS_SDIO0_CFG_DMA_BASE + 0xc00)

/** @} */ /* End of group Device_Peripheral_peripheralAddr */

/* =========================================================================================================================== */
/* ================                                  Peripheral declaration                                   ================ */
/* =========================================================================================================================== */

/* ToDo: add here your device peripherals pointer definitions
         following is an example for timer */
/** @addtogroup Device_Peripheral_declaration
  * @{
  */

#define MISC_CTL                                  ((MISC_CTL_AOND_TypeDef *) MISC_CTL_BASE)

#define PID0_CFG_RO                               ((PID_CFG_RO_TypeDef *) PID0_CFG_RO_BASE)

#define PID0_CFG_WO                               ((PID_CFG_WO_TypeDef *) PID0_CFG_WO_BASE)

#define ADC                                       ((ADC_TypeDef *) ADC_BASE)

#define TSENS                                     ((TSENS_TypeDef *) TSENS_BASE)

#define DAC                                       ((DAC_TypeDef *) DAC_BASE)

#define VREF                                      ((VREF_TypeDef *) VREF_BASE)

#define COMP                                      ((COMP_TypeDef *) COMP_BASE)

#define OPAMP                                     ((OPAMP_TypeDef *) OPAMP_BASE)

#define LDO_1A                                    ((LDO_1A_TypeDef *) LDO_1A_BASE)

#define LSI                                       ((LSI_TypeDef *) LSI_BASE)

#define PVD                                       ((PVD_TypeDef *) PVD_BASE)

#define CORE0_SLV_LM                              ((N300_SLV_LM_TypeDef *) CORE0_SLV_LM_BASE)

#define CLUSTER2_CORE0_SLV_LM                     ((N900_CORE0_SLV_LM_TypeDef *) CLUSTER2_CORE0_SLV_LM_BASE)

#define CLUSTER2_CORE1_SLV_LM                     ((N900_CORE1_SLV_LM_TypeDef *) CLUSTER2_CORE1_SLV_LM_BASE)

#define CLUSTER2_IOCP0_SLV                        ((N900_IOCP0_SLV_TypeDef *) CLUSTER2_IOCP0_SLV_BASE)

#define CLUSTER2_IOCP1_SLV                        ((N900_IOCP1_SLV_TypeDef *) CLUSTER2_IOCP1_SLV_BASE)

#define USART0                                    ((USART_TypeDef *) USART0_BASE)

#define USART1                                    ((USART_TypeDef *) USART1_BASE)

#define USART2                                    ((USART_TypeDef *) USART2_BASE)

#define USART3                                    ((USART_TypeDef *) USART3_BASE)

#define USART4                                    ((USART_TypeDef *) USART4_BASE)

#define USART5                                    ((USART_TypeDef *) USART5_BASE)

#define USART6                                    ((USART_TypeDef *) USART6_BASE)

#define USART7                                    ((USART_TypeDef *) USART7_BASE)

#define USART8                                    ((USART_TypeDef *) USART8_BASE)

#define USART9                                    ((USART_TypeDef *) USART9_BASE)

#define USART10                                   ((USART_TypeDef *) USART10_BASE)

#define USART11                                   ((USART_TypeDef *) USART11_BASE)

#define USART12                                   ((USART_TypeDef *) USART12_BASE)

#define I2C0                                      ((I2C_TypeDef *) I2C0_BASE)

#define I2C1                                      ((I2C_TypeDef *) I2C1_BASE)

#define I2C2                                      ((I2C_TypeDef *) I2C2_BASE)

#define I2C3                                      ((I2C_TypeDef *) I2C3_BASE)

#define QSPI_XIP0_FRTDEC                          ((FRTDEC_TypeDef *) QSPI_XIP0_FRTDEC_BASE)

#define QSPI_XIP0_FRTDEC_XIP                      ((FRTDEC_TypeDef *) QSPI_XIP0_FRTDEC_XIP_BASE)

#define QSPI_XIP2_FRTDEC                          ((FRTDEC_TypeDef *) QSPI_XIP2_FRTDEC_BASE)

#define QSPI_XIP2_FRTDEC_XIP                      ((FRTDEC_TypeDef *) QSPI_XIP2_FRTDEC_XIP_BASE)

#define QSPI_XIP0                                 ((QSPI_XIP_TypeDef *) QSPI_XIP0_BASE)

#define QSPI_XIP1                                 ((QSPI_XIP_TypeDef *) QSPI_XIP1_BASE)

#define QSPI_XIP1_MEM                             ((QSPI_XIP1_MEM_TypeDef *) QSPI_XIP1_MEM_BASE)

#define QSPI_XIP1_XIP                             ((SPI_TypeDef *) QSPI_XIP1_XIP_BASE)

#define QSPI_XIP2                                 ((QSPI_XIP_TypeDef *) QSPI_XIP2_BASE)

#define QSPI3                                     ((QSPI_TypeDef *) QSPI3_BASE)

#define QSPI4                                     ((QSPI_TypeDef *) QSPI4_BASE)

#define QSPI5                                     ((QSPI_TypeDef *) QSPI5_BASE)

#define QSPI6                                     ((QSPI_TypeDef *) QSPI6_BASE)

#define XKAN0                                     ((XKAN_TypeDef *) XKAN0_BASE)

#define XKAN0_RAM                                 ((XKAN_RAM_TypeDef *) XKAN0_RAM_BASE)

#define XKAN1                                     ((XKAN_TypeDef *) XKAN1_BASE)

#define XKAN1_RAM                                 ((XKAN_RAM_TypeDef *) XKAN1_RAM_BASE)

#define XKAN2                                     ((XKAN_TypeDef *) XKAN2_BASE)

#define XKAN2_RAM                                 ((XKAN_RAM_TypeDef *) XKAN2_RAM_BASE)

#define SAI0_S0_CFG_A                             ((SAI_TypeDef *) SAI0_S0_CFG_A_BASE)

#define SAI0_S0_CFG_B                             ((SAI_TypeDef *) SAI0_S0_CFG_B_BASE)

#define SAI0_S1_CFG_A                             ((SAI_TypeDef *) SAI0_S1_CFG_A_BASE)

#define SAI0_S1_CFG_B                             ((SAI_TypeDef *) SAI0_S1_CFG_B_BASE)

#define SAI0_S2_CFG_A                             ((SAI_TypeDef *) SAI0_S2_CFG_A_BASE)

#define SAI0_S2_CFG_B                             ((SAI_TypeDef *) SAI0_S2_CFG_B_BASE)

#define SAI0_S3_CFG_A                             ((SAI_TypeDef *) SAI0_S3_CFG_A_BASE)

#define SAI0_S3_CFG_B                             ((SAI_TypeDef *) SAI0_S3_CFG_B_BASE)

#define ADVANCED_TIMER0                           ((ADVANCED_TIMER_TypeDef *) ADVANCED_TIMER0_BASE)

#define ADVANCED_TIMER1                           ((ADVANCED_TIMER_TypeDef *) ADVANCED_TIMER1_BASE)

#define ADVANCED_TIMER2                           ((ADVANCED_TIMER_TypeDef *) ADVANCED_TIMER2_BASE)

#define ADVANCED_TIMER3                           ((ADVANCED_TIMER_TypeDef *) ADVANCED_TIMER3_BASE)

#define ADVANCED_TIMER4                           ((ADVANCED_TIMER_TypeDef *) ADVANCED_TIMER4_BASE)

#define ADVANCED_TIMER5                           ((ADVANCED_TIMER_TypeDef *) ADVANCED_TIMER5_BASE)

#define ADVANCED_TIMER6                           ((ADVANCED_TIMER_TypeDef *) ADVANCED_TIMER6_BASE)

#define ADVANCED_TIMER7                           ((ADVANCED_TIMER_TypeDef *) ADVANCED_TIMER7_BASE)

#define ADVANCED_TIMER8                           ((ADVANCED_TIMER_TypeDef *) ADVANCED_TIMER8_BASE)

#define ADVANCED_TIMER9                           ((ADVANCED_TIMER_TypeDef *) ADVANCED_TIMER9_BASE)

#define ADVANCED_TIMER10                          ((ADVANCED_TIMER_TypeDef *) ADVANCED_TIMER10_BASE)

#define ADVANCED_TIMER11                          ((ADVANCED_TIMER_TypeDef *) ADVANCED_TIMER11_BASE)

#define ADVANCED_TIMER12                          ((ADVANCED_TIMER_TypeDef *) ADVANCED_TIMER12_BASE)

#define ADVANCED_TIMER13                          ((ADVANCED_TIMER_TypeDef *) ADVANCED_TIMER13_BASE)

#define ADVANCED_TIMER14                          ((ADVANCED_TIMER_TypeDef *) ADVANCED_TIMER14_BASE)

#define ADVANCED_TIMER15                          ((ADVANCED_TIMER_TypeDef *) ADVANCED_TIMER15_BASE)

#define LGPIO0                                    ((LGPIO_TypeDef *) LGPIO0_BASE)

#define DISP0                                     ((DISP_TypeDef *) DISP0_BASE)

#define DISP0_RAM                                 ((DISP_RAM_TypeDef *) DISP0_RAM_BASE)

#define DCMI0                                     ((DCMI_TypeDef *) DCMI0_BASE)

#define DCMI0_RAM                                 ((DCMI_RAM_TypeDef *) DCMI0_RAM_BASE)

#define G2D0                                      ((G2D_TypeDef *) G2D0_BASE)

#define G2D0_RAM                                  ((G2D_RAM_TypeDef *) G2D0_RAM_BASE)

#define JPEG0                                     ((JPEG_TypeDef *) JPEG0_BASE)

#define JPEG0_RAM                                 ((JPEG_RAM_TypeDef *) JPEG0_RAM_BASE)

#define NACC0                                     ((NACC_TypeDef *) NACC0_BASE)

#define NACC0_RAM                                 ((NACC_RAM_TypeDef *) NACC0_RAM_BASE)

#define FILTER0                                   ((FILTER_TypeDef *) FILTER0_BASE)

#define FLT_MACC0                                 ((FLT_MACC_TypeDef *) FLT_MACC0_BASE)

#define FLT_MACC0_RAM                             ((FLT_MACC_RAM_TypeDef *) FLT_MACC0_RAM_BASE)

#define FFT0                                      ((FFT_TypeDef *) FFT0_BASE)

#define FFT0_RAM                                  ((FFT_RAM_TypeDef *) FFT0_RAM_BASE)

#define GMC0                                      ((GMC_TypeDef *) GMC0_BASE)

#define GMC0_MEM                                  ((GMC_MEM_TypeDef *) GMC0_MEM_BASE)

#define XEC_GEN20                                 ((XEC_GEN2_TypeDef *) XEC_GEN20_BASE)

#define XEC_GEN21                                 ((XEC_GEN2_TypeDef *) XEC_GEN21_BASE)

#define XUC0                                      ((XUC_TypeDef *) XUC0_BASE)

#define USB_TOP0                                  ((USB_TOP_TypeDef *) USB_TOP0_BASE)

#define USB_TOP0_CFG_PHY                          ((USB_TOP_CFG_PHY_TypeDef *) USB_TOP0_CFG_PHY_BASE)

#define ddr_top0                                  ((DDR_TOP_TypeDef *) ddr_top0_BASE)

#define ddr_top0_PORT0                            ((DDR_TOP_PORT0_TypeDef *) ddr_top0_PORT0_BASE)

#define BASIC_TIMER0                              ((BASIC_TIMER_TypeDef *) BASIC_TIMER0_BASE)

#define IDU                                       ((IDU_TypeDef *) IDU_BASE)

#define SOC_GLUE                                  ((SOC_GLUE_TypeDef *) SOC_GLUE_BASE)

#define PCRC0                                     ((PCRC_TypeDef *) PCRC0_BASE)

#define CORE0_PPI_RAM                             ((MAILBOX_TypeDef *) CORE0_PPI_RAM_BASE)

#define HSM_UDMA                                  ((UDMA_TypeDef *) HSM_UDMA_BASE)

#define EFUSE0                                    ((EFUSE_TypeDef *) EFUSE0_BASE)

#define EFUSE0_PR                                 ((EFUSE_PR_TypeDef *) EFUSE0_PR_BASE)

#define BROM_MEM                                  ((BOOT_ROM_MEM_TypeDef *) BROM_MEM_BASE)

#define BROM                                      ((BOOT_ROM_TypeDef *) BROM_BASE)

#define BROM_CFG_ECC                              ((BOOT_ROM_CFG_ECC_TypeDef *) BROM_CFG_ECC_BASE)

#define TRNG0                                     ((TRNG_TypeDef *) TRNG0_BASE)

#define ACRYP0                                    ((ACRYP_TypeDef *) ACRYP0_BASE)

#define ACRYP0_RAM                                ((ACRYP_RAM_TypeDef *) ACRYP0_RAM_BASE)

#define CRYP0                                     ((CRYP_TypeDef *) CRYP0_BASE)

#define HASH0                                     ((HASH_TypeDef *) HASH0_BASE)

#define WWDG0                                     ((WWDG_TypeDef *) WWDG0_BASE)

#define WWDG1                                     ((WWDG_TypeDef *) WWDG1_BASE)

#define SYS_UDMA                                  ((UDMA_TypeDef *) SYS_UDMA_BASE)

#define SDIO0                                     ((SDIO_TypeDef *) SDIO0_BASE)

#define SDIO0_CFG_DMA                             ((SDIO_CFG_DMA_TypeDef *) SDIO0_CFG_DMA_BASE)

#define HS_SDIO0                                  ((HS_SDIO_TypeDef *) HS_SDIO0_BASE)

#define HS_SDIO0_CFG_DMA                          ((HS_SDIO_CFG_DMA_TypeDef *) HS_SDIO0_CFG_DMA_BASE)

#define HS_SDIO0_CFG_DLYB                         ((HS_SDIO_DLYB_CFG_TypeDef *) HS_SDIO0_CFG_DLYB_BASE)

#define I3C0                                      ((I3C_TypeDef *) I3C0_BASE)

#define I3C0_CFG_DMA                              ((I2C_CFG_DMA_TypeDef *) I3C0_CFG_DMA_BASE)

#define MDIOS0                                    ((MDIOS_TypeDef *) MDIOS0_BASE)

#define CORDIC0                                   ((CORDIC_TypeDef *) CORDIC0_BASE)

#define SPDIFRX0                                  ((SPDIFRX_TypeDef *) SPDIFRX0_BASE)

#define SWPMI0                                    ((SWPMI_TypeDef *) SWPMI0_BASE)

#define CEC0                                      ((CEC_TypeDef *) CEC0_BASE)

#define DFSDM0                                    ((DFSDM_TypeDef *) DFSDM0_BASE)

#define CAPC0                                     ((CAPC_TypeDef *) CAPC0_BASE)

#define CTC0                                      ((CTC_TypeDef *) CTC0_BASE)

#define RTC0                                      ((RTC_TypeDef *) RTC0_BASE)

#define RTC1                                      ((RTC_TypeDef *) RTC1_BASE)

#define BKUP_RAM_MEM                              ((ICB_SRAM_MEM_TypeDef *) BKUP_RAM_MEM_BASE)

#define IWDG0                                     ((IWDG_TypeDef *) IWDG0_BASE)

#define PMU                                       ((PMU_TypeDef *) PMU_BASE)

#define ACC_UDMA0                                 ((UDMA_TypeDef *) ACC_UDMA0_BASE)

#define FLT_MACC_UDMA                             ((UDMA_TypeDef *) FLT_MACC_UDMA_BASE)

#define ACC_UDMA1                                 ((UDMA_TypeDef *) ACC_UDMA1_BASE)

#define SYS_CACHE                                 ((SYS_CACHE_TypeDef *) SYS_CACHE_BASE)

#define SYS_CACHE_SLM_SLV                         ((SYS_CACHE_SLM_SLV_TypeDef *) SYS_CACHE_SLM_SLV_BASE)

#define SYS_CACHE_PORT0                           ((SYS_CACHE_PORT0_TypeDef *) SYS_CACHE_PORT0_BASE)

#define SYS_CACHE_PORT1                           ((SYS_CACHE_PORT1_TypeDef *) SYS_CACHE_PORT1_BASE)

#define SYS_CACHE_PORT2                           ((SYS_CACHE_PORT2_TypeDef *) SYS_CACHE_PORT2_BASE)

#define ATB2AXI0                                  ((ATB2AXI_TypeDef *) ATB2AXI0_BASE)

/**
  * @}
  */

/** @addtogroup UDMA_Information
  * @{
  */
#define HSM_UDMA_M2M_CH0                       ((UDMA_CHxCfg_TypeDef *) HSM_UDMA_CH0_M2M_CFG_BASE)
#define HSM_UDMA_CH0_M2M_IRQ               ((UDMA_CHx_IRQ_TypeDef *) HSM_UDMA_CH0_M2M_IRQ_BASE)
#define HSM_UDMA_PAM2M_CH0                        ((UDMA_PA_CHxCfg_TypeDef *) HSM_UDMA_CH0_PA2M_CFG_BASE)
#define HSM_UDMA_CH0_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) HSM_UDMA_CH0_PA2M_BASE)
#define HSM_UDMA_PAM2M_CH1                        ((UDMA_PA_CHxCfg_TypeDef *) HSM_UDMA_CH1_PA2M_CFG_BASE)
#define HSM_UDMA_CH1_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) HSM_UDMA_CH1_PA2M_BASE)
#define HSM_UDMA_PAM2M_CH2                        ((UDMA_PA_CHxCfg_TypeDef *) HSM_UDMA_CH2_PA2M_CFG_BASE)
#define HSM_UDMA_CH2_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) HSM_UDMA_CH2_PA2M_BASE)
#define HSM_UDMA_PAM2M_CH3                        ((UDMA_PA_CHxCfg_TypeDef *) HSM_UDMA_CH3_PA2M_CFG_BASE)
#define HSM_UDMA_CH3_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) HSM_UDMA_CH3_PA2M_BASE)

#define SYS_UDMA_M2M_CH0                       ((UDMA_CHxCfg_TypeDef *) SYS_UDMA_CH0_M2M_CFG_BASE)
#define SYS_UDMA_CH0_M2M_IRQ               ((UDMA_CHx_IRQ_TypeDef *) SYS_UDMA_CH0_M2M_IRQ_BASE)
#define SYS_UDMA_M2M_CH1                       ((UDMA_CHxCfg_TypeDef *) SYS_UDMA_CH1_M2M_CFG_BASE)
#define SYS_UDMA_CH1_M2M_IRQ               ((UDMA_CHx_IRQ_TypeDef *) SYS_UDMA_CH1_M2M_IRQ_BASE)
#define SYS_UDMA_M2M_CH2                       ((UDMA_CHxCfg_TypeDef *) SYS_UDMA_CH2_M2M_CFG_BASE)
#define SYS_UDMA_CH2_M2M_IRQ               ((UDMA_CHx_IRQ_TypeDef *) SYS_UDMA_CH2_M2M_IRQ_BASE)
#define SYS_UDMA_M2M_CH3                       ((UDMA_CHxCfg_TypeDef *) SYS_UDMA_CH3_M2M_CFG_BASE)
#define SYS_UDMA_CH3_M2M_IRQ               ((UDMA_CHx_IRQ_TypeDef *) SYS_UDMA_CH3_M2M_IRQ_BASE)
#define SYS_UDMA_M2M_CH4                       ((UDMA_CHxCfg_TypeDef *) SYS_UDMA_CH4_M2M_CFG_BASE)
#define SYS_UDMA_CH4_M2M_IRQ               ((UDMA_CHx_IRQ_TypeDef *) SYS_UDMA_CH4_M2M_IRQ_BASE)
#define SYS_UDMA_M2M_CH5                       ((UDMA_CHxCfg_TypeDef *) SYS_UDMA_CH5_M2M_CFG_BASE)
#define SYS_UDMA_CH5_M2M_IRQ               ((UDMA_CHx_IRQ_TypeDef *) SYS_UDMA_CH5_M2M_IRQ_BASE)
#define SYS_UDMA_M2M_CH6                       ((UDMA_CHxCfg_TypeDef *) SYS_UDMA_CH6_M2M_CFG_BASE)
#define SYS_UDMA_CH6_M2M_IRQ               ((UDMA_CHx_IRQ_TypeDef *) SYS_UDMA_CH6_M2M_IRQ_BASE)
#define SYS_UDMA_M2M_CH7                       ((UDMA_CHxCfg_TypeDef *) SYS_UDMA_CH7_M2M_CFG_BASE)
#define SYS_UDMA_CH7_M2M_IRQ               ((UDMA_CHx_IRQ_TypeDef *) SYS_UDMA_CH7_M2M_IRQ_BASE)

#define ACC_UDMA0_M2M_CH0                       ((UDMA_CHxCfg_TypeDef *) ACC_UDMA0_CH0_M2M_CFG_BASE)
#define ACC_UDMA0_CH0_M2M_IRQ               ((UDMA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH0_M2M_IRQ_BASE)
#define UDMA0_M2M_CH0                                            ACC_UDMA0_M2M_CH0
#define UDMA0_CH0_M2M_IRQ                                        ACC_UDMA0_CH0_M2M_IRQ
#define ACC_UDMA0_M2M_CH1                       ((UDMA_CHxCfg_TypeDef *) ACC_UDMA0_CH1_M2M_CFG_BASE)
#define ACC_UDMA0_CH1_M2M_IRQ               ((UDMA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH1_M2M_IRQ_BASE)
#define UDMA0_M2M_CH1                                            ACC_UDMA0_M2M_CH1
#define UDMA0_CH1_M2M_IRQ                                        ACC_UDMA0_CH1_M2M_IRQ
#define ACC_UDMA0_PAM2M_CH0                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH0_PA2M_CFG_BASE)
#define ACC_UDMA0_CH0_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH0_PA2M_BASE)
#define ACC_UDMA0_PAM2M_CH1                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH1_PA2M_CFG_BASE)
#define ACC_UDMA0_CH1_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH1_PA2M_BASE)
#define ACC_UDMA0_PAM2M_CH2                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH2_PA2M_CFG_BASE)
#define ACC_UDMA0_CH2_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH2_PA2M_BASE)
#define ACC_UDMA0_PAM2M_CH3                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH3_PA2M_CFG_BASE)
#define ACC_UDMA0_CH3_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH3_PA2M_BASE)
#define ACC_UDMA0_PAM2M_CH4                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH4_PA2M_CFG_BASE)
#define ACC_UDMA0_CH4_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH4_PA2M_BASE)
#define ACC_UDMA0_PAM2M_CH5                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH5_PA2M_CFG_BASE)
#define ACC_UDMA0_CH5_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH5_PA2M_BASE)
#define ACC_UDMA0_PAM2M_CH6                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH6_PA2M_CFG_BASE)
#define ACC_UDMA0_CH6_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH6_PA2M_BASE)
#define ACC_UDMA0_PAM2M_CH7                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH7_PA2M_CFG_BASE)
#define ACC_UDMA0_CH7_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH7_PA2M_BASE)
#define ACC_UDMA0_PAM2M_CH8                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH8_PA2M_CFG_BASE)
#define ACC_UDMA0_CH8_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH8_PA2M_BASE)
#define ACC_UDMA0_PAM2M_CH9                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH9_PA2M_CFG_BASE)
#define ACC_UDMA0_CH9_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH9_PA2M_BASE)
#define ACC_UDMA0_PAM2M_CH10                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH10_PA2M_CFG_BASE)
#define ACC_UDMA0_CH10_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH10_PA2M_BASE)
#define ACC_UDMA0_PAM2M_CH11                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH11_PA2M_CFG_BASE)
#define ACC_UDMA0_CH11_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH11_PA2M_BASE)
#define ACC_UDMA0_PAM2M_CH12                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH12_PA2M_CFG_BASE)
#define ACC_UDMA0_CH12_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH12_PA2M_BASE)

#define FLT_MACC_UDMA_PAM2M_CH0                        ((UDMA_PA_CHxCfg_TypeDef *) FLT_MACC_UDMA_CH0_PA2M_CFG_BASE)
#define FLT_MACC_UDMA_CH0_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) FLT_MACC_UDMA_CH0_PA2M_BASE)
#define FLT_MACC_UDMA_PAM2M_CH1                        ((UDMA_PA_CHxCfg_TypeDef *) FLT_MACC_UDMA_CH1_PA2M_CFG_BASE)
#define FLT_MACC_UDMA_CH1_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) FLT_MACC_UDMA_CH1_PA2M_BASE)
#define FLT_MACC_UDMA_PAM2M_CH2                        ((UDMA_PA_CHxCfg_TypeDef *) FLT_MACC_UDMA_CH2_PA2M_CFG_BASE)
#define FLT_MACC_UDMA_CH2_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) FLT_MACC_UDMA_CH2_PA2M_BASE)

#define ACC_UDMA1_M2M_CH0                       ((UDMA_CHxCfg_TypeDef *) ACC_UDMA1_CH0_M2M_CFG_BASE)
#define ACC_UDMA1_CH0_M2M_IRQ               ((UDMA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH0_M2M_IRQ_BASE)
#define ACC_UDMA1_M2M_CH1                       ((UDMA_CHxCfg_TypeDef *) ACC_UDMA1_CH1_M2M_CFG_BASE)
#define ACC_UDMA1_CH1_M2M_IRQ               ((UDMA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH1_M2M_IRQ_BASE)
#define ACC_UDMA1_PAM2M_CH0                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH0_PA2M_CFG_BASE)
#define ACC_UDMA1_CH0_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH0_PA2M_BASE)
#define ACC_UDMA1_PAM2M_CH1                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH1_PA2M_CFG_BASE)
#define ACC_UDMA1_CH1_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH1_PA2M_BASE)
#define ACC_UDMA1_PAM2M_CH2                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH2_PA2M_CFG_BASE)
#define ACC_UDMA1_CH2_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH2_PA2M_BASE)
#define ACC_UDMA1_PAM2M_CH3                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH3_PA2M_CFG_BASE)
#define ACC_UDMA1_CH3_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH3_PA2M_BASE)
#define ACC_UDMA1_PAM2M_CH4                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH4_PA2M_CFG_BASE)
#define ACC_UDMA1_CH4_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH4_PA2M_BASE)
#define ACC_UDMA1_PAM2M_CH5                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH5_PA2M_CFG_BASE)
#define ACC_UDMA1_CH5_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH5_PA2M_BASE)
#define ACC_UDMA1_PAM2M_CH6                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH6_PA2M_CFG_BASE)
#define ACC_UDMA1_CH6_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH6_PA2M_BASE)
#define ACC_UDMA1_PAM2M_CH7                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH7_PA2M_CFG_BASE)
#define ACC_UDMA1_CH7_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH7_PA2M_BASE)
#define ACC_UDMA1_PAM2M_CH8                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH8_PA2M_CFG_BASE)
#define ACC_UDMA1_CH8_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH8_PA2M_BASE)
#define ACC_UDMA1_PAM2M_CH9                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH9_PA2M_CFG_BASE)
#define ACC_UDMA1_CH9_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH9_PA2M_BASE)
#define ACC_UDMA1_PAM2M_CH10                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH10_PA2M_CFG_BASE)
#define ACC_UDMA1_CH10_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH10_PA2M_BASE)
#define ACC_UDMA1_PAM2M_CH11                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH11_PA2M_CFG_BASE)
#define ACC_UDMA1_CH11_PA2M_IRQ                     ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH11_PA2M_BASE)

#define SDIO0_SDIO_P2M_IRQ           ((UDMA_P2M_CHx_Irq_TypeDef *) SDIO0_CH0_P2M_IRQ_BASE)

#define HS_SDIO0_HS_SDIO_P2M_IRQ           ((UDMA_P2M_CHx_Irq_TypeDef *) HS_SDIO0_CH0_P2M_IRQ_BASE)

#define I3C0_I2C_P2M_IRQ           ((UDMA_P2M_CHx_Irq_TypeDef *) I3C0_CH0_P2M_IRQ_BASE)

#define FLT_MACC_UDMA_UDMA_P2M_IRQ           ((UDMA_P2M_CHx_Irq_TypeDef *) FLT_MACC_UDMA_CH0_P2M_IRQ_BASE)

/******************** acc_udma0 infomation ********************/

#define USART0_USART_DMA_TX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH0_PA2M_CFG_BASE)
#define USART0_USART_DMA_TX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH0_PA2M_IRQ_BASE)
#define UDMA_SEL_USART0_USART_DMA_TX                      PA2M_PER_CHANNEL(0)

#define USART0_USART_DMA_RX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH1_PA2M_CFG_BASE)
#define USART0_USART_DMA_RX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH1_PA2M_IRQ_BASE)
#define UDMA_SEL_USART0_USART_DMA_RX                      PA2M_PER_CHANNEL(8)

#define USART1_USART_DMA_TX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH2_PA2M_CFG_BASE)
#define USART1_USART_DMA_TX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH2_PA2M_IRQ_BASE)
#define UDMA_SEL_USART1_USART_DMA_TX                      PA2M_PER_CHANNEL(1)

#define USART1_USART_DMA_RX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH3_PA2M_CFG_BASE)
#define USART1_USART_DMA_RX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH3_PA2M_IRQ_BASE)
#define UDMA_SEL_USART1_USART_DMA_RX                      PA2M_PER_CHANNEL(9)

#define USART2_USART_DMA_TX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH0_PA2M_CFG_BASE)
#define USART2_USART_DMA_TX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH0_PA2M_IRQ_BASE)
#define UDMA_SEL_USART2_USART_DMA_TX                      PA2M_PER_CHANNEL(2)

#define USART2_USART_DMA_RX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH1_PA2M_CFG_BASE)
#define USART2_USART_DMA_RX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH1_PA2M_IRQ_BASE)
#define UDMA_SEL_USART2_USART_DMA_RX                      PA2M_PER_CHANNEL(10)

#define USART3_USART_DMA_TX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH2_PA2M_CFG_BASE)
#define USART3_USART_DMA_TX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH2_PA2M_IRQ_BASE)
#define UDMA_SEL_USART3_USART_DMA_TX                      PA2M_PER_CHANNEL(3)

#define USART3_USART_DMA_RX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH3_PA2M_CFG_BASE)
#define USART3_USART_DMA_RX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH3_PA2M_IRQ_BASE)
#define UDMA_SEL_USART3_USART_DMA_RX                      PA2M_PER_CHANNEL(11)

#define USART4_USART_DMA_TX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH0_PA2M_CFG_BASE)
#define USART4_USART_DMA_TX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH0_PA2M_IRQ_BASE)
#define UDMA_SEL_USART4_USART_DMA_TX                      PA2M_PER_CHANNEL(4)

#define USART4_USART_DMA_RX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH1_PA2M_CFG_BASE)
#define USART4_USART_DMA_RX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH1_PA2M_IRQ_BASE)
#define UDMA_SEL_USART4_USART_DMA_RX                      PA2M_PER_CHANNEL(12)

#define USART5_USART_DMA_TX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH2_PA2M_CFG_BASE)
#define USART5_USART_DMA_TX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH2_PA2M_IRQ_BASE)
#define UDMA_SEL_USART5_USART_DMA_TX                      PA2M_PER_CHANNEL(5)

#define USART5_USART_DMA_RX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH3_PA2M_CFG_BASE)
#define USART5_USART_DMA_RX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH3_PA2M_IRQ_BASE)
#define UDMA_SEL_USART5_USART_DMA_RX                      PA2M_PER_CHANNEL(13)

#define USART6_USART_DMA_TX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH0_PA2M_CFG_BASE)
#define USART6_USART_DMA_TX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH0_PA2M_IRQ_BASE)
#define UDMA_SEL_USART6_USART_DMA_TX                      PA2M_PER_CHANNEL(6)

#define USART6_USART_DMA_RX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH1_PA2M_CFG_BASE)
#define USART6_USART_DMA_RX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH1_PA2M_IRQ_BASE)
#define UDMA_SEL_USART6_USART_DMA_RX                      PA2M_PER_CHANNEL(14)

#define I2C0_I2C_DMA_TX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH2_PA2M_CFG_BASE)
#define I2C0_I2C_DMA_TX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH2_PA2M_IRQ_BASE)
#define UDMA_SEL_I2C0_I2C_DMA_TX                      PA2M_PER_CHANNEL(16)

#define I2C0_I2C_DMA_RX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH3_PA2M_CFG_BASE)
#define I2C0_I2C_DMA_RX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH3_PA2M_IRQ_BASE)
#define UDMA_SEL_I2C0_I2C_DMA_RX                      PA2M_PER_CHANNEL(24)

#define I2C1_I2C_DMA_TX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH4_PA2M_CFG_BASE)
#define I2C1_I2C_DMA_TX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH4_PA2M_IRQ_BASE)
#define UDMA_SEL_I2C1_I2C_DMA_TX                      PA2M_PER_CHANNEL(17)

#define I2C1_I2C_DMA_RX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH5_PA2M_CFG_BASE)
#define I2C1_I2C_DMA_RX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH5_PA2M_IRQ_BASE)
#define UDMA_SEL_I2C1_I2C_DMA_RX                      PA2M_PER_CHANNEL(25)

#define QSPI_XIP0_TX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH2_PA2M_CFG_BASE)
#define QSPI_XIP0_TX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH2_PA2M_IRQ_BASE)
#define UDMA_SEL_QSPI_XIP0_TX_DMA                      PA2M_PER_CHANNEL(18)

#define QSPI_XIP0_RX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH3_PA2M_CFG_BASE)
#define QSPI_XIP0_RX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH3_PA2M_IRQ_BASE)
#define UDMA_SEL_QSPI_XIP0_RX_DMA                      PA2M_PER_CHANNEL(26)

#define QSPI_XIP1_TX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH2_PA2M_CFG_BASE)
#define QSPI_XIP1_TX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH2_PA2M_IRQ_BASE)
#define UDMA_SEL_QSPI_XIP1_TX_DMA                      PA2M_PER_CHANNEL(19)

#define QSPI_XIP1_RX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH3_PA2M_CFG_BASE)
#define QSPI_XIP1_RX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH3_PA2M_IRQ_BASE)
#define UDMA_SEL_QSPI_XIP1_RX_DMA                      PA2M_PER_CHANNEL(27)

#define QSPI_XIP2_TX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH2_PA2M_CFG_BASE)
#define QSPI_XIP2_TX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH2_PA2M_IRQ_BASE)
#define UDMA_SEL_QSPI_XIP2_TX_DMA                      PA2M_PER_CHANNEL(20)

#define QSPI_XIP2_RX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH3_PA2M_CFG_BASE)
#define QSPI_XIP2_RX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH3_PA2M_IRQ_BASE)
#define UDMA_SEL_QSPI_XIP2_RX_DMA                      PA2M_PER_CHANNEL(28)

#define QSPI3_TX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH4_PA2M_CFG_BASE)
#define QSPI3_TX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH4_PA2M_IRQ_BASE)
#define UDMA_SEL_QSPI3_TX_DMA                      PA2M_PER_CHANNEL(23)

#define QSPI3_RX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH5_PA2M_CFG_BASE)
#define QSPI3_RX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH5_PA2M_IRQ_BASE)
#define UDMA_SEL_QSPI3_RX_DMA                      PA2M_PER_CHANNEL(31)

#define SAI0_SAI_0_A_TX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH4_PA2M_CFG_BASE)
#define SAI0_SAI_0_A_TX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH4_PA2M_IRQ_BASE)
#define UDMA_SEL_SAI0_SAI_0_A_TX_DMA                      PA2M_PER_CHANNEL(32)

#define SAI0_SAI_0_A_RX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH12_PA2M_CFG_BASE)
#define SAI0_SAI_0_A_RX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH12_PA2M_IRQ_BASE)
#define UDMA_SEL_SAI0_SAI_0_A_RX_DMA                      PA2M_PER_CHANNEL(100)

#define SAI0_SAI_0_B_TX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH4_PA2M_CFG_BASE)
#define SAI0_SAI_0_B_TX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH4_PA2M_IRQ_BASE)
#define UDMA_SEL_SAI0_SAI_0_B_TX_DMA                      PA2M_PER_CHANNEL(33)

#define SAI0_SAI_0_B_RX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH12_PA2M_CFG_BASE)
#define SAI0_SAI_0_B_RX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH12_PA2M_IRQ_BASE)
#define UDMA_SEL_SAI0_SAI_0_B_RX_DMA                      PA2M_PER_CHANNEL(101)

#define SAI0_SAI_1_A_TX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH4_PA2M_CFG_BASE)
#define SAI0_SAI_1_A_TX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH4_PA2M_IRQ_BASE)
#define UDMA_SEL_SAI0_SAI_1_A_TX_DMA                      PA2M_PER_CHANNEL(34)

#define SAI0_SAI_1_A_RX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH12_PA2M_CFG_BASE)
#define SAI0_SAI_1_A_RX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH12_PA2M_IRQ_BASE)
#define UDMA_SEL_SAI0_SAI_1_A_RX_DMA                      PA2M_PER_CHANNEL(102)

#define SAI0_SAI_1_B_TX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH4_PA2M_CFG_BASE)
#define SAI0_SAI_1_B_TX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH4_PA2M_IRQ_BASE)
#define UDMA_SEL_SAI0_SAI_1_B_TX_DMA                      PA2M_PER_CHANNEL(35)

#define SAI0_SAI_1_B_RX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH12_PA2M_CFG_BASE)
#define SAI0_SAI_1_B_RX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH12_PA2M_IRQ_BASE)
#define UDMA_SEL_SAI0_SAI_1_B_RX_DMA                      PA2M_PER_CHANNEL(103)

#define DAC_CH1_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH2_PA2M_CFG_BASE)
#define DAC_CH1_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH2_PA2M_IRQ_BASE)
#define UDMA_SEL_DAC_CH1_DMA                      PA2M_PER_CHANNEL(21)

#define DAC_CH2_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH3_PA2M_CFG_BASE)
#define DAC_CH2_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH3_PA2M_IRQ_BASE)
#define UDMA_SEL_DAC_CH2_DMA                      PA2M_PER_CHANNEL(29)

#define CORDIC0_DMA_TX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH4_PA2M_CFG_BASE)
#define CORDIC0_DMA_TX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH4_PA2M_IRQ_BASE)
#define UDMA_SEL_CORDIC0_DMA_TX                      PA2M_PER_CHANNEL(36)

#define CORDIC0_DMA_RX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH12_PA2M_CFG_BASE)
#define CORDIC0_DMA_RX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH12_PA2M_IRQ_BASE)
#define UDMA_SEL_CORDIC0_DMA_RX                      PA2M_PER_CHANNEL(97)

#define SWPMI0_DMA_TX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH4_PA2M_CFG_BASE)
#define SWPMI0_DMA_TX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH4_PA2M_IRQ_BASE)
#define UDMA_SEL_SWPMI0_DMA_TX                      PA2M_PER_CHANNEL(37)

#define SWPMI0_DMA_RX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH12_PA2M_CFG_BASE)
#define SWPMI0_DMA_RX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH12_PA2M_IRQ_BASE)
#define UDMA_SEL_SWPMI0_DMA_RX                      PA2M_PER_CHANNEL(98)

#define SPDIFRX0_SPDIFRX_CTRL_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH4_PA2M_CFG_BASE)
#define SPDIFRX0_SPDIFRX_CTRL_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH4_PA2M_IRQ_BASE)
#define UDMA_SEL_SPDIFRX0_SPDIFRX_CTRL_DMA                      PA2M_PER_CHANNEL(38)

#define SPDIFRX0_SPDIFRX_DAT_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH12_PA2M_CFG_BASE)
#define SPDIFRX0_SPDIFRX_DAT_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH12_PA2M_IRQ_BASE)
#define UDMA_SEL_SPDIFRX0_SPDIFRX_DAT_DMA                      PA2M_PER_CHANNEL(99)

#define DFSDM0_DFSDM_DMA0_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH2_PA2M_CFG_BASE)
#define DFSDM0_DFSDM_DMA0_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH2_PA2M_IRQ_BASE)
#define UDMA_SEL_DFSDM0_DFSDM_DMA0                      PA2M_PER_CHANNEL(22)

#define DFSDM0_DFSDM_DMA1_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH3_PA2M_CFG_BASE)
#define DFSDM0_DFSDM_DMA1_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH3_PA2M_IRQ_BASE)
#define UDMA_SEL_DFSDM0_DFSDM_DMA1                      PA2M_PER_CHANNEL(30)

#define DFSDM0_DFSDM_DMA2_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH12_PA2M_CFG_BASE)
#define DFSDM0_DFSDM_DMA2_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH12_PA2M_IRQ_BASE)
#define UDMA_SEL_DFSDM0_DFSDM_DMA2                      PA2M_PER_CHANNEL(96)

#define ADVANCED_TIMER0_COM_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH5_PA2M_CFG_BASE)
#define ADVANCED_TIMER0_COM_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH5_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER0_COM                      PA2M_PER_CHANNEL(40)

#define ADVANCED_TIMER0_TRG_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH6_PA2M_CFG_BASE)
#define ADVANCED_TIMER0_TRG_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH6_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER0_TRG                      PA2M_PER_CHANNEL(48)

#define ADVANCED_TIMER0_UEV_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH7_PA2M_CFG_BASE)
#define ADVANCED_TIMER0_UEV_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH7_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER0_UEV                      PA2M_PER_CHANNEL(56)

#define ADVANCED_TIMER0_CC1_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH8_PA2M_CFG_BASE)
#define ADVANCED_TIMER0_CC1_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH8_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER0_CC1                      PA2M_PER_CHANNEL(64)

#define ADVANCED_TIMER0_CC2_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH9_PA2M_CFG_BASE)
#define ADVANCED_TIMER0_CC2_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH9_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER0_CC2                      PA2M_PER_CHANNEL(72)

#define ADVANCED_TIMER0_CC3_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH10_PA2M_CFG_BASE)
#define ADVANCED_TIMER0_CC3_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH10_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER0_CC3                      PA2M_PER_CHANNEL(80)

#define ADVANCED_TIMER0_CC4_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH11_PA2M_CFG_BASE)
#define ADVANCED_TIMER0_CC4_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH11_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER0_CC4                      PA2M_PER_CHANNEL(88)

#define ADVANCED_TIMER1_COM_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH5_PA2M_CFG_BASE)
#define ADVANCED_TIMER1_COM_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH5_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER1_COM                      PA2M_PER_CHANNEL(41)

#define ADVANCED_TIMER1_TRG_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH6_PA2M_CFG_BASE)
#define ADVANCED_TIMER1_TRG_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH6_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER1_TRG                      PA2M_PER_CHANNEL(49)

#define ADVANCED_TIMER1_UEV_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH7_PA2M_CFG_BASE)
#define ADVANCED_TIMER1_UEV_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH7_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER1_UEV                      PA2M_PER_CHANNEL(57)

#define ADVANCED_TIMER1_CC1_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH8_PA2M_CFG_BASE)
#define ADVANCED_TIMER1_CC1_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH8_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER1_CC1                      PA2M_PER_CHANNEL(65)

#define ADVANCED_TIMER1_CC2_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH9_PA2M_CFG_BASE)
#define ADVANCED_TIMER1_CC2_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH9_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER1_CC2                      PA2M_PER_CHANNEL(73)

#define ADVANCED_TIMER1_CC3_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH10_PA2M_CFG_BASE)
#define ADVANCED_TIMER1_CC3_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH10_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER1_CC3                      PA2M_PER_CHANNEL(81)

#define ADVANCED_TIMER1_CC4_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH11_PA2M_CFG_BASE)
#define ADVANCED_TIMER1_CC4_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH11_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER1_CC4                      PA2M_PER_CHANNEL(89)

#define ADVANCED_TIMER2_COM_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH5_PA2M_CFG_BASE)
#define ADVANCED_TIMER2_COM_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH5_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER2_COM                      PA2M_PER_CHANNEL(42)

#define ADVANCED_TIMER2_TRG_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH6_PA2M_CFG_BASE)
#define ADVANCED_TIMER2_TRG_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH6_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER2_TRG                      PA2M_PER_CHANNEL(50)

#define ADVANCED_TIMER2_UEV_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH7_PA2M_CFG_BASE)
#define ADVANCED_TIMER2_UEV_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH7_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER2_UEV                      PA2M_PER_CHANNEL(58)

#define ADVANCED_TIMER2_CC1_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH8_PA2M_CFG_BASE)
#define ADVANCED_TIMER2_CC1_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH8_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER2_CC1                      PA2M_PER_CHANNEL(66)

#define ADVANCED_TIMER2_CC2_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH9_PA2M_CFG_BASE)
#define ADVANCED_TIMER2_CC2_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH9_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER2_CC2                      PA2M_PER_CHANNEL(74)

#define ADVANCED_TIMER2_CC3_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH10_PA2M_CFG_BASE)
#define ADVANCED_TIMER2_CC3_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH10_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER2_CC3                      PA2M_PER_CHANNEL(82)

#define ADVANCED_TIMER2_CC4_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH11_PA2M_CFG_BASE)
#define ADVANCED_TIMER2_CC4_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH11_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER2_CC4                      PA2M_PER_CHANNEL(90)

#define ADVANCED_TIMER3_COM_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH5_PA2M_CFG_BASE)
#define ADVANCED_TIMER3_COM_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH5_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER3_COM                      PA2M_PER_CHANNEL(43)

#define ADVANCED_TIMER3_TRG_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH6_PA2M_CFG_BASE)
#define ADVANCED_TIMER3_TRG_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH6_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER3_TRG                      PA2M_PER_CHANNEL(51)

#define ADVANCED_TIMER3_UEV_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH7_PA2M_CFG_BASE)
#define ADVANCED_TIMER3_UEV_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH7_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER3_UEV                      PA2M_PER_CHANNEL(59)

#define ADVANCED_TIMER3_CC1_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH8_PA2M_CFG_BASE)
#define ADVANCED_TIMER3_CC1_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH8_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER3_CC1                      PA2M_PER_CHANNEL(67)

#define ADVANCED_TIMER3_CC2_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH9_PA2M_CFG_BASE)
#define ADVANCED_TIMER3_CC2_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH9_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER3_CC2                      PA2M_PER_CHANNEL(75)

#define ADVANCED_TIMER3_CC3_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH10_PA2M_CFG_BASE)
#define ADVANCED_TIMER3_CC3_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH10_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER3_CC3                      PA2M_PER_CHANNEL(83)

#define ADVANCED_TIMER3_CC4_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH11_PA2M_CFG_BASE)
#define ADVANCED_TIMER3_CC4_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH11_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER3_CC4                      PA2M_PER_CHANNEL(91)

#define ADVANCED_TIMER4_COM_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH5_PA2M_CFG_BASE)
#define ADVANCED_TIMER4_COM_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH5_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER4_COM                      PA2M_PER_CHANNEL(44)

#define ADVANCED_TIMER4_TRG_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH6_PA2M_CFG_BASE)
#define ADVANCED_TIMER4_TRG_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH6_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER4_TRG                      PA2M_PER_CHANNEL(52)

#define ADVANCED_TIMER4_UEV_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH7_PA2M_CFG_BASE)
#define ADVANCED_TIMER4_UEV_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH7_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER4_UEV                      PA2M_PER_CHANNEL(60)

#define ADVANCED_TIMER4_CC1_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH8_PA2M_CFG_BASE)
#define ADVANCED_TIMER4_CC1_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH8_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER4_CC1                      PA2M_PER_CHANNEL(68)

#define ADVANCED_TIMER4_CC2_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH9_PA2M_CFG_BASE)
#define ADVANCED_TIMER4_CC2_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH9_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER4_CC2                      PA2M_PER_CHANNEL(76)

#define ADVANCED_TIMER4_CC3_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH10_PA2M_CFG_BASE)
#define ADVANCED_TIMER4_CC3_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH10_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER4_CC3                      PA2M_PER_CHANNEL(84)

#define ADVANCED_TIMER4_CC4_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH11_PA2M_CFG_BASE)
#define ADVANCED_TIMER4_CC4_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH11_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER4_CC4                      PA2M_PER_CHANNEL(92)

#define ADVANCED_TIMER5_COM_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH5_PA2M_CFG_BASE)
#define ADVANCED_TIMER5_COM_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH5_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER5_COM                      PA2M_PER_CHANNEL(45)

#define ADVANCED_TIMER5_TRG_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH6_PA2M_CFG_BASE)
#define ADVANCED_TIMER5_TRG_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH6_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER5_TRG                      PA2M_PER_CHANNEL(53)

#define ADVANCED_TIMER5_UEV_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH7_PA2M_CFG_BASE)
#define ADVANCED_TIMER5_UEV_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH7_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER5_UEV                      PA2M_PER_CHANNEL(61)

#define ADVANCED_TIMER5_CC1_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH8_PA2M_CFG_BASE)
#define ADVANCED_TIMER5_CC1_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH8_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER5_CC1                      PA2M_PER_CHANNEL(69)

#define ADVANCED_TIMER5_CC2_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH9_PA2M_CFG_BASE)
#define ADVANCED_TIMER5_CC2_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH9_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER5_CC2                      PA2M_PER_CHANNEL(77)

#define ADVANCED_TIMER5_CC3_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH10_PA2M_CFG_BASE)
#define ADVANCED_TIMER5_CC3_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH10_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER5_CC3                      PA2M_PER_CHANNEL(85)

#define ADVANCED_TIMER5_CC4_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH11_PA2M_CFG_BASE)
#define ADVANCED_TIMER5_CC4_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH11_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER5_CC4                      PA2M_PER_CHANNEL(93)

#define ADVANCED_TIMER6_COM_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH5_PA2M_CFG_BASE)
#define ADVANCED_TIMER6_COM_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH5_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER6_COM                      PA2M_PER_CHANNEL(46)

#define ADVANCED_TIMER6_TRG_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH6_PA2M_CFG_BASE)
#define ADVANCED_TIMER6_TRG_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH6_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER6_TRG                      PA2M_PER_CHANNEL(54)

#define ADVANCED_TIMER6_UEV_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH7_PA2M_CFG_BASE)
#define ADVANCED_TIMER6_UEV_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH7_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER6_UEV                      PA2M_PER_CHANNEL(62)

#define ADVANCED_TIMER6_CC1_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH8_PA2M_CFG_BASE)
#define ADVANCED_TIMER6_CC1_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH8_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER6_CC1                      PA2M_PER_CHANNEL(70)

#define ADVANCED_TIMER6_CC2_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH9_PA2M_CFG_BASE)
#define ADVANCED_TIMER6_CC2_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH9_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER6_CC2                      PA2M_PER_CHANNEL(78)

#define ADVANCED_TIMER6_CC3_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH10_PA2M_CFG_BASE)
#define ADVANCED_TIMER6_CC3_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH10_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER6_CC3                      PA2M_PER_CHANNEL(86)

#define ADVANCED_TIMER6_CC4_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH11_PA2M_CFG_BASE)
#define ADVANCED_TIMER6_CC4_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH11_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER6_CC4                      PA2M_PER_CHANNEL(94)

#define ADVANCED_TIMER7_COM_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH5_PA2M_CFG_BASE)
#define ADVANCED_TIMER7_COM_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH5_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER7_COM                      PA2M_PER_CHANNEL(47)

#define ADVANCED_TIMER7_TRG_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH6_PA2M_CFG_BASE)
#define ADVANCED_TIMER7_TRG_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH6_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER7_TRG                      PA2M_PER_CHANNEL(55)

#define ADVANCED_TIMER7_UEV_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH7_PA2M_CFG_BASE)
#define ADVANCED_TIMER7_UEV_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH7_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER7_UEV                      PA2M_PER_CHANNEL(63)

#define ADVANCED_TIMER7_CC1_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH8_PA2M_CFG_BASE)
#define ADVANCED_TIMER7_CC1_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH8_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER7_CC1                      PA2M_PER_CHANNEL(71)

#define ADVANCED_TIMER7_CC2_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH9_PA2M_CFG_BASE)
#define ADVANCED_TIMER7_CC2_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH9_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER7_CC2                      PA2M_PER_CHANNEL(79)

#define ADVANCED_TIMER7_CC3_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH10_PA2M_CFG_BASE)
#define ADVANCED_TIMER7_CC3_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH10_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER7_CC3                      PA2M_PER_CHANNEL(87)

#define ADVANCED_TIMER7_CC4_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA0_CH11_PA2M_CFG_BASE)
#define ADVANCED_TIMER7_CC4_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA0_CH11_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER7_CC4                      PA2M_PER_CHANNEL(95)

/******************** acc_udma1 infomation ********************/

#define USART7_USART_DMA_TX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH3_PA2M_CFG_BASE)
#define USART7_USART_DMA_TX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH3_PA2M_IRQ_BASE)
#define UDMA_SEL_USART7_USART_DMA_TX                      PA2M_PER_CHANNEL(14)

#define USART7_USART_DMA_RX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH9_PA2M_CFG_BASE)
#define USART7_USART_DMA_RX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH9_PA2M_IRQ_BASE)
#define UDMA_SEL_USART7_USART_DMA_RX                      PA2M_PER_CHANNEL(91)

#define USART8_USART_DMA_TX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH0_PA2M_CFG_BASE)
#define USART8_USART_DMA_TX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH0_PA2M_IRQ_BASE)
#define UDMA_SEL_USART8_USART_DMA_TX                      PA2M_PER_CHANNEL(0)

#define USART8_USART_DMA_RX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH1_PA2M_CFG_BASE)
#define USART8_USART_DMA_RX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH1_PA2M_IRQ_BASE)
#define UDMA_SEL_USART8_USART_DMA_RX                      PA2M_PER_CHANNEL(8)

#define USART9_USART_DMA_TX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH2_PA2M_CFG_BASE)
#define USART9_USART_DMA_TX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH2_PA2M_IRQ_BASE)
#define UDMA_SEL_USART9_USART_DMA_TX                      PA2M_PER_CHANNEL(1)

#define USART9_USART_DMA_RX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH3_PA2M_CFG_BASE)
#define USART9_USART_DMA_RX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH3_PA2M_IRQ_BASE)
#define UDMA_SEL_USART9_USART_DMA_RX                      PA2M_PER_CHANNEL(9)

#define USART10_USART_DMA_TX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH0_PA2M_CFG_BASE)
#define USART10_USART_DMA_TX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH0_PA2M_IRQ_BASE)
#define UDMA_SEL_USART10_USART_DMA_TX                      PA2M_PER_CHANNEL(2)

#define USART10_USART_DMA_RX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH1_PA2M_CFG_BASE)
#define USART10_USART_DMA_RX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH1_PA2M_IRQ_BASE)
#define UDMA_SEL_USART10_USART_DMA_RX                      PA2M_PER_CHANNEL(10)

#define USART11_USART_DMA_TX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH2_PA2M_CFG_BASE)
#define USART11_USART_DMA_TX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH2_PA2M_IRQ_BASE)
#define UDMA_SEL_USART11_USART_DMA_TX                      PA2M_PER_CHANNEL(3)

#define USART11_USART_DMA_RX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH3_PA2M_CFG_BASE)
#define USART11_USART_DMA_RX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH3_PA2M_IRQ_BASE)
#define UDMA_SEL_USART11_USART_DMA_RX                      PA2M_PER_CHANNEL(11)

#define USART12_USART_DMA_TX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH0_PA2M_CFG_BASE)
#define USART12_USART_DMA_TX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH0_PA2M_IRQ_BASE)
#define UDMA_SEL_USART12_USART_DMA_TX                      PA2M_PER_CHANNEL(4)

#define USART12_USART_DMA_RX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH1_PA2M_CFG_BASE)
#define USART12_USART_DMA_RX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH1_PA2M_IRQ_BASE)
#define UDMA_SEL_USART12_USART_DMA_RX                      PA2M_PER_CHANNEL(12)

#define I2C2_I2C_DMA_TX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH0_PA2M_CFG_BASE)
#define I2C2_I2C_DMA_TX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH0_PA2M_IRQ_BASE)
#define UDMA_SEL_I2C2_I2C_DMA_TX                      PA2M_PER_CHANNEL(5)

#define I2C2_I2C_DMA_RX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH1_PA2M_CFG_BASE)
#define I2C2_I2C_DMA_RX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH1_PA2M_IRQ_BASE)
#define UDMA_SEL_I2C2_I2C_DMA_RX                      PA2M_PER_CHANNEL(13)

#define I2C3_I2C_DMA_TX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH2_PA2M_CFG_BASE)
#define I2C3_I2C_DMA_TX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH2_PA2M_IRQ_BASE)
#define UDMA_SEL_I2C3_I2C_DMA_TX                      PA2M_PER_CHANNEL(6)

#define I2C3_I2C_DMA_RX_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH9_PA2M_CFG_BASE)
#define I2C3_I2C_DMA_RX_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH9_PA2M_IRQ_BASE)
#define UDMA_SEL_I2C3_I2C_DMA_RX                      PA2M_PER_CHANNEL(90)

#define QSPI4_TX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH0_PA2M_CFG_BASE)
#define QSPI4_TX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH0_PA2M_IRQ_BASE)
#define UDMA_SEL_QSPI4_TX_DMA                      PA2M_PER_CHANNEL(7)

#define QSPI4_RX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH1_PA2M_CFG_BASE)
#define QSPI4_RX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH1_PA2M_IRQ_BASE)
#define UDMA_SEL_QSPI4_RX_DMA                      PA2M_PER_CHANNEL(15)

#define QSPI5_TX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH4_PA2M_CFG_BASE)
#define QSPI5_TX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH4_PA2M_IRQ_BASE)
#define UDMA_SEL_QSPI5_TX_DMA                      PA2M_PER_CHANNEL(16)

#define QSPI5_RX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH5_PA2M_CFG_BASE)
#define QSPI5_RX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH5_PA2M_IRQ_BASE)
#define UDMA_SEL_QSPI5_RX_DMA                      PA2M_PER_CHANNEL(24)

#define QSPI6_TX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH2_PA2M_CFG_BASE)
#define QSPI6_TX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH2_PA2M_IRQ_BASE)
#define UDMA_SEL_QSPI6_TX_DMA                      PA2M_PER_CHANNEL(17)

#define QSPI6_RX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH3_PA2M_CFG_BASE)
#define QSPI6_RX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH3_PA2M_IRQ_BASE)
#define UDMA_SEL_QSPI6_RX_DMA                      PA2M_PER_CHANNEL(25)

#define SAI0_SAI_2_A_TX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH2_PA2M_CFG_BASE)
#define SAI0_SAI_2_A_TX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH2_PA2M_IRQ_BASE)
#define UDMA_SEL_SAI0_SAI_2_A_TX_DMA                      PA2M_PER_CHANNEL(18)

#define SAI0_SAI_2_A_RX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH3_PA2M_CFG_BASE)
#define SAI0_SAI_2_A_RX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH3_PA2M_IRQ_BASE)
#define UDMA_SEL_SAI0_SAI_2_A_RX_DMA                      PA2M_PER_CHANNEL(26)

#define SAI0_SAI_2_B_TX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH2_PA2M_CFG_BASE)
#define SAI0_SAI_2_B_TX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH2_PA2M_IRQ_BASE)
#define UDMA_SEL_SAI0_SAI_2_B_TX_DMA                      PA2M_PER_CHANNEL(19)

#define SAI0_SAI_2_B_RX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH3_PA2M_CFG_BASE)
#define SAI0_SAI_2_B_RX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH3_PA2M_IRQ_BASE)
#define UDMA_SEL_SAI0_SAI_2_B_RX_DMA                      PA2M_PER_CHANNEL(27)

#define SAI0_SAI_3_A_TX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH2_PA2M_CFG_BASE)
#define SAI0_SAI_3_A_TX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH2_PA2M_IRQ_BASE)
#define UDMA_SEL_SAI0_SAI_3_A_TX_DMA                      PA2M_PER_CHANNEL(20)

#define SAI0_SAI_3_A_RX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH3_PA2M_CFG_BASE)
#define SAI0_SAI_3_A_RX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH3_PA2M_IRQ_BASE)
#define UDMA_SEL_SAI0_SAI_3_A_RX_DMA                      PA2M_PER_CHANNEL(28)

#define SAI0_SAI_3_B_TX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH2_PA2M_CFG_BASE)
#define SAI0_SAI_3_B_TX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH2_PA2M_IRQ_BASE)
#define UDMA_SEL_SAI0_SAI_3_B_TX_DMA                      PA2M_PER_CHANNEL(21)

#define SAI0_SAI_3_B_RX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH3_PA2M_CFG_BASE)
#define SAI0_SAI_3_B_RX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH3_PA2M_IRQ_BASE)
#define UDMA_SEL_SAI0_SAI_3_B_RX_DMA                      PA2M_PER_CHANNEL(29)

#define ADC_DMA_ADC0_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH2_PA2M_CFG_BASE)
#define ADC_DMA_ADC0_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH2_PA2M_IRQ_BASE)
#define UDMA_SEL_ADC_DMA_ADC0                      PA2M_PER_CHANNEL(22)

#define ADC_DMA_ADC1_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH3_PA2M_CFG_BASE)
#define ADC_DMA_ADC1_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH3_PA2M_IRQ_BASE)
#define UDMA_SEL_ADC_DMA_ADC1                      PA2M_PER_CHANNEL(30)

#define ADC_DMA_ADC2_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH2_PA2M_CFG_BASE)
#define ADC_DMA_ADC2_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH2_PA2M_IRQ_BASE)
#define UDMA_SEL_ADC_DMA_ADC2                      PA2M_PER_CHANNEL(23)

#define DFSDM0_DFSDM_DMA3_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH3_PA2M_CFG_BASE)
#define DFSDM0_DFSDM_DMA3_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH3_PA2M_IRQ_BASE)
#define UDMA_SEL_DFSDM0_DFSDM_DMA3                      PA2M_PER_CHANNEL(31)

#define DFSDM0_DFSDM_DMA4_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH11_PA2M_CFG_BASE)
#define DFSDM0_DFSDM_DMA4_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH11_PA2M_IRQ_BASE)
#define UDMA_SEL_DFSDM0_DFSDM_DMA4                      PA2M_PER_CHANNEL(92)

#define DFSDM0_DFSDM_DMA5_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH11_PA2M_CFG_BASE)
#define DFSDM0_DFSDM_DMA5_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH11_PA2M_IRQ_BASE)
#define UDMA_SEL_DFSDM0_DFSDM_DMA5                      PA2M_PER_CHANNEL(93)

#define ADVANCED_TIMER8_COM_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH4_PA2M_CFG_BASE)
#define ADVANCED_TIMER8_COM_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH4_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER8_COM                      PA2M_PER_CHANNEL(32)

#define ADVANCED_TIMER8_TRG_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH5_PA2M_CFG_BASE)
#define ADVANCED_TIMER8_TRG_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH5_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER8_TRG                      PA2M_PER_CHANNEL(40)

#define ADVANCED_TIMER8_UEV_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH6_PA2M_CFG_BASE)
#define ADVANCED_TIMER8_UEV_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH6_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER8_UEV                      PA2M_PER_CHANNEL(48)

#define ADVANCED_TIMER8_CC1_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH7_PA2M_CFG_BASE)
#define ADVANCED_TIMER8_CC1_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH7_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER8_CC1                      PA2M_PER_CHANNEL(56)

#define ADVANCED_TIMER8_CC2_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH8_PA2M_CFG_BASE)
#define ADVANCED_TIMER8_CC2_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH8_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER8_CC2                      PA2M_PER_CHANNEL(64)

#define ADVANCED_TIMER8_CC3_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH9_PA2M_CFG_BASE)
#define ADVANCED_TIMER8_CC3_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH9_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER8_CC3                      PA2M_PER_CHANNEL(72)

#define ADVANCED_TIMER8_CC4_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH10_PA2M_CFG_BASE)
#define ADVANCED_TIMER8_CC4_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH10_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER8_CC4                      PA2M_PER_CHANNEL(80)

#define ADVANCED_TIMER9_COM_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH4_PA2M_CFG_BASE)
#define ADVANCED_TIMER9_COM_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH4_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER9_COM                      PA2M_PER_CHANNEL(33)

#define ADVANCED_TIMER9_TRG_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH5_PA2M_CFG_BASE)
#define ADVANCED_TIMER9_TRG_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH5_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER9_TRG                      PA2M_PER_CHANNEL(41)

#define ADVANCED_TIMER9_UEV_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH6_PA2M_CFG_BASE)
#define ADVANCED_TIMER9_UEV_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH6_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER9_UEV                      PA2M_PER_CHANNEL(49)

#define ADVANCED_TIMER9_CC1_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH7_PA2M_CFG_BASE)
#define ADVANCED_TIMER9_CC1_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH7_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER9_CC1                      PA2M_PER_CHANNEL(57)

#define ADVANCED_TIMER9_CC2_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH8_PA2M_CFG_BASE)
#define ADVANCED_TIMER9_CC2_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH8_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER9_CC2                      PA2M_PER_CHANNEL(65)

#define ADVANCED_TIMER9_CC3_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH9_PA2M_CFG_BASE)
#define ADVANCED_TIMER9_CC3_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH9_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER9_CC3                      PA2M_PER_CHANNEL(73)

#define ADVANCED_TIMER9_CC4_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH10_PA2M_CFG_BASE)
#define ADVANCED_TIMER9_CC4_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH10_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER9_CC4                      PA2M_PER_CHANNEL(81)

#define ADVANCED_TIMER10_COM_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH4_PA2M_CFG_BASE)
#define ADVANCED_TIMER10_COM_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH4_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER10_COM                      PA2M_PER_CHANNEL(34)

#define ADVANCED_TIMER10_TRG_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH5_PA2M_CFG_BASE)
#define ADVANCED_TIMER10_TRG_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH5_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER10_TRG                      PA2M_PER_CHANNEL(42)

#define ADVANCED_TIMER10_UEV_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH6_PA2M_CFG_BASE)
#define ADVANCED_TIMER10_UEV_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH6_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER10_UEV                      PA2M_PER_CHANNEL(50)

#define ADVANCED_TIMER10_CC1_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH7_PA2M_CFG_BASE)
#define ADVANCED_TIMER10_CC1_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH7_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER10_CC1                      PA2M_PER_CHANNEL(58)

#define ADVANCED_TIMER10_CC2_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH8_PA2M_CFG_BASE)
#define ADVANCED_TIMER10_CC2_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH8_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER10_CC2                      PA2M_PER_CHANNEL(66)

#define ADVANCED_TIMER10_CC3_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH9_PA2M_CFG_BASE)
#define ADVANCED_TIMER10_CC3_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH9_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER10_CC3                      PA2M_PER_CHANNEL(74)

#define ADVANCED_TIMER10_CC4_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH10_PA2M_CFG_BASE)
#define ADVANCED_TIMER10_CC4_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH10_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER10_CC4                      PA2M_PER_CHANNEL(82)

#define ADVANCED_TIMER11_COM_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH4_PA2M_CFG_BASE)
#define ADVANCED_TIMER11_COM_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH4_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER11_COM                      PA2M_PER_CHANNEL(35)

#define ADVANCED_TIMER11_TRG_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH5_PA2M_CFG_BASE)
#define ADVANCED_TIMER11_TRG_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH5_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER11_TRG                      PA2M_PER_CHANNEL(43)

#define ADVANCED_TIMER11_UEV_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH6_PA2M_CFG_BASE)
#define ADVANCED_TIMER11_UEV_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH6_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER11_UEV                      PA2M_PER_CHANNEL(51)

#define ADVANCED_TIMER11_CC1_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH7_PA2M_CFG_BASE)
#define ADVANCED_TIMER11_CC1_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH7_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER11_CC1                      PA2M_PER_CHANNEL(59)

#define ADVANCED_TIMER11_CC2_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH8_PA2M_CFG_BASE)
#define ADVANCED_TIMER11_CC2_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH8_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER11_CC2                      PA2M_PER_CHANNEL(67)

#define ADVANCED_TIMER11_CC3_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH9_PA2M_CFG_BASE)
#define ADVANCED_TIMER11_CC3_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH9_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER11_CC3                      PA2M_PER_CHANNEL(75)

#define ADVANCED_TIMER11_CC4_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH10_PA2M_CFG_BASE)
#define ADVANCED_TIMER11_CC4_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH10_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER11_CC4                      PA2M_PER_CHANNEL(83)

#define ADVANCED_TIMER12_COM_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH4_PA2M_CFG_BASE)
#define ADVANCED_TIMER12_COM_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH4_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER12_COM                      PA2M_PER_CHANNEL(36)

#define ADVANCED_TIMER12_TRG_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH5_PA2M_CFG_BASE)
#define ADVANCED_TIMER12_TRG_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH5_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER12_TRG                      PA2M_PER_CHANNEL(44)

#define ADVANCED_TIMER12_UEV_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH6_PA2M_CFG_BASE)
#define ADVANCED_TIMER12_UEV_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH6_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER12_UEV                      PA2M_PER_CHANNEL(52)

#define ADVANCED_TIMER12_CC1_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH7_PA2M_CFG_BASE)
#define ADVANCED_TIMER12_CC1_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH7_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER12_CC1                      PA2M_PER_CHANNEL(60)

#define ADVANCED_TIMER12_CC2_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH8_PA2M_CFG_BASE)
#define ADVANCED_TIMER12_CC2_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH8_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER12_CC2                      PA2M_PER_CHANNEL(68)

#define ADVANCED_TIMER12_CC3_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH9_PA2M_CFG_BASE)
#define ADVANCED_TIMER12_CC3_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH9_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER12_CC3                      PA2M_PER_CHANNEL(76)

#define ADVANCED_TIMER12_CC4_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH10_PA2M_CFG_BASE)
#define ADVANCED_TIMER12_CC4_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH10_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER12_CC4                      PA2M_PER_CHANNEL(84)

#define ADVANCED_TIMER13_COM_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH4_PA2M_CFG_BASE)
#define ADVANCED_TIMER13_COM_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH4_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER13_COM                      PA2M_PER_CHANNEL(37)

#define ADVANCED_TIMER13_TRG_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH5_PA2M_CFG_BASE)
#define ADVANCED_TIMER13_TRG_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH5_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER13_TRG                      PA2M_PER_CHANNEL(45)

#define ADVANCED_TIMER13_UEV_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH6_PA2M_CFG_BASE)
#define ADVANCED_TIMER13_UEV_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH6_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER13_UEV                      PA2M_PER_CHANNEL(53)

#define ADVANCED_TIMER13_CC1_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH7_PA2M_CFG_BASE)
#define ADVANCED_TIMER13_CC1_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH7_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER13_CC1                      PA2M_PER_CHANNEL(61)

#define ADVANCED_TIMER13_CC2_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH8_PA2M_CFG_BASE)
#define ADVANCED_TIMER13_CC2_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH8_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER13_CC2                      PA2M_PER_CHANNEL(69)

#define ADVANCED_TIMER13_CC3_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH9_PA2M_CFG_BASE)
#define ADVANCED_TIMER13_CC3_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH9_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER13_CC3                      PA2M_PER_CHANNEL(77)

#define ADVANCED_TIMER13_CC4_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH10_PA2M_CFG_BASE)
#define ADVANCED_TIMER13_CC4_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH10_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER13_CC4                      PA2M_PER_CHANNEL(85)

#define ADVANCED_TIMER14_COM_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH4_PA2M_CFG_BASE)
#define ADVANCED_TIMER14_COM_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH4_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER14_COM                      PA2M_PER_CHANNEL(38)

#define ADVANCED_TIMER14_TRG_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH5_PA2M_CFG_BASE)
#define ADVANCED_TIMER14_TRG_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH5_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER14_TRG                      PA2M_PER_CHANNEL(46)

#define ADVANCED_TIMER14_UEV_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH6_PA2M_CFG_BASE)
#define ADVANCED_TIMER14_UEV_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH6_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER14_UEV                      PA2M_PER_CHANNEL(54)

#define ADVANCED_TIMER14_CC1_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH7_PA2M_CFG_BASE)
#define ADVANCED_TIMER14_CC1_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH7_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER14_CC1                      PA2M_PER_CHANNEL(62)

#define ADVANCED_TIMER14_CC2_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH8_PA2M_CFG_BASE)
#define ADVANCED_TIMER14_CC2_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH8_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER14_CC2                      PA2M_PER_CHANNEL(70)

#define ADVANCED_TIMER14_CC3_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH9_PA2M_CFG_BASE)
#define ADVANCED_TIMER14_CC3_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH9_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER14_CC3                      PA2M_PER_CHANNEL(78)

#define ADVANCED_TIMER14_CC4_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH10_PA2M_CFG_BASE)
#define ADVANCED_TIMER14_CC4_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH10_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER14_CC4                      PA2M_PER_CHANNEL(86)

#define ADVANCED_TIMER15_COM_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH4_PA2M_CFG_BASE)
#define ADVANCED_TIMER15_COM_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH4_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER15_COM                      PA2M_PER_CHANNEL(39)

#define ADVANCED_TIMER15_TRG_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH5_PA2M_CFG_BASE)
#define ADVANCED_TIMER15_TRG_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH5_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER15_TRG                      PA2M_PER_CHANNEL(47)

#define ADVANCED_TIMER15_UEV_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH6_PA2M_CFG_BASE)
#define ADVANCED_TIMER15_UEV_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH6_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER15_UEV                      PA2M_PER_CHANNEL(55)

#define ADVANCED_TIMER15_CC1_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH7_PA2M_CFG_BASE)
#define ADVANCED_TIMER15_CC1_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH7_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER15_CC1                      PA2M_PER_CHANNEL(63)

#define ADVANCED_TIMER15_CC2_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH8_PA2M_CFG_BASE)
#define ADVANCED_TIMER15_CC2_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH8_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER15_CC2                      PA2M_PER_CHANNEL(71)

#define ADVANCED_TIMER15_CC3_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH9_PA2M_CFG_BASE)
#define ADVANCED_TIMER15_CC3_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH9_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER15_CC3                      PA2M_PER_CHANNEL(79)

#define ADVANCED_TIMER15_CC4_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) ACC_UDMA1_CH10_PA2M_CFG_BASE)
#define ADVANCED_TIMER15_CC4_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) ACC_UDMA1_CH10_PA2M_IRQ_BASE)
#define UDMA_SEL_ADVANCED_TIMER15_CC4                      PA2M_PER_CHANNEL(87)

/******************** flt_macc_udma infomation ********************/

#define FLT_MACC0_DMA_XWACK_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) FLT_MACC_UDMA_CH0_PA2M_CFG_BASE)
#define FLT_MACC0_DMA_XWACK_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) FLT_MACC_UDMA_CH0_PA2M_IRQ_BASE)
#define UDMA_SEL_FLT_MACC0_DMA_XWACK                      PA2M_PER_CHANNEL(0)

#define FLT_MACC0_DMA_RACK_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) FLT_MACC_UDMA_CH1_PA2M_CFG_BASE)
#define FLT_MACC0_DMA_RACK_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) FLT_MACC_UDMA_CH1_PA2M_IRQ_BASE)
#define UDMA_SEL_FLT_MACC0_DMA_RACK                      PA2M_PER_CHANNEL(8)

#define DCMI0_PSSI_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) FLT_MACC_UDMA_CH2_PA2M_CFG_BASE)
#define DCMI0_PSSI_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) FLT_MACC_UDMA_CH2_PA2M_IRQ_BASE)
#define UDMA_SEL_DCMI0_PSSI_DMA                      PA2M_PER_CHANNEL(16)

/******************** hsm_udma infomation ********************/

#define CRYP0_TX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) HSM_UDMA_CH0_PA2M_CFG_BASE)
#define CRYP0_TX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) HSM_UDMA_CH0_PA2M_IRQ_BASE)
#define UDMA_SEL_CRYP0_TX_DMA                      PA2M_PER_CHANNEL(0)

#define CRYP0_RX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) HSM_UDMA_CH1_PA2M_CFG_BASE)
#define CRYP0_RX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) HSM_UDMA_CH1_PA2M_IRQ_BASE)
#define UDMA_SEL_CRYP0_RX_DMA                      PA2M_PER_CHANNEL(8)

#define HASH0_TX_DMA_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) HSM_UDMA_CH2_PA2M_CFG_BASE)
#define HASH0_TX_DMA_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) HSM_UDMA_CH2_PA2M_IRQ_BASE)
#define UDMA_SEL_HASH0_TX_DMA                      PA2M_PER_CHANNEL(16)

#define BASIC_TIMER0_I_DMA_CH                        ((UDMA_PA_CHxCfg_TypeDef *) HSM_UDMA_CH3_PA2M_CFG_BASE)
#define BASIC_TIMER0_I_DMA_IRQ                       ((UDMA_PA_CHx_IRQ_TypeDef *) HSM_UDMA_CH3_PA2M_IRQ_BASE)
#define UDMA_SEL_BASIC_TIMER0_I                      PA2M_PER_CHANNEL(24)

/**
  * @}
  */

#define ILM_LOCAL_BASE (0xf98100000U)
#define ILM_SIZE_IN_BYTE (0x8000U)
#define DLM_LOCAL_BASE (0xf98108000U)
#define DLM_SIZE_IN_BYTE (0x8000U)

#define ILM_SYSTEM_BASE (0xf98100000U)
#define DLM_SYSTEM_BASE (0xf98100000U+0x8000U)

#define ADDRESS_IN_ILM(address)     ((ILM_LOCAL_BASE) <= (address)) &&     ((ILM_LOCAL_BASE + ILM_SIZE_IN_BYTE) > (address))
#define ADDRESS_IN_DLM(address)     ((DLM_LOCAL_BASE) <= (address)) &&     ((DLM_LOCAL_BASE + DLM_SIZE_IN_BYTE) > (address))
#define ADDRESS_IN_DLM_SYSTEM(address)     ((DLM_SYSTEM_BASE) <= (address)) &&     ((DLM_SYSTEM_BASE + DLM_SIZE_IN_BYTE) > (address))

#define ADDRESS_IN_ILM_SYSTEM(address)     ((ILM_SYSTEM_BASE) <= (address)) &&     ((ILM_SYSTEM_BASE + ILM_SIZE_IN_BYTE) > (address))
#define ADDRESS_IN_DLM_SYSTEM(address)     ((DLM_SYSTEM_BASE) <= (address)) &&     ((DLM_SYSTEM_BASE + DLM_SIZE_IN_BYTE) > (address))

#define SMP_DLM_TO_SYSTEM(core_id,address)     (DLM_SYSTEM_BASE + (address) - (DLM_LOCAL_BASE)+ (core_id*__SMP_DMA_ADDR_OFFSET))
#define SMP_ILM_TO_SYSTEM(core_id,address)     (ILM_SYSTEM_BASE + (address) - (ILM_LOCAL_BASE)+ (core_id*__SMP_DMA_ADDR_OFFSET))

#define DLM_TO_SYSTEM(address)     (DLM_SYSTEM_BASE + (address) - (DLM_LOCAL_BASE))
#define ILM_TO_SYSTEM(address)     (ILM_SYSTEM_BASE + (address) - (ILM_LOCAL_BASE))
#define SYSTEM_TO_DLM(address)     ((address) - DLM_SYSTEM_BASE + (DLM_LOCAL_BASE))
#define SYSTEM_TO_ILM(address)     ((address) - ILM_SYSTEM_BASE + (ILM_LOCAL_BASE))

#define ADDR_CHECK(addr,uplimit,lowlimit)   ((uint32_t)(addr)<=(uint32_t)(uplimit))&&((uint32_t)(addr)>=(uint32_t)(lowlimit))
#define DLM_ADDR_CHECK(addr)                 ADDR_CHECK(addr,ONCHIP_DLM_BASE+ONCHIP_DLM_SIZE,ONCHIP_DLM_BASE)
#if defined(__SMP_DMA_ADDR_OFFSET) && __SMP_DMA_ADDR_OFFSET>0
#define CAL_ADDR(addr)    ( ADDRESS_IN_ILM(addr) ? SMP_ILM_TO_SYSTEM((__get_hart_id() & CFG_SOC_LOCAL_HARTID_MASK),addr) : ADDRESS_IN_DLM(addr) ? SMP_ILM_TO_SYSTEM((__get_hart_id() & CFG_SOC_LOCAL_HARTID_MASK),addr) : addr )
#define CAL_ADDR_LO(addr)   (ADDR32((CAL_ADDR(ADDR64(addr))&0xFFFFFFFF)))
#define CAL_ADDR_HI(addr)   (ADDR32(((CAL_ADDR(ADDR64(addr)))>>32)&0xFFFFFFFF))
#else
#define CAL_ADDR(addr)    ( ADDRESS_IN_ILM(addr) ? ILM_TO_SYSTEM(addr) : ADDRESS_IN_DLM(addr) ? DLM_TO_SYSTEM(addr):addr)
#define CAL_ADDR_LO(addr)   (ADDR32((CAL_ADDR(ADDR64(addr))&0xFFFFFFFF)))
#define CAL_ADDR_HI(addr)   (ADDR32(((CAL_ADDR(ADDR64(addr)))>>32)&0xFFFFFFFF))
#endif

#define SOC_ADDRESS_HIGH_VALID            1
/* attribute data into no cache ram */
#define NOCACHE_RAM_SECTION __attribute__((section(".noncacheable")))

/*=============================================================*/
#define    USE_USART_V3_0_0
#define UNUSED(x)                           ((void)(x))
/* Macros for Bit Operations */
#define _REG8P(p, i)                        ((volatile uint8_t *) ((uintptr_t)((p) + (i))))
#define _REG16P(p, i)                       ((volatile uint16_t *) ((uintptr_t)((p) + (i))))
#define _REG32P(p, i)                       ((volatile uint32_t *) ((uintptr_t)((p) + (i))))
#define _REG64P(p, i)                       ((volatile uint64_t *) ((uintptr_t)((p) + (i))))
#define _REG8(p, i)                         (*(_REG8P(p, i)))
#define _REG16(p, i)                        (*(_REG16P(p, i)))
#define _REG32(p, i)                        (*(_REG32P(p, i)))
#define _REG64(p, i)                        (*(_REG64P(p, i)))
#define REG8(addr)                          _REG8((addr), 0)
#define REG16(addr)                         _REG16((addr), 0)
#define REG32(addr)                         _REG32((addr), 0)
#define REG64(addr)                         _REG64((addr), 0)

/* Macros for Bit Operations */
#if __riscv_xlen == 32
#define BITMASK_MAX                         0xFFFFFFFFUL
#define BITOFS_MAX                          31
#else
#define BITMASK_MAX                         0xFFFFFFFFFFFFFFFFULL
#define BITOFS_MAX                          63
#endif

#define BIT(ofs)                            (0x1UL << (ofs))
#define BITS(start, end)                    ((BITMASK_MAX) << (start) & (BITMASK_MAX) >> (BITOFS_MAX - (end)))

#define SET_VAL(regval, start, end,val)     ((regval) |= (val<<start)&(BITS((start), (end))))
#define GET_BIT(regval, bitofs)             (((regval) >> (bitofs)) & 0x1)
#define SET_BIT(regval, bitofs)             ((regval) |= BIT(bitofs))
#define CLR_BIT(regval, bitofs)             ((regval) &= (~BIT(bitofs)))
#define FLIP_BIT(regval, bitofs)            ((regval) ^= BIT(bitofs))
#define WRITE_BIT(regval, bitofs, val)      CLR_BIT(regval, bitofs); ((regval) |= ((val) << bitofs) & BIT(bitofs))
#define CHECK_BIT(regval, bitofs)           (!!((regval) & (0x1UL<<(bitofs))))
#define GET_BITS(regval, start, end)        (((regval) & BITS((start), (end))) >> (start))
#define SET_BITS(regval, start, end)        ((regval) |= BITS((start), (end)))
#define CLR_BITS(regval, start, end)        ((regval) &= (~BITS((start), (end))))
#define FLIP_BITS(regval, start, end)       ((regval) ^= BITS((start), (end)))
#define CHECK_BITS_ALL(regval, start, end)  (!((~(regval)) & BITS((start), (end))))
#define CHECK_BITS_ANY(regval, start, end)  ((regval) & BITS((start), (end)))
#define WRITE_BITS(regval, start, end, val) CLR_BITS(regval, start, end); ((regval) |= ((val) << start) & BITS((start), (end)))
#define BITMASK_SET(regval, mask)           ((regval) |= (mask))
#define BITMASK_CLR(regval, mask)           ((regval) &= (~(mask)))
#define BITMASK_FLIP(regval, mask)          ((regval) ^= (mask))
#define BITMASK_CHECK_ALL(regval, mask)     (!((~(regval)) & (mask)))
#define BITMASK_CHECK_ANY(regval, mask)     ((regval) & (mask))

#define ADDR8(addr)                         ((uint8_t)(uintptr_t)(addr))
#define ADDR16(addr)                        ((uint16_t)(uintptr_t)(addr))
#define ADDR32(addr)                        ((uint32_t)(uintptr_t)(addr))
#define ADDR64(addr)                        ((uint64_t)(uintptr_t)(addr))
#define ADDR8P(addr)                        ((uint8_t *)(uintptr_t)(addr))
#define ADDR16P(addr)                       ((uint16_t *)(uintptr_t)(addr))
#define ADDR32P(addr)                       ((uint32_t *)(uintptr_t)(addr))
#define ADDR64P(addr)                       ((uint64_t *)(uintptr_t)(addr))

extern uint32_t get_cpu_freq(void);
extern void delay_1ms(uint32_t count);
extern void simulation_pass(void);
extern void simulation_fail(void);
extern void simulation_check(void);
extern void do_check(void);
/** @} */ /* End of group Nuclei */

#ifdef __cplusplus
}
#endif

#endif  /* __t0H__ */
