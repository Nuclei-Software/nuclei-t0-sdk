#ifndef _T0_USB_TOP_H_
#define _T0_USB_TOP_H_
/**
 * @file    t0_usb_top.h
 * @brief   This file contains all the functions prototypes for the usb_top firmware
 */
#include "t0.h"
#ifdef __cplusplus
extern "C" {
#endif

#define USB_TOP_USB_CFG0_OFFSET                                           0x0 /*!< USB Configure0 Register */
#define USB_TOP_USB_CFG1_OFFSET                                           0x4 /*!< USB Configure1 Register */
#define USB_TOP_USB_CFG2_OFFSET                                           0x8 /*!< USB Configure2 Register */
#define USB_TOP_USB_CFG3_OFFSET                                           0xc /*!< USB Configure3 Register */
#define USB_TOP_USB_CFG4_OFFSET                                           0x10 /*!< USB Configure4 Register */
#define USB_TOP_USB_CFG5_OFFSET                                           0x14 /*!< USB Configure5 Register */
#define USB_TOP_USB_ANA_STATUS_OFFSET                                     0x1c /*!< USB Analog Status Register */

 /* ===== USB TOP USB_CFG0 Register definition ===== */
#define USB_TOP_USB_CFG0_AUTORSMENB0                  BIT(0)                                      /*!< N/A */
#define USB_TOP_USB_CFG0_AUTORSMENB0_OFS              0U                                          /*!< USB TOP USB CFG0: AUTORSMENB0 Bit Offset */
#define USB_TOP_USB_CFG0_AUTORSMENB0_VAL(regval)          (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB TOP USB CFG0: AUTORSMENB0 Bit Value */
#define USB_TOP_USB_CFG0_BYPASSDMDATA0                BIT(1)                                      /*!< N/A */
#define USB_TOP_USB_CFG0_BYPASSDMDATA0_OFS            1U                                          /*!< USB TOP USB CFG0: BYPASSDMDATA0 Bit Offset */
#define USB_TOP_USB_CFG0_BYPASSDMDATA0_VAL(regval)        (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB TOP USB CFG0: BYPASSDMDATA0 Bit Value */
#define USB_TOP_USB_CFG0_BYPASSDPDATA0                BIT(2)                                      /*!< N/A */
#define USB_TOP_USB_CFG0_BYPASSDPDATA0_OFS            2U                                          /*!< USB TOP USB CFG0: BYPASSDPDATA0 Bit Offset */
#define USB_TOP_USB_CFG0_BYPASSDPDATA0_VAL(regval)        (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB TOP USB CFG0: BYPASSDPDATA0 Bit Value */
#define USB_TOP_USB_CFG0_BYPASSDMEN0                  BIT(3)                                      /*!< N/A */
#define USB_TOP_USB_CFG0_BYPASSDMEN0_OFS              3U                                          /*!< USB TOP USB CFG0: BYPASSDMEN0 Bit Offset */
#define USB_TOP_USB_CFG0_BYPASSDMEN0_VAL(regval)          (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB TOP USB CFG0: BYPASSDMEN0 Bit Value */
#define USB_TOP_USB_CFG0_BYPASSDPEN0                  BIT(4)                                      /*!< N/A */
#define USB_TOP_USB_CFG0_BYPASSDPEN0_OFS              4U                                          /*!< USB TOP USB CFG0: BYPASSDPEN0 Bit Offset */
#define USB_TOP_USB_CFG0_BYPASSDPEN0_VAL(regval)          (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB TOP USB CFG0: BYPASSDPEN0 Bit Value */
#define USB_TOP_USB_CFG0_BYPASSSEL0                   BIT(5)                                      /*!< N/A */
#define USB_TOP_USB_CFG0_BYPASSSEL0_OFS               5U                                          /*!< USB TOP USB CFG0: BYPASSSEL0 Bit Offset */
#define USB_TOP_USB_CFG0_BYPASSSEL0_VAL(regval)           (BIT(5) & ((uint32_t)(regval) << 5))        /*!< USB TOP USB CFG0: BYPASSSEL0 Bit Value */
#define USB_TOP_USB_CFG0_CHRGSEL0                     BIT(6)                                      /*!< N/A */
#define USB_TOP_USB_CFG0_CHRGSEL0_OFS                 6U                                          /*!< USB TOP USB CFG0: CHRGSEL0 Bit Offset */
#define USB_TOP_USB_CFG0_CHRGSEL0_VAL(regval)             (BIT(6) & ((uint32_t)(regval) << 6))        /*!< USB TOP USB CFG0: CHRGSEL0 Bit Value */
#define USB_TOP_USB_CFG0_COMMONONN                    BIT(7)                                      /*!< N/A */
#define USB_TOP_USB_CFG0_COMMONONN_OFS                7U                                          /*!< USB TOP USB CFG0: COMMONONN Bit Offset */
#define USB_TOP_USB_CFG0_COMMONONN_VAL(regval)            (BIT(7) & ((uint32_t)(regval) << 7))        /*!< USB TOP USB CFG0: COMMONONN Bit Value */
#define USB_TOP_USB_CFG0_DCDENB0                      BIT(8)                                      /*!< N/A */
#define USB_TOP_USB_CFG0_DCDENB0_OFS                  8U                                          /*!< USB TOP USB CFG0: DCDENB0 Bit Offset */
#define USB_TOP_USB_CFG0_DCDENB0_VAL(regval)              (BIT(8) & ((uint32_t)(regval) << 8))        /*!< USB TOP USB CFG0: DCDENB0 Bit Value */
#define USB_TOP_USB_CFG0_HSXCVREXTCTL0                BIT(9)                                      /*!< N/A */
#define USB_TOP_USB_CFG0_HSXCVREXTCTL0_OFS            9U                                          /*!< USB TOP USB CFG0: HSXCVREXTCTL0 Bit Offset */
#define USB_TOP_USB_CFG0_HSXCVREXTCTL0_VAL(regval)        (BIT(9) & ((uint32_t)(regval) << 9))        /*!< USB TOP USB CFG0: HSXCVREXTCTL0 Bit Value */
#define USB_TOP_USB_CFG0_RETENABLEN                   BIT(10)                                      /*!< N/A */
#define USB_TOP_USB_CFG0_RETENABLEN_OFS               10U                                          /*!< USB TOP USB CFG0: RETENABLEN Bit Offset */
#define USB_TOP_USB_CFG0_RETENABLEN_VAL(regval)           (BIT(10) & ((uint32_t)(regval) << 10))        /*!< USB TOP USB CFG0: RETENABLEN Bit Value */
#define USB_TOP_USB_CFG0_SIDDQ                        BIT(11)                                      /*!< N/A */
#define USB_TOP_USB_CFG0_SIDDQ_OFS                    11U                                          /*!< USB TOP USB CFG0: SIDDQ Bit Offset */
#define USB_TOP_USB_CFG0_SIDDQ_VAL(regval)                (BIT(11) & ((uint32_t)(regval) << 11))        /*!< USB TOP USB CFG0: SIDDQ Bit Value */
#define USB_TOP_USB_CFG0_TESTBURNIN                   BIT(12)                                      /*!< N/A */
#define USB_TOP_USB_CFG0_TESTBURNIN_OFS               12U                                          /*!< USB TOP USB CFG0: TESTBURNIN Bit Offset */
#define USB_TOP_USB_CFG0_TESTBURNIN_VAL(regval)           (BIT(12) & ((uint32_t)(regval) << 12))        /*!< USB TOP USB CFG0: TESTBURNIN Bit Value */
#define USB_TOP_USB_CFG0_OTGDISABLE0                  BIT(13)                                      /*!< N/A */
#define USB_TOP_USB_CFG0_OTGDISABLE0_OFS              13U                                          /*!< USB TOP USB CFG0: OTGDISABLE0 Bit Offset */
#define USB_TOP_USB_CFG0_OTGDISABLE0_VAL(regval)          (BIT(13) & ((uint32_t)(regval) << 13))        /*!< USB TOP USB CFG0: OTGDISABLE0 Bit Value */
#define USB_TOP_USB_CFG0_TESTEN                       BIT(14)                                      /*!< N/A */
#define USB_TOP_USB_CFG0_TESTEN_OFS                   14U                                          /*!< USB TOP USB CFG0: TESTEN Bit Offset */
#define USB_TOP_USB_CFG0_TESTEN_VAL(regval)               (BIT(14) & ((uint32_t)(regval) << 14))        /*!< USB TOP USB CFG0: TESTEN Bit Value */
#define USB_TOP_USB_CFG0_VDATDETENB0                  BIT(16)                                      /*!< N/A */
#define USB_TOP_USB_CFG0_VDATDETENB0_OFS              16U                                          /*!< USB TOP USB CFG0: VDATDETENB0 Bit Offset */
#define USB_TOP_USB_CFG0_VDATDETENB0_VAL(regval)          (BIT(16) & ((uint32_t)(regval) << 16))        /*!< USB TOP USB CFG0: VDATDETENB0 Bit Value */
#define USB_TOP_USB_CFG0_VDATSRCENB0                  BIT(17)                                      /*!< N/A */
#define USB_TOP_USB_CFG0_VDATSRCENB0_OFS              17U                                          /*!< USB TOP USB CFG0: VDATSRCENB0 Bit Offset */
#define USB_TOP_USB_CFG0_VDATSRCENB0_VAL(regval)          (BIT(17) & ((uint32_t)(regval) << 17))        /*!< USB TOP USB CFG0: VDATSRCENB0 Bit Value */
#define USB_TOP_USB_CFG0_VREGBYPASS                   BIT(18)                                      /*!< N/A */
#define USB_TOP_USB_CFG0_VREGBYPASS_OFS               18U                                          /*!< USB TOP USB CFG0: VREGBYPASS Bit Offset */
#define USB_TOP_USB_CFG0_VREGBYPASS_VAL(regval)           (BIT(18) & ((uint32_t)(regval) << 18))        /*!< USB TOP USB CFG0: VREGBYPASS Bit Value */
#define USB_TOP_USB_CFG0_VATESTENB_MASK               BITS(19,20)                                   /*!< USB TOP USB CFG0: VATESTENB Bit Mask */
#define USB_TOP_USB_CFG0_VATESTENB_OFS                19U                                          /*!< USB TOP USB CFG0: VATESTENB Bit Offset */
#define USB_TOP_USB_CFG0_VATESTENB(regval)            (BITS(19,20) & ((uint32_t)(regval) << 19))        /*!< USB TOP USB CFG0: VATESTENB Bit Value */
#define USB_TOP_USB_CFG0_CHRGSRCPUENB0_MASK           BITS(21,22)                                   /*!< USB TOP USB CFG0: CHRGSRCPUENB0 Bit Mask */
#define USB_TOP_USB_CFG0_CHRGSRCPUENB0_OFS            21U                                          /*!< USB TOP USB CFG0: CHRGSRCPUENB0 Bit Offset */
#define USB_TOP_USB_CFG0_CHRGSRCPUENB0(regval)        (BITS(21,22) & ((uint32_t)(regval) << 21))        /*!< USB TOP USB CFG0: CHRGSRCPUENB0 Bit Value */

 /* ===== USB TOP USB_CFG1 Register definition ===== */
#define USB_TOP_USB_CFG1_CFG_CDR_SMP_MASK             BITS(0,1)                                   /*!< USB TOP USB CFG1: CFG_CDR_SMP Bit Mask */
#define USB_TOP_USB_CFG1_CFG_CDR_SMP_OFS              0U                                          /*!< USB TOP USB CFG1: CFG_CDR_SMP Bit Offset */
#define USB_TOP_USB_CFG1_CFG_CDR_SMP(regval)          (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< USB TOP USB CFG1: CFG_CDR_SMP Bit Value */
#define USB_TOP_USB_CFG1_CFG_EB_DEPTH_MASK            BITS(2,7)                                   /*!< USB TOP USB CFG1: CFG_EB_DEPTH Bit Mask */
#define USB_TOP_USB_CFG1_CFG_EB_DEPTH_OFS             2U                                          /*!< USB TOP USB CFG1: CFG_EB_DEPTH Bit Offset */
#define USB_TOP_USB_CFG1_CFG_EB_DEPTH(regval)         (BITS(2,7) & ((uint32_t)(regval) << 2))        /*!< USB TOP USB CFG1: CFG_EB_DEPTH Bit Value */
#define USB_TOP_USB_CFG1_CFG_EB_FLUSH                 BIT(8)                                      /*!< N/A */
#define USB_TOP_USB_CFG1_CFG_EB_FLUSH_OFS             8U                                          /*!< USB TOP USB CFG1: CFG_EB_FLUSH Bit Offset */
#define USB_TOP_USB_CFG1_CFG_EB_FLUSH_VAL(regval)         (BIT(8) & ((uint32_t)(regval) << 8))        /*!< USB TOP USB CFG1: CFG_EB_FLUSH Bit Value */
#define USB_TOP_USB_CFG1_CFG_SQRX_AON                 BIT(9)                                      /*!< N/A */
#define USB_TOP_USB_CFG1_CFG_SQRX_AON_OFS             9U                                          /*!< USB TOP USB CFG1: CFG_SQRX_AON Bit Offset */
#define USB_TOP_USB_CFG1_CFG_SQRX_AON_VAL(regval)         (BIT(9) & ((uint32_t)(regval) << 9))        /*!< USB TOP USB CFG1: CFG_SQRX_AON Bit Value */
#define USB_TOP_USB_CFG1_TXPREEMPAMPTUNE0_MASK        BITS(12,13)                                   /*!< USB TOP USB CFG1: TXPREEMPAMPTUNE0 Bit Mask */
#define USB_TOP_USB_CFG1_TXPREEMPAMPTUNE0_OFS         12U                                          /*!< USB TOP USB CFG1: TXPREEMPAMPTUNE0 Bit Offset */
#define USB_TOP_USB_CFG1_TXPREEMPAMPTUNE0(regval)     (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< USB TOP USB CFG1: TXPREEMPAMPTUNE0 Bit Value */
#define USB_TOP_USB_CFG1_TXPREEMPPULSETUNE0           BIT(14)                                      /*!< N/A */
#define USB_TOP_USB_CFG1_TXPREEMPPULSETUNE0_OFS       14U                                          /*!< USB TOP USB CFG1: TXPREEMPPULSETUNE0 Bit Offset */
#define USB_TOP_USB_CFG1_TXPREEMPPULSETUNE0_VAL(regval)   (BIT(14) & ((uint32_t)(regval) << 14))        /*!< USB TOP USB CFG1: TXPREEMPPULSETUNE0 Bit Value */
#define USB_TOP_USB_CFG1_VDATREFTUNE0_MASK            BITS(16,17)                                   /*!< USB TOP USB CFG1: VDATREFTUNE0 Bit Mask */
#define USB_TOP_USB_CFG1_VDATREFTUNE0_OFS             16U                                          /*!< USB TOP USB CFG1: VDATREFTUNE0 Bit Offset */
#define USB_TOP_USB_CFG1_VDATREFTUNE0(regval)         (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< USB TOP USB CFG1: VDATREFTUNE0 Bit Value */
#define USB_TOP_USB_CFG1_COMPDISTUNE0_MASK            BITS(20,22)                                   /*!< USB TOP USB CFG1: COMPDISTUNE0 Bit Mask */
#define USB_TOP_USB_CFG1_COMPDISTUNE0_OFS             20U                                          /*!< USB TOP USB CFG1: COMPDISTUNE0 Bit Offset */
#define USB_TOP_USB_CFG1_COMPDISTUNE0(regval)         (BITS(20,22) & ((uint32_t)(regval) << 20))        /*!< USB TOP USB CFG1: COMPDISTUNE0 Bit Value */
#define USB_TOP_USB_CFG1_PLLITUNE_MASK                BITS(23,24)                                   /*!< USB TOP USB CFG1: PLLITUNE Bit Mask */
#define USB_TOP_USB_CFG1_PLLITUNE_OFS                 23U                                          /*!< USB TOP USB CFG1: PLLITUNE Bit Offset */
#define USB_TOP_USB_CFG1_PLLITUNE(regval)             (BITS(23,24) & ((uint32_t)(regval) << 23))        /*!< USB TOP USB CFG1: PLLITUNE Bit Value */
#define USB_TOP_USB_CFG1_PLLPTUNE_MASK                BITS(25,28)                                   /*!< USB TOP USB CFG1: PLLPTUNE Bit Mask */
#define USB_TOP_USB_CFG1_PLLPTUNE_OFS                 25U                                          /*!< USB TOP USB CFG1: PLLPTUNE Bit Offset */
#define USB_TOP_USB_CFG1_PLLPTUNE(regval)             (BITS(25,28) & ((uint32_t)(regval) << 25))        /*!< USB TOP USB CFG1: PLLPTUNE Bit Value */
#define USB_TOP_USB_CFG1_PLLBTUNE                     BIT(29)                                      /*!< N/A */
#define USB_TOP_USB_CFG1_PLLBTUNE_OFS                 29U                                          /*!< USB TOP USB CFG1: PLLBTUNE Bit Offset */
#define USB_TOP_USB_CFG1_PLLBTUNE_VAL(regval)             (BIT(29) & ((uint32_t)(regval) << 29))        /*!< USB TOP USB CFG1: PLLBTUNE Bit Value */

 /* ===== USB TOP USB_CFG2 Register definition ===== */
#define USB_TOP_USB_CFG2_OTGTUNE0_MASK                BITS(0,2)                                   /*!< USB TOP USB CFG2: OTGTUNE0 Bit Mask */
#define USB_TOP_USB_CFG2_OTGTUNE0_OFS                 0U                                          /*!< USB TOP USB CFG2: OTGTUNE0 Bit Offset */
#define USB_TOP_USB_CFG2_OTGTUNE0(regval)             (BITS(0,2) & ((uint32_t)(regval) << 0))        /*!< USB TOP USB CFG2: OTGTUNE0 Bit Value */
#define USB_TOP_USB_CFG2_SQRXTUNE0_MASK               BITS(4,6)                                   /*!< USB TOP USB CFG2: SQRXTUNE0 Bit Mask */
#define USB_TOP_USB_CFG2_SQRXTUNE0_OFS                4U                                          /*!< USB TOP USB CFG2: SQRXTUNE0 Bit Offset */
#define USB_TOP_USB_CFG2_SQRXTUNE0(regval)            (BITS(4,6) & ((uint32_t)(regval) << 4))        /*!< USB TOP USB CFG2: SQRXTUNE0 Bit Value */
#define USB_TOP_USB_CFG2_TXFSLSTUNE0_MASK             BITS(8,11)                                   /*!< USB TOP USB CFG2: TXFSLSTUNE0 Bit Mask */
#define USB_TOP_USB_CFG2_TXFSLSTUNE0_OFS              8U                                          /*!< USB TOP USB CFG2: TXFSLSTUNE0 Bit Offset */
#define USB_TOP_USB_CFG2_TXFSLSTUNE0(regval)          (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< USB TOP USB CFG2: TXFSLSTUNE0 Bit Value */
#define USB_TOP_USB_CFG2_TXVREFTUNE0_MASK             BITS(12,15)                                   /*!< USB TOP USB CFG2: TXVREFTUNE0 Bit Mask */
#define USB_TOP_USB_CFG2_TXVREFTUNE0_OFS              12U                                          /*!< USB TOP USB CFG2: TXVREFTUNE0 Bit Offset */
#define USB_TOP_USB_CFG2_TXVREFTUNE0(regval)          (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< USB TOP USB CFG2: TXVREFTUNE0 Bit Value */
#define USB_TOP_USB_CFG2_TXHSXVTUNE0_MASK             BITS(16,17)                                   /*!< USB TOP USB CFG2: TXHSXVTUNE0 Bit Mask */
#define USB_TOP_USB_CFG2_TXHSXVTUNE0_OFS              16U                                          /*!< USB TOP USB CFG2: TXHSXVTUNE0 Bit Offset */
#define USB_TOP_USB_CFG2_TXHSXVTUNE0(regval)          (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< USB TOP USB CFG2: TXHSXVTUNE0 Bit Value */
#define USB_TOP_USB_CFG2_TXRISETUNE0_MASK             BITS(18,19)                                   /*!< USB TOP USB CFG2: TXRISETUNE0 Bit Mask */
#define USB_TOP_USB_CFG2_TXRISETUNE0_OFS              18U                                          /*!< USB TOP USB CFG2: TXRISETUNE0 Bit Offset */
#define USB_TOP_USB_CFG2_TXRISETUNE0(regval)          (BITS(18,19) & ((uint32_t)(regval) << 18))        /*!< USB TOP USB CFG2: TXRISETUNE0 Bit Value */
#define USB_TOP_USB_CFG2_TXRESTUNE0_MASK              BITS(20,21)                                   /*!< USB TOP USB CFG2: TXRESTUNE0 Bit Mask */
#define USB_TOP_USB_CFG2_TXRESTUNE0_OFS               20U                                          /*!< USB TOP USB CFG2: TXRESTUNE0 Bit Offset */
#define USB_TOP_USB_CFG2_TXRESTUNE0(regval)           (BITS(20,21) & ((uint32_t)(regval) << 20))        /*!< USB TOP USB CFG2: TXRESTUNE0 Bit Value */
#define USB_TOP_USB_CFG2_DLL_POS_MASK                 BITS(24,26)                                   /*!< USB TOP USB CFG2: DLL_POS Bit Mask */
#define USB_TOP_USB_CFG2_DLL_POS_OFS                  24U                                          /*!< USB TOP USB CFG2: DLL_POS Bit Offset */
#define USB_TOP_USB_CFG2_DLL_POS(regval)              (BITS(24,26) & ((uint32_t)(regval) << 24))        /*!< USB TOP USB CFG2: DLL_POS Bit Value */
#define USB_TOP_USB_CFG2_VBUSVLDEXT0                  BIT(28)                                      /*!< N/A */
#define USB_TOP_USB_CFG2_VBUSVLDEXT0_OFS              28U                                          /*!< USB TOP USB CFG2: VBUSVLDEXT0 Bit Offset */
#define USB_TOP_USB_CFG2_VBUSVLDEXT0_VAL(regval)          (BIT(28) & ((uint32_t)(regval) << 28))        /*!< USB TOP USB CFG2: VBUSVLDEXT0 Bit Value */
#define USB_TOP_USB_CFG2_VBUSVLDEXTSEL0               BIT(29)                                      /*!< N/A */
#define USB_TOP_USB_CFG2_VBUSVLDEXTSEL0_OFS           29U                                          /*!< USB TOP USB CFG2: VBUSVLDEXTSEL0 Bit Offset */
#define USB_TOP_USB_CFG2_VBUSVLDEXTSEL0_VAL(regval)       (BIT(29) & ((uint32_t)(regval) << 29))        /*!< USB TOP USB CFG2: VBUSVLDEXTSEL0 Bit Value */

 /* ===== USB TOP USB_CFG3 Register definition ===== */
#define USB_TOP_USB_CFG3_CFG_T_BIAS_MASK              BITS(0,7)                                   /*!< USB TOP USB CFG3: CFG_T_BIAS Bit Mask */
#define USB_TOP_USB_CFG3_CFG_T_BIAS_OFS               0U                                          /*!< USB TOP USB CFG3: CFG_T_BIAS Bit Offset */
#define USB_TOP_USB_CFG3_CFG_T_BIAS(regval)           (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< USB TOP USB CFG3: CFG_T_BIAS Bit Value */
#define USB_TOP_USB_CFG3_CFG_T_PLL_RST_MASK           BITS(8,15)                                   /*!< USB TOP USB CFG3: CFG_T_PLL_RST Bit Mask */
#define USB_TOP_USB_CFG3_CFG_T_PLL_RST_OFS            8U                                          /*!< USB TOP USB CFG3: CFG_T_PLL_RST Bit Offset */
#define USB_TOP_USB_CFG3_CFG_T_PLL_RST(regval)        (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< USB TOP USB CFG3: CFG_T_PLL_RST Bit Value */
#define USB_TOP_USB_CFG3_CFG_T_PLL_UP_MASK            BITS(16,23)                                   /*!< USB TOP USB CFG3: CFG_T_PLL_UP Bit Mask */
#define USB_TOP_USB_CFG3_CFG_T_PLL_UP_OFS             16U                                          /*!< USB TOP USB CFG3: CFG_T_PLL_UP Bit Offset */
#define USB_TOP_USB_CFG3_CFG_T_PLL_UP(regval)         (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< USB TOP USB CFG3: CFG_T_PLL_UP Bit Value */
#define USB_TOP_USB_CFG3_CFG_T_PLL_FLOCK_MASK         BITS(24,31)                                   /*!< USB TOP USB CFG3: CFG_T_PLL_FLOCK Bit Mask */
#define USB_TOP_USB_CFG3_CFG_T_PLL_FLOCK_OFS          24U                                          /*!< USB TOP USB CFG3: CFG_T_PLL_FLOCK Bit Offset */
#define USB_TOP_USB_CFG3_CFG_T_PLL_FLOCK(regval)      (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< USB TOP USB CFG3: CFG_T_PLL_FLOCK Bit Value */

 /* ===== USB TOP USB_CFG4 Register definition ===== */
#define USB_TOP_USB_CFG4_CFG_T_SUSPEND_MASK           BITS(0,7)                                   /*!< USB TOP USB CFG4: CFG_T_SUSPEND Bit Mask */
#define USB_TOP_USB_CFG4_CFG_T_SUSPEND_OFS            0U                                          /*!< USB TOP USB CFG4: CFG_T_SUSPEND Bit Offset */
#define USB_TOP_USB_CFG4_CFG_T_SUSPEND(regval)        (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< USB TOP USB CFG4: CFG_T_SUSPEND Bit Value */
#define USB_TOP_USB_CFG4_CFG_T_ATR_MASK               BITS(8,15)                                   /*!< USB TOP USB CFG4: CFG_T_ATR Bit Mask */
#define USB_TOP_USB_CFG4_CFG_T_ATR_OFS                8U                                          /*!< USB TOP USB CFG4: CFG_T_ATR Bit Offset */
#define USB_TOP_USB_CFG4_CFG_T_ATR(regval)            (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< USB TOP USB CFG4: CFG_T_ATR Bit Value */
#define USB_TOP_USB_CFG4_CFG_T_RES_MASK               BITS(16,23)                                   /*!< USB TOP USB CFG4: CFG_T_RES Bit Mask */
#define USB_TOP_USB_CFG4_CFG_T_RES_OFS                16U                                          /*!< USB TOP USB CFG4: CFG_T_RES Bit Offset */
#define USB_TOP_USB_CFG4_CFG_T_RES(regval)            (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< USB TOP USB CFG4: CFG_T_RES Bit Value */
#define USB_TOP_USB_CFG4_REFCLKSEL_MASK               BITS(24,25)                                   /*!< USB TOP USB CFG4: REFCLKSEL Bit Mask */
#define USB_TOP_USB_CFG4_REFCLKSEL_OFS                24U                                          /*!< USB TOP USB CFG4: REFCLKSEL Bit Offset */
#define USB_TOP_USB_CFG4_REFCLKSEL(regval)            (BITS(24,25) & ((uint32_t)(regval) << 24))        /*!< USB TOP USB CFG4: REFCLKSEL Bit Value */
#define USB_TOP_USB_CFG4_FSEL_MASK                    BITS(26,28)                                   /*!< USB TOP USB CFG4: FSEL Bit Mask */
#define USB_TOP_USB_CFG4_FSEL_OFS                     26U                                          /*!< USB TOP USB CFG4: FSEL Bit Offset */
#define USB_TOP_USB_CFG4_FSEL(regval)                 (BITS(26,28) & ((uint32_t)(regval) << 26))        /*!< USB TOP USB CFG4: FSEL Bit Value */
#define USB_TOP_USB_CFG4_CHGDET0                      BIT(30)                                      /*!< N/A */
#define USB_TOP_USB_CFG4_OTGSESSNLDHV0                BIT(31)                                      /*!< N/A */

 /* ===== USB TOP USB_CFG5 Register definition ===== */
#define USB_TOP_USB_CFG5_TEST_WR_PULSE                BIT(0)                                      /*!< test port write pulse. Software write ‘1’ to enable write test port. Hardware clear it when the value of this field is 1. */
#define USB_TOP_USB_CFG5_TEST_WR_PULSE_OFS            0U                                          /*!< USB TOP USB CFG5: TEST_WR_PULSE Bit Offset */
#define USB_TOP_USB_CFG5_TEST_WR_PULSE_VAL(regval)        (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB TOP USB CFG5: TEST_WR_PULSE Bit Value */
#define USB_TOP_USB_CFG5_TEST_ADDR_MASK               BITS(4,7)                                   /*!< USB TOP USB CFG5: TEST_ADDR Bit Mask */
#define USB_TOP_USB_CFG5_TEST_ADDR_OFS                4U                                          /*!< USB TOP USB CFG5: TEST_ADDR Bit Offset */
#define USB_TOP_USB_CFG5_TEST_ADDR(regval)            (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< USB TOP USB CFG5: TEST_ADDR Bit Value */
#define USB_TOP_USB_CFG5_TEST_DATAIN_MASK             BITS(8,15)                                   /*!< USB TOP USB CFG5: TEST_DATAIN Bit Mask */
#define USB_TOP_USB_CFG5_TEST_DATAIN_OFS              8U                                          /*!< USB TOP USB CFG5: TEST_DATAIN Bit Offset */
#define USB_TOP_USB_CFG5_TEST_DATAIN(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< USB TOP USB CFG5: TEST_DATAIN Bit Value */
#define USB_TOP_USB_CFG5_TEST_DATAOUT_SEL             BIT(16)                                      /*!< test port dataout select signal. 1’b1: select the override bus data. 1’b0: select the status bus data. */
#define USB_TOP_USB_CFG5_TEST_DATAOUT_SEL_OFS         16U                                          /*!< USB TOP USB CFG5: TEST_DATAOUT_SEL Bit Offset */
#define USB_TOP_USB_CFG5_TEST_DATAOUT_SEL_VAL(regval)     (BIT(16) & ((uint32_t)(regval) << 16))        /*!< USB TOP USB CFG5: TEST_DATAOUT_SEL Bit Value */
#define USB_TOP_USB_CFG5_TEST_DATAOUT                 BITS(20,23)

 /* ===== USB TOP USB_ANA_STATUS Register definition ===== */
#define USB_TOP_USB_ANA_STATUS_DP                           BIT(0)                                      /*!< usb dp status */
#define USB_TOP_USB_ANA_STATUS_DM                           BIT(1)                                      /*!< usb dm status */

#ifdef __cplusplus
}
#endif

#endif
