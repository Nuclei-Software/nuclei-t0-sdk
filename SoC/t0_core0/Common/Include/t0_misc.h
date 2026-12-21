#ifndef _T0_MISC_H
#define _T0_MISC_H
/*!
 * \file     t0_misc.h
 * \brief    This file contains all the functions prototypes for the MISC firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif

#include "t0.h"

/* ========== Register List ========== */
#define SUBM_RESET_CTRL0_OFS                   0x20UL
#define SUBM_RESET_CTRL1_OFS                   0x24UL
#define SUBM_RESET_CTRL2_OFS                   0x28UL
#define SUBM_RESET_CTRL3_OFS                   0x2cUL
#define SUBM_RESET_CTRL4_OFS                   0x30UL
#define SUBM_RESET_CTRL5_OFS                   0x34UL
#define SUBM_RESET_CTRL6_OFS                   0x38UL
#define SUBM_RESET_CTRL7_OFS                   0x3cUL
#define SUBM_CLK_CTRL0_OFS                     0x40UL
#define SUBM_CLK_CTRL1_OFS                     0x44UL
#define SUBM_CLK_CTRL2_OFS                     0x48UL
#define SUBM_CLK_CTRL3_OFS                     0x4cUL
#define SUBM_CLK_CTRL4_OFS                     0x50UL
#define SUBM_CLK_CTRL5_OFS                     0x54UL
#define SUBM_CLK_CTRL6_OFS                     0x58UL
#define SUBM_CLK_CTRL7_OFS                     0x5cUL
#define MISC_CTRL0_OFS                         0xc80UL
#define SUBM_RESET_CTRL0_OFS                   0x20UL
#define SUBM_RESET_CTRL1_OFS                   0x24UL
#define SUBM_RESET_CTRL2_OFS                   0x28UL
#define SUBM_RESET_CTRL3_OFS                   0x2cUL
#define SUBM_RESET_CTRL4_OFS                   0x30UL
#define SUBM_RESET_CTRL5_OFS                   0x34UL
#define SUBM_RESET_CTRL6_OFS                   0x38UL
#define SUBM_RESET_CTRL7_OFS                   0x3cUL
#define SUBM_CLK_CTRL0_OFS                     0x40UL
#define SUBM_CLK_CTRL1_OFS                     0x44UL
#define SUBM_CLK_CTRL2_OFS                     0x48UL
#define SUBM_CLK_CTRL3_OFS                     0x4cUL
#define SUBM_CLK_CTRL4_OFS                     0x50UL
#define SUBM_CLK_CTRL5_OFS                     0x54UL
#define SUBM_CLK_CTRL6_OFS                     0x58UL
#define SUBM_CLK_CTRL7_OFS                     0x5cUL
#define CLK_CTRL0_SYS_PLL_CLK_S_OFS            0x100UL
#define CLK_CTRL1_SYS_PLL_CLK_DIV2_OFS         0x104UL
#define CLK_CTRL2_CORE1_PLL_CLK_S_OFS          0x108UL
#define CLK_CTRL3_XUC_PLL_CLK_S_OFS            0x10cUL
#define CLK_CTRL4_SYS_CLK_OFS                  0x110UL
#define CLK_CTRL5_SYSTF_CLK_OFS             0x114UL
#define CLK_CTRL6_CLUSTER1_CLK_OFS             0x118UL
#define CLK_CTRL7_CLUSTER2_CLK_OFS             0x11cUL
#define CLK_CTRL8_NACC0_CLK_S_OFS              0x120UL
#define CLK_CTRL9_SAI0_S0_CLK_S_OFS            0x124UL
#define CLK_CTRL10_SAI0_S1_CLK_S_OFS           0x128UL
#define CLK_CTRL11_SAI0_S2_CLK_S_OFS           0x12cUL
#define CLK_CTRL12_SAI0_S3_CLK_S_OFS           0x130UL
#define CLK_CTRL13_SPDIFRX0_CLK_S_OFS          0x134UL
#define CLK_CTRL14_DISP_PIXEL_CLK_S_OFS        0x138UL
#define CLK_CTRL15_DCMI_PIXEL_CLK_S_OFS        0x13cUL
#define CLK_CTRL16_XEC_SYS_CLK_S_OFS           0x140UL
#define CLK_CTRL17_XEC_RMII_CLK_S_OFS          0x144UL
#define CLK_CTRL18_XUC_CLK_S_OFS               0x148UL
#define CLK_CTRL19_BKDR_EFUSE_CLK_S_OFS        0x14cUL
#define CLK_CTRL20_CTC0_CLK_S_OFS              0x150UL
#define CLK_CTRL21_SYS_CLK_DFT_DIV_OFS         0x154UL
#define CLK_CTRL22_SYSTF_CLK_DFT_DIV_OFS    0x158UL
#define CLK_CTRL23_PAD_CLK_DFT_DIV_1_OFS       0x15cUL
#define CLK_CTRL24_PAD_CLK_DFT_DIV_2_OFS       0x160UL
#define CLK_CTRL25_G2D0_CLK_OFS              0x164UL
#define CLK_CTRL26_JPEG0_CLK_OFS             0x168UL
#define CLK_CTRL27_FLT_MACC0_CLK_OFS         0x16cUL
#define CLK_CTRL28_FFT0_CLK_OFS              0x170UL
#define CLK_CTRL29DU_CLK_OFS               0x174UL
#define CLK_CTRL30_SOC_GLUE_CLK_OFS          0x178UL
#define CLK_CTRL31_HSM_UDMA_CLK_OFS          0x17cUL
#define CLK_CTRL32_SYS_UDMA_CLK_OFS          0x180UL
#define CLK_CTRL33_ACC_UDMA0_CLK_OFS         0x184UL
#define CLK_CTRL34_ACC_UDMA1_CLK_OFS         0x188UL
#define CLK_CTRL35_FLT_MACC_UDMA_CLK_OFS     0x18cUL
#define CLK_CTRL36_ATB2AXI_CLK_OFS           0x190UL
#define CLK_CTRL37_HSM_RTC_CLK_OFS           0x194UL
#define CLK_CTRL38_NACC0_CLK_OFS             0x198UL
#define CLK_CTRL39_FILTER0_CLK_OFS           0x19cUL
#define CLK_CTRL40OMUX_CLK_OFS             0x1a0UL
#define CLK_CTRL41_USART0_CLK_OFS            0x1a4UL
#define CLK_CTRL42_USART0TF_CLK_I_OFS       0x1a8UL
#define CLK_CTRL43_USART1_CLK_OFS            0x1acUL
#define CLK_CTRL44_USART1TF_CLK_I_OFS       0x1b0UL
#define CLK_CTRL45_USART2_CLK_OFS            0x1b4UL
#define CLK_CTRL46_USART2TF_CLK_I_OFS       0x1b8UL
#define CLK_CTRL47_USART3_CLK_OFS            0x1bcUL
#define CLK_CTRL48_USART3TF_CLK_I_OFS       0x1c0UL
#define CLK_CTRL49_USART4_CLK_OFS            0x1c4UL
#define CLK_CTRL50_USART4TF_CLK_I_OFS       0x1c8UL
#define CLK_CTRL51_USART5_CLK_OFS            0x1ccUL
#define CLK_CTRL52_USART5TF_CLK_I_OFS       0x1d0UL
#define CLK_CTRL53_USART6_CLK_OFS            0x1d4UL
#define CLK_CTRL54_USART6TF_CLK_I_OFS       0x1d8UL
#define CLK_CTRL55_USART7_CLK_OFS            0x1dcUL
#define CLK_CTRL56_USART7TF_CLK_I_OFS       0x1e0UL
#define CLK_CTRL57_USART8_CLK_OFS            0x1e4UL
#define CLK_CTRL58_USART8TF_CLK_I_OFS       0x1e8UL
#define CLK_CTRL59_USART9_CLK_OFS            0x1ecUL
#define CLK_CTRL60_USART9TF_CLK_I_OFS       0x1f0UL
#define CLK_CTRL61_USART10_CLK_OFS           0x1f4UL
#define CLK_CTRL62_USART10TF_CLK_I_OFS      0x1f8UL
#define CLK_CTRL63_USART11_CLK_OFS           0x1fcUL
#define CLK_CTRL64_USART11TF_CLK_I_OFS      0x200UL
#define CLK_CTRL65_USART12_CLK_OFS           0x204UL
#define CLK_CTRL66_USART12TF_CLK_I_OFS      0x208UL
#define CLK_CTRL67_PID0_CLK_OFS              0x20cUL
#define CLK_CTRL682C0_CLK_OFS              0x210UL
#define CLK_CTRL69_I2C0TF_CLK_I_OFS         0x214UL
#define CLK_CTRL702C1_CLK_OFS              0x218UL
#define CLK_CTRL71_I2C1TF_CLK_I_OFS         0x21cUL
#define CLK_CTRL722C2_CLK_OFS              0x220UL
#define CLK_CTRL73_I2C2TF_CLK_I_OFS         0x224UL
#define CLK_CTRL742C3_CLK_OFS              0x228UL
#define CLK_CTRL75_I2C3TF_CLK_I_OFS         0x22cUL
#define CLK_CTRL763C0_CLK_OFS              0x230UL
#define CLK_CTRL77_I3C0TF_CLK_I_OFS         0x234UL
#define CLK_CTRL78_QSPI_XIP0_CLK_OFS         0x238UL
#define CLK_CTRL79_QSPI_XIP0TF_CLK_I_OFS    0x23cUL
#define CLK_CTRL80_QSPI_XIP1_CLK_OFS         0x240UL
#define CLK_CTRL81_QSPI_XIP1TF_CLK_I_OFS    0x244UL
#define CLK_CTRL82_QSPI_XIP2_CLK_OFS         0x248UL
#define CLK_CTRL83_QSPI_XIP2TF_CLK_I_OFS    0x24cUL
#define CLK_CTRL84_QSPI3_CLK_OFS             0x250UL
#define CLK_CTRL85_QSPI3TF_CLK_I_OFS        0x254UL
#define CLK_CTRL86_QSPI4_CLK_OFS             0x258UL
#define CLK_CTRL87_QSPI4TF_CLK_I_OFS        0x25cUL
#define CLK_CTRL88_QSPI5_CLK_OFS             0x260UL
#define CLK_CTRL89_QSPI5TF_CLK_I_OFS        0x264UL
#define CLK_CTRL90_QSPI6_CLK_OFS             0x268UL
#define CLK_CTRL91_QSPI6TF_CLK_I_OFS        0x26cUL
#define CLK_CTRL92_XKAN0_CLK_OFS             0x270UL
#define CLK_CTRL93_XKAN0TF_CLK_I_OFS        0x274UL
#define CLK_CTRL94_XKAN1_CLK_OFS             0x278UL
#define CLK_CTRL95_XKAN1TF_CLK_I_OFS        0x27cUL
#define CLK_CTRL96_XKAN2_CLK_OFS             0x280UL
#define CLK_CTRL97_XKAN2TF_CLK_I_OFS        0x284UL
#define CLK_CTRL98_SAI0_CLK_OFS              0x288UL
#define CLK_CTRL99_SAI0_S0TF_CLK_I_OFS      0x28cUL
#define CLK_CTRL100_SAI0_S1TF_CLK_I_OFS     0x290UL
#define CLK_CTRL101_SAI0_S2TF_CLK_I_OFS     0x294UL
#define CLK_CTRL102_SAI0_S3TF_CLK_I_OFS     0x298UL
#define CLK_CTRL103_LGPIO0_CLK_OFS           0x29cUL
#define CLK_CTRL104_ADVANCED_TIMER0_CLK_OFS  0x2a0UL
#define CLK_CTRL105_ADVANCED_TIMER1_CLK_OFS  0x2a4UL
#define CLK_CTRL106_ADVANCED_TIMER2_CLK_OFS  0x2a8UL
#define CLK_CTRL107_ADVANCED_TIMER3_CLK_OFS  0x2acUL
#define CLK_CTRL108_ADVANCED_TIMER4_CLK_OFS  0x2b0UL
#define CLK_CTRL109_ADVANCED_TIMER5_CLK_OFS  0x2b4UL
#define CLK_CTRL110_ADVANCED_TIMER6_CLK_OFS  0x2b8UL
#define CLK_CTRL111_ADVANCED_TIMER7_CLK_OFS  0x2bcUL
#define CLK_CTRL112_ADVANCED_TIMER8_CLK_OFS  0x2c0UL
#define CLK_CTRL113_ADVANCED_TIMER9_CLK_OFS  0x2c4UL
#define CLK_CTRL114_ADVANCED_TIMER10_CLK_OFS 0x2c8UL
#define CLK_CTRL115_ADVANCED_TIMER11_CLK_OFS 0x2ccUL
#define CLK_CTRL116_ADVANCED_TIMER12_CLK_OFS 0x2d0UL
#define CLK_CTRL117_ADVANCED_TIMER13_CLK_OFS 0x2d4UL
#define CLK_CTRL118_ADVANCED_TIMER14_CLK_OFS 0x2d8UL
#define CLK_CTRL119_ADVANCED_TIMER15_CLK_OFS 0x2dcUL
#define CLK_CTRL120_PCRC0_CLK_OFS            0x2e0UL
#define CLK_CTRL121_DISP0_CLK_OFS            0x2e4UL
#define CLK_CTRL122_DISP0TF_CLK_I_OFS       0x2e8UL
#define CLK_CTRL123_DCMI0_CLK_OFS            0x2ecUL
#define CLK_CTRL124_DCMI0TF_CLK_I_OFS       0x2f0UL
#define CLK_CTRL125_GMC0_CLK_OFS             0x2f4UL
#define CLK_CTRL126_XEC_GEN20_SYS_CLK_OFS    0x2f8UL
#define CLK_CTRL127_XEC_GEN2_SYS_CLK_OFS     0x2fcUL
#define CLK_CTRL128_RMII_CLK_REF_OFS         0x300UL
#define CLK_CTRL129_PTP_REF_CLK_OFS          0x304UL
#define CLK_CTRL130_XUC0_CLK_OFS             0x308UL
#define CLK_CTRL131_XUC_CLK_PHY_OFS          0x30cUL
#define CLK_CTRL132_USB_TOP0_CLK_OFS         0x310UL
#define CLK_CTRL133_USB_TOP0_SCAN_CLK_480_OFS  0x314UL
#define CLK_CTRL134_USB_TOP_EXTREFCLK_OFS    0x318UL
#define CLK_CTRL135_USB_TOP_CLKCORE_OFS      0x31cUL
#define CLK_CTRL136_SDIO0_CLK_OFS            0x320UL
#define CLK_CTRL137_SDIO0TF_CLK_I_OFS       0x324UL
#define CLK_CTRL138_HS_SDIO0_CLK_OFS         0x328UL
#define CLK_CTRL139_HS_SDIO0TF_CLK_I_OFS    0x32cUL
#define CLK_CTRL140_MDIOS0_CLK_OFS           0x330UL
#define CLK_CTRL141_CORDIC0_CLK_OFS          0x334UL
#define CLK_CTRL142_SPDIFRX0_CLK_OFS         0x338UL
#define CLK_CTRL143_SPDIFRX0TF_CLK_I_OFS    0x33cUL
#define CLK_CTRL144_SWPMI0_CLK_OFS           0x340UL
#define CLK_CTRL145_SWPMI0TF_CLK_I_OFS      0x344UL
#define CLK_CTRL146_CEC0_CLK_OFS             0x348UL
#define CLK_CTRL147_CEC0TF_CLK_I_OFS        0x34cUL
#define CLK_CTRL148_DFSDM0_CLK_OFS           0x350UL
#define CLK_CTRL149_DFSDM0TF_CLK_I_OFS      0x354UL
#define CLK_CTRL150_CAPC0_CLK_OFS            0x358UL
#define CLK_CTRL151_CAPC0TF_CLK_I_OFS       0x35cUL
#define CLK_CTRL152_BASIC_TIMER0_CLK_OFS     0x360UL
#define CLK_CTRL153_ACRYP0_CLK_OFS           0x364UL
#define CLK_CTRL154_CRYP0_CLK_OFS            0x368UL
#define CLK_CTRL155_HASH0_CLK_OFS            0x36cUL
#define CLK_CTRL156_TRNG0_CLK_OFS            0x370UL
#define CLK_CTRL157_TRNG0_CLK_SMP_OFS        0x374UL
#define CLK_CTRL158_WWDG0_CLK_OFS            0x378UL
#define CLK_CTRL159_WWDG1_CLK_OFS            0x37cUL
#define CLK_CTRL160_BROM_CLK_OFS             0x380UL
#define CLK_CTRL161_TSENSTF_CLK_I_OFS       0x384UL
#define CLK_CTRL162_ADC_CLK_OFS              0x388UL
#define CLK_CTRL163_DAC_CLK_OFS              0x38cUL
#define CLK_CTRL164_VREF_CLK_OFS             0x390UL
#define CLK_CTRL165_TSENS_CLK_OFS            0x394UL
#define CLK_CTRL166_PVD_CLK_OFS              0x398UL
#define CLK_CTRL167_COMP_CLK_OFS             0x39cUL
#define CLK_CTRL168_OPAMP_CLK_OFS            0x3a0UL
#define CLK_CTRL169_CTC0_CLK_OFS             0x3a4UL
#define CLK_CTRL170_CTC0_REF_CLK_OFS         0x3a8UL
#define PLL_CTRL0_SYS_PLL_CLK_OFS              0x78UL
#define PLL_CTRL1_CORE1_PLL_CLK_OFS            0x7cUL
#define PLL_CTRL2_XUC_PLL_CLK_OFS              0x80UL
#define MISC_CTRL0_OFS                         0xc80UL
#define MISC_CTRL1_OFS                         0xc84UL
#define MISC_CTRL2_OFS                         0xc88UL
#define MISC_CTRL3_OFS                         0xc8cUL
#define MISC_CTRL4_OFS                         0xc90UL
#define MISC_CTRL7_OFS                         0xc9cUL
#define MISC_CTRL8_OFS                         0xca0UL
#define MISC_CTRL9_OFS                         0xca4UL
#define MISC_CTRL10_OFS                        0xca8UL
#define MISC_CTRL11_OFS                        0xcacUL
#define MISC_CTRL12_OFS                        0xcb0UL
#define MISC_CTRL13_OFS                        0xcb4UL
#define MISC_CTRL14_OFS                        0xcb8UL
#define RESET_CTRL_OFS                         0x0UL
#define SUBM_RESET_CTRL0_OFS                   0x20UL
#define SUBM_RESET_CTRL1_OFS                   0x24UL
#define SUBM_RESET_CTRL2_OFS                   0x28UL
#define SUBM_RESET_CTRL3_OFS                   0x2cUL
#define SUBM_RESET_CTRL4_OFS                   0x30UL
#define SUBM_RESET_CTRL5_OFS                   0x34UL
#define SUBM_RESET_CTRL6_OFS                   0x38UL
#define SUBM_RESET_CTRL7_OFS                   0x3cUL
#define SUBM_CLK_CTRL0_OFS                     0x40UL
#define SUBM_CLK_CTRL1_OFS                     0x44UL
#define SUBM_CLK_CTRL2_OFS                     0x48UL
#define SUBM_CLK_CTRL3_OFS                     0x4cUL
#define SUBM_CLK_CTRL4_OFS                     0x50UL
#define SUBM_CLK_CTRL5_OFS                     0x54UL
#define SUBM_CLK_CTRL6_OFS                     0x58UL
#define SUBM_CLK_CTRL7_OFS                     0x5cUL
#define CLK_CTRL0_HSE_DIV_512_CLK_D_OFS        0x100UL
#define CLK_CTRL1_AOND_SYS_CLK_S_OFS           0x104UL
#define CLK_CTRL2_AOND_SYS_CLK_OFS             0x108UL
#define CLK_CTRL3_RTC_CLK_S_OFS                0x10cUL
#define CLK_CTRL4_CLK_TMR_TOGGLE_S_OFS         0x110UL
#define CLK_CTRL5_CLK_TMR_TOGGLE_OFS           0x114UL
#define MISC_CTRL0_OFS                         0xc80UL
#define SUBM_RESET_CTRL0_OFS                   0x20UL
#define SUBM_RESET_CTRL1_OFS                   0x24UL
#define SUBM_RESET_CTRL2_OFS                   0x28UL
#define SUBM_RESET_CTRL3_OFS                   0x2cUL
#define SUBM_RESET_CTRL4_OFS                   0x30UL
#define SUBM_RESET_CTRL5_OFS                   0x34UL
#define SUBM_RESET_CTRL6_OFS                   0x38UL
#define SUBM_RESET_CTRL7_OFS                   0x3cUL
#define SUBM_CLK_CTRL0_OFS                     0x40UL
#define SUBM_CLK_CTRL1_OFS                     0x44UL
#define SUBM_CLK_CTRL2_OFS                     0x48UL
#define SUBM_CLK_CTRL3_OFS                     0x4cUL
#define SUBM_CLK_CTRL4_OFS                     0x50UL
#define SUBM_CLK_CTRL5_OFS                     0x54UL
#define SUBM_CLK_CTRL6_OFS                     0x58UL
#define SUBM_CLK_CTRL7_OFS                     0x5cUL
#define SUBM_RESET_CTRL0_OFS                   0x20UL
#define SUBM_RESET_CTRL1_OFS                   0x24UL
#define SUBM_RESET_CTRL2_OFS                   0x28UL
#define SUBM_RESET_CTRL3_OFS                   0x2cUL
#define SUBM_RESET_CTRL4_OFS                   0x30UL
#define SUBM_RESET_CTRL5_OFS                   0x34UL
#define SUBM_RESET_CTRL6_OFS                   0x38UL
#define SUBM_RESET_CTRL7_OFS                   0x3cUL
#define SUBM_CLK_CTRL0_OFS                     0x40UL
#define SUBM_CLK_CTRL1_OFS                     0x44UL
#define SUBM_CLK_CTRL2_OFS                     0x48UL
#define SUBM_CLK_CTRL3_OFS                     0x4cUL
#define SUBM_CLK_CTRL4_OFS                     0x50UL
#define SUBM_CLK_CTRL5_OFS                     0x54UL
#define SUBM_CLK_CTRL6_OFS                     0x58UL
#define SUBM_CLK_CTRL7_OFS                     0x5cUL
#define MISC_CTRL0_OFS                         0xc80UL
#define SUBM_RESET_CTRL0_OFS                   0x20UL
#define SUBM_RESET_CTRL1_OFS                   0x24UL
#define SUBM_RESET_CTRL2_OFS                   0x28UL
#define SUBM_RESET_CTRL3_OFS                   0x2cUL
#define SUBM_RESET_CTRL4_OFS                   0x30UL
#define SUBM_RESET_CTRL5_OFS                   0x34UL
#define SUBM_RESET_CTRL6_OFS                   0x38UL
#define SUBM_RESET_CTRL7_OFS                   0x3cUL
#define SUBM_CLK_CTRL0_OFS                     0x40UL
#define SUBM_CLK_CTRL1_OFS                     0x44UL
#define SUBM_CLK_CTRL2_OFS                     0x48UL
#define SUBM_CLK_CTRL3_OFS                     0x4cUL
#define SUBM_CLK_CTRL4_OFS                     0x50UL
#define SUBM_CLK_CTRL5_OFS                     0x54UL
#define SUBM_CLK_CTRL6_OFS                     0x58UL
#define SUBM_CLK_CTRL7_OFS                     0x5cUL

/* ==========subm_reset_ctrl0========== */

#define SUBM_RESET_CTRL0_QSPI_XIP2_FRTDEC_27                 BIT(27)                /*!< qspi_xip2_frtdec */

#define SUBM_RESET_CTRL0_QSPI_XIP0_FRTDEC_26                 BIT(26)                /*!< qspi_xip0_frtdec */

/* ==========subm_reset_ctrl1========== */

/* ==========subm_reset_ctrl2========== */

#define SUBM_RESET_CTRL2_HASH0_82                            BIT(18)                           /*!< hash0 */

#define SUBM_RESET_CTRL2_CRYP0_81                            BIT(17)                           /*!< cryp0 */

#define SUBM_RESET_CTRL2_ACRYP0_80                           BIT(16)                          /*!< acryp0 */

#define SUBM_RESET_CTRL2_TRNG0_79                            BIT(15)                           /*!< trng0 */

#define SUBM_RESET_CTRL2_BROM_78                             BIT(14)                            /*!< brom */

#define SUBM_RESET_CTRL2_EFUSE0_77                           BIT(13)                          /*!< efuse0 */

#define SUBM_RESET_CTRL2_HSM_UDMA_76                         BIT(12)                        /*!< hsm_udma */

#define SUBM_RESET_CTRL2_CORE0_PPI_75                        BIT(11)                       /*!< core0_ppi */

#define SUBM_RESET_CTRL2_BASIC_TIMER0_71                     BIT(7)                    /*!< basic_timer0 */

/* ==========subm_reset_ctrl3========== */

/* ==========subm_reset_ctrl4========== */

/* ==========subm_reset_ctrl5========== */

/* ==========subm_reset_ctrl6========== */

/* ==========subm_reset_ctrl7========== */

/* ==========subm_clk_ctrl0========== */

#define SUBM_CLK_CTRL0_QSPI_XIP2_FRTDEC_27                 BIT(27)                /*!< qspi_xip2_frtdec */

#define SUBM_CLK_CTRL0_QSPI_XIP0_FRTDEC_26                 BIT(26)                /*!< qspi_xip0_frtdec */

/* ==========subm_clk_ctrl1========== */

/* ==========subm_clk_ctrl2========== */

#define SUBM_CLK_CTRL2_HASH0_82                            BIT(18)                           /*!< hash0 */

#define SUBM_CLK_CTRL2_CRYP0_81                            BIT(17)                           /*!< cryp0 */

#define SUBM_CLK_CTRL2_ACRYP0_80                           BIT(16)                          /*!< acryp0 */

#define SUBM_CLK_CTRL2_TRNG0_79                            BIT(15)                           /*!< trng0 */

#define SUBM_CLK_CTRL2_BROM_78                             BIT(14)                            /*!< brom */

#define SUBM_CLK_CTRL2_EFUSE0_77                           BIT(13)                          /*!< efuse0 */

#define SUBM_CLK_CTRL2_HSM_UDMA_76                         BIT(12)                        /*!< hsm_udma */

#define SUBM_CLK_CTRL2_CORE0_PPI_75                        BIT(11)                       /*!< core0_ppi */

#define SUBM_CLK_CTRL2_BASIC_TIMER0_71                     BIT(7)                    /*!< basic_timer0 */

/* ==========subm_clk_ctrl3========== */

/* ==========subm_clk_ctrl4========== */

/* ==========subm_clk_ctrl5========== */

/* ==========subm_clk_ctrl6========== */

/* ==========subm_clk_ctrl7========== */

/* ==========misc_ctrl0========== */

#define MISC_CTRL0_QSPI_XIP2_FRTDEC_ABORT_EVENT        BIT(1)       /*!< qspi_xip2_frtdec_abort */

#define MISC_CTRL0_QSPI_XIP0_FRTDEC_ABORT_EVENT        BIT(0)       /*!< qspi_xip0_frtdec_abort */

/* ==========subm_reset_ctrl0========== */

#define SUBM_RESET_CTRL0_QSPI3_31                            BIT(31)                           /*!< qspi3 */

#define SUBM_RESET_CTRL0_QSPI_XIP2_30                        BIT(30)                       /*!< qspi_xip2 */

#define SUBM_RESET_CTRL0_QSPI_XIP1_29                        BIT(29)                       /*!< qspi_xip1 */

#define SUBM_RESET_CTRL0_QSPI_XIP0_28                        BIT(28)                       /*!< qspi_xip0 */

#define SUBM_RESET_CTRL0_I2C3_25                             BIT(25)                            /*!< i2c3 */

#define SUBM_RESET_CTRL0_I2C2_24                             BIT(24)                            /*!< i2c2 */

#define SUBM_RESET_CTRL0_I2C1_23                             BIT(23)                            /*!< i2c1 */

#define SUBM_RESET_CTRL0_I2C0_22                             BIT(22)                            /*!< i2c0 */

#define SUBM_RESET_CTRL0_USART12_21                          BIT(21)                         /*!< usart12 */

#define SUBM_RESET_CTRL0_USART11_20                          BIT(20)                         /*!< usart11 */

#define SUBM_RESET_CTRL0_USART10_19                          BIT(19)                         /*!< usart10 */

#define SUBM_RESET_CTRL0_USART9_18                           BIT(18)                          /*!< usart9 */

#define SUBM_RESET_CTRL0_USART8_17                           BIT(17)                          /*!< usart8 */

#define SUBM_RESET_CTRL0_USART7_16                           BIT(16)                          /*!< usart7 */

#define SUBM_RESET_CTRL0_USART6_15                           BIT(15)                          /*!< usart6 */

#define SUBM_RESET_CTRL0_USART5_14                           BIT(14)                          /*!< usart5 */

#define SUBM_RESET_CTRL0_USART4_13                           BIT(13)                          /*!< usart4 */

#define SUBM_RESET_CTRL0_USART3_12                           BIT(12)                          /*!< usart3 */

#define SUBM_RESET_CTRL0_USART2_11                           BIT(11)                          /*!< usart2 */

#define SUBM_RESET_CTRL0_USART1_10                           BIT(10)                          /*!< usart1 */

#define SUBM_RESET_CTRL0_USART0_9                            BIT(9)                           /*!< usart0 */

#define SUBM_RESET_CTRL0_OPAMP_6                             BIT(6)                            /*!< opamp */

#define SUBM_RESET_CTRL0_COMP_5                              BIT(5)                             /*!< comp */

#define SUBM_RESET_CTRL0_VREF_4                              BIT(4)                             /*!< vref */

#define SUBM_RESET_CTRL0_DAC_3                               BIT(3)                              /*!< dac */

#define SUBM_RESET_CTRL0_TSENS_2                             BIT(2)                            /*!< tsens */

#define SUBM_RESET_CTRL0_ADC_1                               BIT(1)                              /*!< adc */

#define SUBM_RESET_CTRL0_PID0_0                              BIT(0)                             /*!< pid0 */

/* ==========subm_reset_ctrl1========== */

#define SUBM_RESET_CTRL1_FLT_MACC0_63                        BIT(31)                       /*!< flt_macc0 */

#define SUBM_RESET_CTRL1_FILTER0_62                          BIT(30)                         /*!< filter0 */

#define SUBM_RESET_CTRL1_NACC0_61                            BIT(29)                           /*!< nacc0 */

#define SUBM_RESET_CTRL1_JPEG0_60                            BIT(28)                           /*!< jpeg0 */

#define SUBM_RESET_CTRL1_G2D0_59                             BIT(27)                            /*!< g2d0 */

#define SUBM_RESET_CTRL1_DCMI0_58                            BIT(26)                           /*!< dcmi0 */

#define SUBM_RESET_CTRL1_DISP0_57                            BIT(25)                           /*!< disp0 */

#define SUBM_RESET_CTRL1_I2C2ICB0_56                         BIT(24)                        /*!< i2c2icb0 */

#define SUBM_RESET_CTRL1_LGPIO0_55                           BIT(23)                          /*!< lgpio0 */

#define SUBM_RESET_CTRL1_ADVANCED_TIMER15_54                 BIT(22)                /*!< advanced_timer15 */

#define SUBM_RESET_CTRL1_ADVANCED_TIMER14_53                 BIT(21)                /*!< advanced_timer14 */

#define SUBM_RESET_CTRL1_ADVANCED_TIMER13_52                 BIT(20)                /*!< advanced_timer13 */

#define SUBM_RESET_CTRL1_ADVANCED_TIMER12_51                 BIT(19)                /*!< advanced_timer12 */

#define SUBM_RESET_CTRL1_ADVANCED_TIMER11_50                 BIT(18)                /*!< advanced_timer11 */

#define SUBM_RESET_CTRL1_ADVANCED_TIMER10_49                 BIT(17)                /*!< advanced_timer10 */

#define SUBM_RESET_CTRL1_ADVANCED_TIMER9_48                  BIT(16)                 /*!< advanced_timer9 */

#define SUBM_RESET_CTRL1_ADVANCED_TIMER8_47                  BIT(15)                 /*!< advanced_timer8 */

#define SUBM_RESET_CTRL1_ADVANCED_TIMER7_46                  BIT(14)                 /*!< advanced_timer7 */

#define SUBM_RESET_CTRL1_ADVANCED_TIMER6_45                  BIT(13)                 /*!< advanced_timer6 */

#define SUBM_RESET_CTRL1_ADVANCED_TIMER5_44                  BIT(12)                 /*!< advanced_timer5 */

#define SUBM_RESET_CTRL1_ADVANCED_TIMER4_43                  BIT(11)                 /*!< advanced_timer4 */

#define SUBM_RESET_CTRL1_ADVANCED_TIMER3_42                  BIT(10)                 /*!< advanced_timer3 */

#define SUBM_RESET_CTRL1_ADVANCED_TIMER2_41                  BIT(9)                 /*!< advanced_timer2 */

#define SUBM_RESET_CTRL1_ADVANCED_TIMER1_40                  BIT(8)                 /*!< advanced_timer1 */

#define SUBM_RESET_CTRL1_ADVANCED_TIMER0_39                  BIT(7)                 /*!< advanced_timer0 */

#define SUBM_RESET_CTRL1_SAI0_38                             BIT(6)                            /*!< sai0 */

#define SUBM_RESET_CTRL1_XKAN2_37                            BIT(5)                           /*!< xkan2 */

#define SUBM_RESET_CTRL1_XKAN1_36                            BIT(4)                           /*!< xkan1 */

#define SUBM_RESET_CTRL1_XKAN0_35                            BIT(3)                           /*!< xkan0 */

#define SUBM_RESET_CTRL1_QSPI6_34                            BIT(2)                           /*!< qspi6 */

#define SUBM_RESET_CTRL1_QSPI5_33                            BIT(1)                           /*!< qspi5 */

#define SUBM_RESET_CTRL1_QSPI4_32                            BIT(0)                           /*!< qspi4 */

/* ==========subm_reset_ctrl2========== */

#define SUBM_RESET_CTRL2_CTC0_95                             BIT(31)                            /*!< ctc0 */

#define SUBM_RESET_CTRL2_CAPC0_94                            BIT(30)                           /*!< capc0 */

#define SUBM_RESET_CTRL2_DFSDM0_93                           BIT(29)                          /*!< dfsdm0 */

#define SUBM_RESET_CTRL2_CEC0_92                             BIT(28)                            /*!< cec0 */

#define SUBM_RESET_CTRL2_SWPMI0_91                           BIT(27)                          /*!< swpmi0 */

#define SUBM_RESET_CTRL2_SPDIFRX0_90                         BIT(26)                        /*!< spdifrx0 */

#define SUBM_RESET_CTRL2_CORDIC0_89                          BIT(25)                         /*!< cordic0 */

#define SUBM_RESET_CTRL2_MDIOS0_88                           BIT(24)                          /*!< mdios0 */

#define SUBM_RESET_CTRL2_I3C0_87                             BIT(23)                            /*!< i3c0 */

#define SUBM_RESET_CTRL2_HS_SDIO0_86                         BIT(22)                        /*!< hs_sdio0 */

#define SUBM_RESET_CTRL2_SDIO0_85                            BIT(21)                           /*!< sdio0 */

#define SUBM_RESET_CTRL2_IOMUX_84                            BIT(20)                           /*!< iomux */

#define SUBM_RESET_CTRL2_SYS_UDMA_83                         BIT(19)                        /*!< sys_udma */

#define SUBM_RESET_CTRL2_PCRC0_74                            BIT(10)                           /*!< pcrc0 */

#define SUBM_RESET_CTRL2_SOC_GLUE_73                         BIT(9)                        /*!< soc_glue */

#define SUBM_RESET_CTRL2_IDU_72                              BIT(8)                             /*!< idu */

#define SUBM_RESET_CTRL2_XUC0_68                             BIT(4)                            /*!< xuc0 */

#define SUBM_RESET_CTRL2_XEC_GEN20_66                        BIT(2)                       /*!< xec_gen20 */

#define SUBM_RESET_CTRL2_GMC0_65                             BIT(1)                            /*!< gmc0 */

#define SUBM_RESET_CTRL2_FFT0_64                             BIT(0)                            /*!< fft0 */

/* ==========subm_reset_ctrl3========== */

#define SUBM_RESET_CTRL3_ATB2AXI0_100                        BIT(4)                       /*!< atb2axi0 */

#define SUBM_RESET_CTRL3_SYS_CACHE_99                        BIT(3)                       /*!< sys_cache */

#define SUBM_RESET_CTRL3_ACC_UDMA1_98                        BIT(2)                       /*!< acc_udma1 */

#define SUBM_RESET_CTRL3_FLT_MACC_UDMA_97                    BIT(1)                   /*!< flt_macc_udma */

#define SUBM_RESET_CTRL3_ACC_UDMA0_96                        BIT(0)                       /*!< acc_udma0 */

/* ==========subm_reset_ctrl4========== */

/* ==========subm_reset_ctrl5========== */

/* ==========subm_reset_ctrl6========== */

/* ==========subm_reset_ctrl7========== */

/* ==========subm_clk_ctrl0========== */

#define SUBM_CLK_CTRL0_QSPI3_31                            BIT(31)                           /*!< qspi3 */

#define SUBM_CLK_CTRL0_QSPI_XIP2_30                        BIT(30)                       /*!< qspi_xip2 */

#define SUBM_CLK_CTRL0_QSPI_XIP1_29                        BIT(29)                       /*!< qspi_xip1 */

#define SUBM_CLK_CTRL0_QSPI_XIP0_28                        BIT(28)                       /*!< qspi_xip0 */

#define SUBM_CLK_CTRL0_I2C3_25                             BIT(25)                            /*!< i2c3 */

#define SUBM_CLK_CTRL0_I2C2_24                             BIT(24)                            /*!< i2c2 */

#define SUBM_CLK_CTRL0_I2C1_23                             BIT(23)                            /*!< i2c1 */

#define SUBM_CLK_CTRL0_I2C0_22                             BIT(22)                            /*!< i2c0 */

#define SUBM_CLK_CTRL0_USART12_21                          BIT(21)                         /*!< usart12 */

#define SUBM_CLK_CTRL0_USART11_20                          BIT(20)                         /*!< usart11 */

#define SUBM_CLK_CTRL0_USART10_19                          BIT(19)                         /*!< usart10 */

#define SUBM_CLK_CTRL0_USART9_18                           BIT(18)                          /*!< usart9 */

#define SUBM_CLK_CTRL0_USART8_17                           BIT(17)                          /*!< usart8 */

#define SUBM_CLK_CTRL0_USART7_16                           BIT(16)                          /*!< usart7 */

#define SUBM_CLK_CTRL0_USART6_15                           BIT(15)                          /*!< usart6 */

#define SUBM_CLK_CTRL0_USART5_14                           BIT(14)                          /*!< usart5 */

#define SUBM_CLK_CTRL0_USART4_13                           BIT(13)                          /*!< usart4 */

#define SUBM_CLK_CTRL0_USART3_12                           BIT(12)                          /*!< usart3 */

#define SUBM_CLK_CTRL0_USART2_11                           BIT(11)                          /*!< usart2 */

#define SUBM_CLK_CTRL0_USART1_10                           BIT(10)                          /*!< usart1 */

#define SUBM_CLK_CTRL0_USART0_9                            BIT(9)                           /*!< usart0 */

#define SUBM_CLK_CTRL0_OPAMP_6                             BIT(6)                            /*!< opamp */

#define SUBM_CLK_CTRL0_COMP_5                              BIT(5)                             /*!< comp */

#define SUBM_CLK_CTRL0_VREF_4                              BIT(4)                             /*!< vref */

#define SUBM_CLK_CTRL0_DAC_3                               BIT(3)                              /*!< dac */

#define SUBM_CLK_CTRL0_TSENS_2                             BIT(2)                            /*!< tsens */

#define SUBM_CLK_CTRL0_ADC_1                               BIT(1)                              /*!< adc */

#define SUBM_CLK_CTRL0_PID0_0                              BIT(0)                             /*!< pid0 */

/* ==========subm_clk_ctrl1========== */

#define SUBM_CLK_CTRL1_FLT_MACC0_63                        BIT(31)                       /*!< flt_macc0 */

#define SUBM_CLK_CTRL1_FILTER0_62                          BIT(30)                         /*!< filter0 */

#define SUBM_CLK_CTRL1_NACC0_61                            BIT(29)                           /*!< nacc0 */

#define SUBM_CLK_CTRL1_JPEG0_60                            BIT(28)                           /*!< jpeg0 */

#define SUBM_CLK_CTRL1_G2D0_59                             BIT(27)                            /*!< g2d0 */

#define SUBM_CLK_CTRL1_DCMI0_58                            BIT(26)                           /*!< dcmi0 */

#define SUBM_CLK_CTRL1_DISP0_57                            BIT(25)                           /*!< disp0 */

#define SUBM_CLK_CTRL1_I2C2ICB0_56                         BIT(24)                        /*!< i2c2icb0 */

#define SUBM_CLK_CTRL1_LGPIO0_55                           BIT(23)                          /*!< lgpio0 */

#define SUBM_CLK_CTRL1_ADVANCED_TIMER15_54                 BIT(22)                /*!< advanced_timer15 */

#define SUBM_CLK_CTRL1_ADVANCED_TIMER14_53                 BIT(21)                /*!< advanced_timer14 */

#define SUBM_CLK_CTRL1_ADVANCED_TIMER13_52                 BIT(20)                /*!< advanced_timer13 */

#define SUBM_CLK_CTRL1_ADVANCED_TIMER12_51                 BIT(19)                /*!< advanced_timer12 */

#define SUBM_CLK_CTRL1_ADVANCED_TIMER11_50                 BIT(18)                /*!< advanced_timer11 */

#define SUBM_CLK_CTRL1_ADVANCED_TIMER10_49                 BIT(17)                /*!< advanced_timer10 */

#define SUBM_CLK_CTRL1_ADVANCED_TIMER9_48                  BIT(16)                 /*!< advanced_timer9 */

#define SUBM_CLK_CTRL1_ADVANCED_TIMER8_47                  BIT(15)                 /*!< advanced_timer8 */

#define SUBM_CLK_CTRL1_ADVANCED_TIMER7_46                  BIT(14)                 /*!< advanced_timer7 */

#define SUBM_CLK_CTRL1_ADVANCED_TIMER6_45                  BIT(13)                 /*!< advanced_timer6 */

#define SUBM_CLK_CTRL1_ADVANCED_TIMER5_44                  BIT(12)                 /*!< advanced_timer5 */

#define SUBM_CLK_CTRL1_ADVANCED_TIMER4_43                  BIT(11)                 /*!< advanced_timer4 */

#define SUBM_CLK_CTRL1_ADVANCED_TIMER3_42                  BIT(10)                 /*!< advanced_timer3 */

#define SUBM_CLK_CTRL1_ADVANCED_TIMER2_41                  BIT(9)                 /*!< advanced_timer2 */

#define SUBM_CLK_CTRL1_ADVANCED_TIMER1_40                  BIT(8)                 /*!< advanced_timer1 */

#define SUBM_CLK_CTRL1_ADVANCED_TIMER0_39                  BIT(7)                 /*!< advanced_timer0 */

#define SUBM_CLK_CTRL1_SAI0_38                             BIT(6)                            /*!< sai0 */

#define SUBM_CLK_CTRL1_XKAN2_37                            BIT(5)                           /*!< xkan2 */

#define SUBM_CLK_CTRL1_XKAN1_36                            BIT(4)                           /*!< xkan1 */

#define SUBM_CLK_CTRL1_XKAN0_35                            BIT(3)                           /*!< xkan0 */

#define SUBM_CLK_CTRL1_QSPI6_34                            BIT(2)                           /*!< qspi6 */

#define SUBM_CLK_CTRL1_QSPI5_33                            BIT(1)                           /*!< qspi5 */

#define SUBM_CLK_CTRL1_QSPI4_32                            BIT(0)                           /*!< qspi4 */

/* ==========subm_clk_ctrl2========== */

#define SUBM_CLK_CTRL2_CTC0_95                             BIT(31)                            /*!< ctc0 */

#define SUBM_CLK_CTRL2_CAPC0_94                            BIT(30)                           /*!< capc0 */

#define SUBM_CLK_CTRL2_DFSDM0_93                           BIT(29)                          /*!< dfsdm0 */

#define SUBM_CLK_CTRL2_CEC0_92                             BIT(28)                            /*!< cec0 */

#define SUBM_CLK_CTRL2_SWPMI0_91                           BIT(27)                          /*!< swpmi0 */

#define SUBM_CLK_CTRL2_SPDIFRX0_90                         BIT(26)                        /*!< spdifrx0 */

#define SUBM_CLK_CTRL2_CORDIC0_89                          BIT(25)                         /*!< cordic0 */

#define SUBM_CLK_CTRL2_MDIOS0_88                           BIT(24)                          /*!< mdios0 */

#define SUBM_CLK_CTRL2_I3C0_87                             BIT(23)                            /*!< i3c0 */

#define SUBM_CLK_CTRL2_HS_SDIO0_86                         BIT(22)                        /*!< hs_sdio0 */

#define SUBM_CLK_CTRL2_SDIO0_85                            BIT(21)                           /*!< sdio0 */

#define SUBM_CLK_CTRL2_IOMUX_84                            BIT(20)                           /*!< iomux */

#define SUBM_CLK_CTRL2_SYS_UDMA_83                         BIT(19)                        /*!< sys_udma */

#define SUBM_CLK_CTRL2_PCRC0_74                            BIT(10)                           /*!< pcrc0 */

#define SUBM_CLK_CTRL2_SOC_GLUE_73                         BIT(9)                        /*!< soc_glue */

#define SUBM_CLK_CTRL2_IDU_72                              BIT(8)                             /*!< idu */

#define SUBM_CLK_CTRL2_XUC0_68                             BIT(4)                            /*!< xuc0 */

#define SUBM_CLK_CTRL2_XEC_GEN20_66                        BIT(2)                       /*!< xec_gen20 */

#define SUBM_CLK_CTRL2_GMC0_65                             BIT(1)                            /*!< gmc0 */

#define SUBM_CLK_CTRL2_FFT0_64                             BIT(0)                            /*!< fft0 */

/* ==========subm_clk_ctrl3========== */

#define SUBM_CLK_CTRL3_ATB2AXI0_100                        BIT(4)                       /*!< atb2axi0 */

#define SUBM_CLK_CTRL3_SYS_CACHE_99                        BIT(3)                       /*!< sys_cache */

#define SUBM_CLK_CTRL3_ACC_UDMA1_98                        BIT(2)                       /*!< acc_udma1 */

#define SUBM_CLK_CTRL3_FLT_MACC_UDMA_97                    BIT(1)                   /*!< flt_macc_udma */

#define SUBM_CLK_CTRL3_ACC_UDMA0_96                        BIT(0)                       /*!< acc_udma0 */

/* ==========subm_clk_ctrl4========== */

/* ==========subm_clk_ctrl5========== */

/* ==========subm_clk_ctrl6========== */

/* ==========subm_clk_ctrl7========== */

/* ==========clk_ctrl_sys_pll_clk_s========== */

#define CLK_CTRL_SYS_PLL_CLK_S_SYS_PLL_CLK_S_MUX_SEL               BITS(0,1)              /*!< sys_pll_clk_s_mux */

/* ==========clk_ctrl_sys_pll_clk_div2========== */

#define CLK_CTRL_SYS_PLL_CLK_DIV2_SYS_PLL_CLK_DIV2_DIV                BITS(0,1)               /*!< sys_pll_clk2 */

/* ==========clk_ctrl_core1_pll_clk_s========== */

#define CLK_CTRL_CORE1_PLL_CLK_S_CORE1_PLL_CLK_S_MUX_SEL             BITS(0,1)            /*!< core1_pll_clk_s_mux */

/* ==========clk_ctrl_xuc_pll_clk_s========== */

#define CLK_CTRL_XUC_PLL_CLK_S_XUC_PLL_CLK_S_MUX_SEL               BITS(0,1)              /*!< xuc_pll_clk_s_mux */

/* ==========clk_ctrl_sys_clk========== */

#define CLK_CTRL_SYS_CLK_SYS_CLK_MUX_SEL                     BITS(0,2)                    /*!< sys_clk_mux */

/* ==========clk_ctrl_sys_intf_clk========== */

#define CLK_CTRL_SYS_INTF_CLK_SYS_INTF_CLK_MUX_SEL                BITS(0,2)               /*!< sys_intf_clk_mux */

/* ==========clk_ctrl_cluster1_clk========== */

#define CLK_CTRL_CLUSTER1_CLK_CLUSTER1_CLK_MUX_SEL                BITS(0,2)               /*!< cluster1_clk_mux */

/* ==========clk_ctrl_cluster2_clk========== */

#define CLK_CTRL_CLUSTER2_CLK_CLUSTER2_CLK_MUX_SEL                BITS(0,2)               /*!< cluster2_clk_mux */

/* ==========clk_ctrl_nacc0_clk_s========== */

#define CLK_CTRL_NACC0_CLK_S_NACC0_CLK_S_MUX_SEL                 BITS(0,2)                /*!< nacc0_clk_s_mux */

/* ==========clk_ctrl_sai0_s0_clk_s========== */

#define CLK_CTRL_SAI0_S0_CLK_S_SAI0_S0_CLK_S_MUX_SEL               BITS(0,3)              /*!< sai0_s0_clk_s_mux */

/* ==========clk_ctrl_sai0_s1_clk_s========== */

#define CLK_CTRL_SAI0_S1_CLK_S_SAI0_S1_CLK_S_MUX_SEL               BITS(0,3)              /*!< sai0_s1_clk_s_mux */

/* ==========clk_ctrl_sai0_s2_clk_s========== */

#define CLK_CTRL_SAI0_S2_CLK_S_SAI0_S2_CLK_S_MUX_SEL               BITS(0,3)              /*!< sai0_s2_clk_s_mux */

/* ==========clk_ctrl_sai0_s3_clk_s========== */

#define CLK_CTRL_SAI0_S3_CLK_S_SAI0_S3_CLK_S_MUX_SEL               BITS(0,3)              /*!< sai0_s3_clk_s_mux */

/* ==========clk_ctrl_spdifrx0_clk_s========== */

#define CLK_CTRL_SPDIFRX0_CLK_S_SPDIFRX0_CLK_S_MUX_SEL              BITS(0,3)             /*!< spdifrx0_clk_s_mux */

/* ==========clk_ctrl_disp_pixel_clk_s========== */

#define CLK_CTRL_DISP_PIXEL_CLK_S_DISP_PIXEL_CLK_S_MUX_SEL            BITS(0,2)           /*!< disp_pixel_clk_s_mux */

/* ==========clk_ctrl_dcmi_pixel_clk_s========== */

#define CLK_CTRL_DCMI_PIXEL_CLK_S_DCMI_PIXEL_CLK_S_MUX_SEL            BITS(0,2)           /*!< dcmi_pixel_clk_s_mux */

/* ==========clk_ctrl_xec_sys_clk_s========== */

#define CLK_CTRL_XEC_SYS_CLK_S_XEC_SYS_CLK_S_MUX_SEL               BITS(0,2)              /*!< xec_sys_clk_s_mux */

/* ==========clk_ctrl_xec_rmii_clk_s========== */

#define CLK_CTRL_XEC_RMII_CLK_S_XEC_RMII_CLK_S_MUX_SEL              BITS(0,2)             /*!< xec_rmii_clk_s_mux */

/* ==========clk_ctrl_xuc_clk_s========== */

#define CLK_CTRL_XUC_CLK_S_XUC_CLK_S_MUX_SEL                   BITS(0,2)                  /*!< xuc_clk_s_mux */

/* ==========clk_ctrl_bkdr_efuse_clk_s========== */

#define CLK_CTRL_BKDR_EFUSE_CLK_S_BKDR_EFUSE_CLK_S_MUX_SEL            BITS(0,1)           /*!< bkdr_efuse_clk_s_mux */

/* ==========clk_ctrl_ctc0_clk_s========== */

#define CLK_CTRL_CTC0_CLK_S_CTC0_CLK_S_MUX_SEL                  BITS(0,3)                 /*!< ctc0_clk_s_mux */

/* ==========clk_ctrl_sys_clk_dft_div========== */

#define CLK_CTRL_SYS_CLK_DFT_DIV_SYS_CLK_DFT_DIV_DIV                 BITS(0,1)                /*!< sys_clk_dft */

/* ==========clk_ctrl_sys_intf_clk_dft_div========== */

#define CLK_CTRL_SYS_INTF_CLK_DFT_DIV_SYS_INTF_CLK_DFT_DIV_DIV            BITS(0,1)           /*!< sys_intf_clk_dft */

/* ==========clk_ctrl_pad_clk_dft_div========== */

#define CLK_CTRL_PAD_CLK_DFT_DIV_PAD_CLK_DFT_DIV_1_DIV               BITS(0,1)              /*!< pad_clk_dft_1 */

/* ==========clk_ctrl_pad_clk_dft_div========== */

#define CLK_CTRL_PAD_CLK_DFT_DIV_PAD_CLK_DFT_DIV_2_DIV               BITS(0,1)              /*!< pad_clk_dft_2 */

/* ==========clk_ctrl_g2d0_clk_i========== */

#define CLK_CTRL_G2D0_CLK_I_G2D0_CLK_I_DIV                      BITS(0,7)                     /*!< g2d0_clk_i */

/* ==========clk_ctrl_jpeg0_clk_i========== */

#define CLK_CTRL_JPEG0_CLK_I_JPEG0_CLK_I_DIV                     BITS(0,7)                    /*!< jpeg0_clk_i */

/* ==========clk_ctrl_flt_macc0_clk_i========== */

#define CLK_CTRL_FLT_MACC0_CLK_I_FLT_MACC0_CLK_I_DIV                 BITS(0,7)                /*!< flt_macc0_clk_i */

/* ==========clk_ctrl_fft0_clk_i========== */

#define CLK_CTRL_FFT0_CLK_I_FFT0_CLK_I_DIV                      BITS(0,7)                     /*!< fft0_clk_i */

/* ==========clk_ctrl_idu_clk_i========== */

#define CLK_CTRL_IDU_CLK_I_IDU_CLK_I_DIV                       BITS(0,7)                      /*!< idu_clk_i */

/* ==========clk_ctrl_soc_glue_clk_i========== */

#define CLK_CTRL_SOC_GLUE_CLK_I_SOC_GLUE_CLK_I_DIV                  BITS(0,7)                 /*!< soc_glue_clk_i */

/* ==========clk_ctrl_hsm_udma_clk_i========== */

#define CLK_CTRL_HSM_UDMA_CLK_I_HSM_UDMA_CLK_I_DIV                  BITS(0,7)                 /*!< hsm_udma_clk_i */

/* ==========clk_ctrl_sys_udma_clk_i========== */

#define CLK_CTRL_SYS_UDMA_CLK_I_SYS_UDMA_CLK_I_DIV                  BITS(0,7)                 /*!< sys_udma_clk_i */

/* ==========clk_ctrl_acc_udma0_clk_i========== */

#define CLK_CTRL_ACC_UDMA0_CLK_I_ACC_UDMA0_CLK_I_DIV                 BITS(0,7)                /*!< acc_udma0_clk_i */

/* ==========clk_ctrl_acc_udma1_clk_i========== */

#define CLK_CTRL_ACC_UDMA1_CLK_I_ACC_UDMA1_CLK_I_DIV                 BITS(0,7)                /*!< acc_udma1_clk_i */

/* ==========clk_ctrl_flt_macc_udma_clk_i========== */

#define CLK_CTRL_FLT_MACC_UDMA_CLK_I_FLT_MACC_UDMA_CLK_I_DIV             BITS(0,7)            /*!< flt_macc_udma_clk_i */

/* ==========clk_ctrl_atb2axi_clk_i========== */

#define CLK_CTRL_ATB2AXI_CLK_I_ATB2AXI_CLK_I_DIV                   BITS(0,7)                  /*!< atb2axi_clk_i */

/* ==========clk_ctrl_hsm_rtc_clk_i========== */

#define CLK_CTRL_HSM_RTC_CLK_I_HSM_RTC_CLK_I_DIV                   BITS(0,7)                  /*!< hsm_rtc_clk_i */

/* ==========clk_ctrl_nacc0_clk_i========== */

#define CLK_CTRL_NACC0_CLK_I_NACC0_CLK_I_DIV                     BITS(0,7)                    /*!< nacc0_clk_i */

/* ==========clk_ctrl_filter0_clk_i========== */

#define CLK_CTRL_FILTER0_CLK_I_FILTER0_CLK_I_DIV                   BITS(0,7)                  /*!< filter0_clk_i */

/* ==========clk_ctrl_iomux_clk_i========== */

#define CLK_CTRL_IOMUX_CLK_I_IOMUX_CLK_I_DIV                     BITS(0,7)                    /*!< iomux_clk_i */

/* ==========clk_ctrl_usart0_clk_i========== */

#define CLK_CTRL_USART0_CLK_I_USART0_CLK_I_DIV                    BITS(0,7)                   /*!< usart0_clk_i */

/* ==========clk_ctrl_usart0_intf_clk_i========== */

#define CLK_CTRL_USART0_INTF_CLK_I_USART0_INTF_CLK_I_DIV               BITS(0,7)              /*!< usart0_intf_clk_i */

/* ==========clk_ctrl_usart1_clk_i========== */

#define CLK_CTRL_USART1_CLK_I_USART1_CLK_I_DIV                    BITS(0,7)                   /*!< usart1_clk_i */

/* ==========clk_ctrl_usart1_intf_clk_i========== */

#define CLK_CTRL_USART1_INTF_CLK_I_USART1_INTF_CLK_I_DIV               BITS(0,7)              /*!< usart1_intf_clk_i */

/* ==========clk_ctrl_usart2_clk_i========== */

#define CLK_CTRL_USART2_CLK_I_USART2_CLK_I_DIV                    BITS(0,7)                   /*!< usart2_clk_i */

/* ==========clk_ctrl_usart2_intf_clk_i========== */

#define CLK_CTRL_USART2_INTF_CLK_I_USART2_INTF_CLK_I_DIV               BITS(0,7)              /*!< usart2_intf_clk_i */

/* ==========clk_ctrl_usart3_clk_i========== */

#define CLK_CTRL_USART3_CLK_I_USART3_CLK_I_DIV                    BITS(0,7)                   /*!< usart3_clk_i */

/* ==========clk_ctrl_usart3_intf_clk_i========== */

#define CLK_CTRL_USART3_INTF_CLK_I_USART3_INTF_CLK_I_DIV               BITS(0,7)              /*!< usart3_intf_clk_i */

/* ==========clk_ctrl_usart4_clk_i========== */

#define CLK_CTRL_USART4_CLK_I_USART4_CLK_I_DIV                    BITS(0,7)                   /*!< usart4_clk_i */

/* ==========clk_ctrl_usart4_intf_clk_i========== */

#define CLK_CTRL_USART4_INTF_CLK_I_USART4_INTF_CLK_I_DIV               BITS(0,7)              /*!< usart4_intf_clk_i */

/* ==========clk_ctrl_usart5_clk_i========== */

#define CLK_CTRL_USART5_CLK_I_USART5_CLK_I_DIV                    BITS(0,7)                   /*!< usart5_clk_i */

/* ==========clk_ctrl_usart5_intf_clk_i========== */

#define CLK_CTRL_USART5_INTF_CLK_I_USART5_INTF_CLK_I_DIV               BITS(0,7)              /*!< usart5_intf_clk_i */

/* ==========clk_ctrl_usart6_clk_i========== */

#define CLK_CTRL_USART6_CLK_I_USART6_CLK_I_DIV                    BITS(0,7)                   /*!< usart6_clk_i */

/* ==========clk_ctrl_usart6_intf_clk_i========== */

#define CLK_CTRL_USART6_INTF_CLK_I_USART6_INTF_CLK_I_DIV               BITS(0,7)              /*!< usart6_intf_clk_i */

/* ==========clk_ctrl_usart7_clk_i========== */

#define CLK_CTRL_USART7_CLK_I_USART7_CLK_I_DIV                    BITS(0,7)                   /*!< usart7_clk_i */

/* ==========clk_ctrl_usart7_intf_clk_i========== */

#define CLK_CTRL_USART7_INTF_CLK_I_USART7_INTF_CLK_I_DIV               BITS(0,7)              /*!< usart7_intf_clk_i */

/* ==========clk_ctrl_usart8_clk_i========== */

#define CLK_CTRL_USART8_CLK_I_USART8_CLK_I_DIV                    BITS(0,7)                   /*!< usart8_clk_i */

/* ==========clk_ctrl_usart8_intf_clk_i========== */

#define CLK_CTRL_USART8_INTF_CLK_I_USART8_INTF_CLK_I_DIV               BITS(0,7)              /*!< usart8_intf_clk_i */

/* ==========clk_ctrl_usart9_clk_i========== */

#define CLK_CTRL_USART9_CLK_I_USART9_CLK_I_DIV                    BITS(0,7)                   /*!< usart9_clk_i */

/* ==========clk_ctrl_usart9_intf_clk_i========== */

#define CLK_CTRL_USART9_INTF_CLK_I_USART9_INTF_CLK_I_DIV               BITS(0,7)              /*!< usart9_intf_clk_i */

/* ==========clk_ctrl_usart10_clk_i========== */

#define CLK_CTRL_USART10_CLK_I_USART10_CLK_I_DIV                   BITS(0,7)                  /*!< usart10_clk_i */

/* ==========clk_ctrl_usart10_intf_clk_i========== */

#define CLK_CTRL_USART10_INTF_CLK_I_USART10_INTF_CLK_I_DIV              BITS(0,7)             /*!< usart10_intf_clk_i */

/* ==========clk_ctrl_usart11_clk_i========== */

#define CLK_CTRL_USART11_CLK_I_USART11_CLK_I_DIV                   BITS(0,7)                  /*!< usart11_clk_i */

/* ==========clk_ctrl_usart11_intf_clk_i========== */

#define CLK_CTRL_USART11_INTF_CLK_I_USART11_INTF_CLK_I_DIV              BITS(0,7)             /*!< usart11_intf_clk_i */

/* ==========clk_ctrl_usart12_clk_i========== */

#define CLK_CTRL_USART12_CLK_I_USART12_CLK_I_DIV                   BITS(0,7)                  /*!< usart12_clk_i */

/* ==========clk_ctrl_usart12_intf_clk_i========== */

#define CLK_CTRL_USART12_INTF_CLK_I_USART12_INTF_CLK_I_DIV              BITS(0,7)             /*!< usart12_intf_clk_i */

/* ==========clk_ctrl_pid0_clk_i========== */

#define CLK_CTRL_PID0_CLK_I_PID0_CLK_I_DIV                      BITS(0,7)                     /*!< pid0_clk_i */

/* ==========clk_ctrl_i2c0_clk_i========== */

#define CLK_CTRL_I2C0_CLK_I_I2C0_CLK_I_DIV                      BITS(0,7)                     /*!< i2c0_clk_i */

/* ==========clk_ctrl_i2c0_intf_clk_i========== */

#define CLK_CTRL_I2C0_INTF_CLK_I_I2C0_INTF_CLK_I_DIV                 BITS(0,7)                /*!< i2c0_intf_clk_i */

/* ==========clk_ctrl_i2c1_clk_i========== */

#define CLK_CTRL_I2C1_CLK_I_I2C1_CLK_I_DIV                      BITS(0,7)                     /*!< i2c1_clk_i */

/* ==========clk_ctrl_i2c1_intf_clk_i========== */

#define CLK_CTRL_I2C1_INTF_CLK_I_I2C1_INTF_CLK_I_DIV                 BITS(0,7)                /*!< i2c1_intf_clk_i */

/* ==========clk_ctrl_i2c2_clk_i========== */

#define CLK_CTRL_I2C2_CLK_I_I2C2_CLK_I_DIV                      BITS(0,7)                     /*!< i2c2_clk_i */

/* ==========clk_ctrl_i2c2_intf_clk_i========== */

#define CLK_CTRL_I2C2_INTF_CLK_I_I2C2_INTF_CLK_I_DIV                 BITS(0,7)                /*!< i2c2_intf_clk_i */

/* ==========clk_ctrl_i2c3_clk_i========== */

#define CLK_CTRL_I2C3_CLK_I_I2C3_CLK_I_DIV                      BITS(0,7)                     /*!< i2c3_clk_i */

/* ==========clk_ctrl_i2c3_intf_clk_i========== */

#define CLK_CTRL_I2C3_INTF_CLK_I_I2C3_INTF_CLK_I_DIV                 BITS(0,7)                /*!< i2c3_intf_clk_i */

/* ==========clk_ctrl_i3c0_clk_i========== */

#define CLK_CTRL_I3C0_CLK_I_I3C0_CLK_I_DIV                      BITS(0,7)                     /*!< i3c0_clk_i */

/* ==========clk_ctrl_i3c0_intf_clk_i========== */

#define CLK_CTRL_I3C0_INTF_CLK_I_I3C0_INTF_CLK_I_DIV                 BITS(0,7)                /*!< i3c0_intf_clk_i */

/* ==========clk_ctrl_qspi_xip0_clk_i========== */

#define CLK_CTRL_QSPI_XIP0_CLK_I_QSPI_XIP0_CLK_I_DIV                 BITS(0,7)                /*!< qspi_xip0_clk_i */

/* ==========clk_ctrl_qspi_xip0_intf_clk_i========== */

#define CLK_CTRL_QSPI_XIP0_INTF_CLK_I_QSPI_XIP0_INTF_CLK_I_DIV            BITS(0,7)           /*!< qspi_xip0_intf_clk_i */

/* ==========clk_ctrl_qspi_xip1_clk_i========== */

#define CLK_CTRL_QSPI_XIP1_CLK_I_QSPI_XIP1_CLK_I_DIV                 BITS(0,7)                /*!< qspi_xip1_clk_i */

/* ==========clk_ctrl_qspi_xip1_intf_clk_i========== */

#define CLK_CTRL_QSPI_XIP1_INTF_CLK_I_QSPI_XIP1_INTF_CLK_I_DIV            BITS(0,7)           /*!< qspi_xip1_intf_clk_i */

/* ==========clk_ctrl_qspi_xip2_clk_i========== */

#define CLK_CTRL_QSPI_XIP2_CLK_I_QSPI_XIP2_CLK_I_DIV                 BITS(0,7)                /*!< qspi_xip2_clk_i */

/* ==========clk_ctrl_qspi_xip2_intf_clk_i========== */

#define CLK_CTRL_QSPI_XIP2_INTF_CLK_I_QSPI_XIP2_INTF_CLK_I_DIV            BITS(0,7)           /*!< qspi_xip2_intf_clk_i */

/* ==========clk_ctrl_qspi3_clk_i========== */

#define CLK_CTRL_QSPI3_CLK_I_QSPI3_CLK_I_DIV                     BITS(0,7)                    /*!< qspi3_clk_i */

/* ==========clk_ctrl_qspi3_intf_clk_i========== */

#define CLK_CTRL_QSPI3_INTF_CLK_I_QSPI3_INTF_CLK_I_DIV                BITS(0,7)               /*!< qspi3_intf_clk_i */

/* ==========clk_ctrl_qspi4_clk_i========== */

#define CLK_CTRL_QSPI4_CLK_I_QSPI4_CLK_I_DIV                     BITS(0,7)                    /*!< qspi4_clk_i */

/* ==========clk_ctrl_qspi4_intf_clk_i========== */

#define CLK_CTRL_QSPI4_INTF_CLK_I_QSPI4_INTF_CLK_I_DIV                BITS(0,7)               /*!< qspi4_intf_clk_i */

/* ==========clk_ctrl_qspi5_clk_i========== */

#define CLK_CTRL_QSPI5_CLK_I_QSPI5_CLK_I_DIV                     BITS(0,7)                    /*!< qspi5_clk_i */

/* ==========clk_ctrl_qspi5_intf_clk_i========== */

#define CLK_CTRL_QSPI5_INTF_CLK_I_QSPI5_INTF_CLK_I_DIV                BITS(0,7)               /*!< qspi5_intf_clk_i */

/* ==========clk_ctrl_qspi6_clk_i========== */

#define CLK_CTRL_QSPI6_CLK_I_QSPI6_CLK_I_DIV                     BITS(0,7)                    /*!< qspi6_clk_i */

/* ==========clk_ctrl_qspi6_intf_clk_i========== */

#define CLK_CTRL_QSPI6_INTF_CLK_I_QSPI6_INTF_CLK_I_DIV                BITS(0,7)               /*!< qspi6_intf_clk_i */

/* ==========clk_ctrl_xkan0_clk_i========== */

#define CLK_CTRL_XKAN0_CLK_I_XKAN0_CLK_I_DIV                     BITS(0,7)                    /*!< xkan0_clk_i */

/* ==========clk_ctrl_xkan0_intf_clk_i========== */

#define CLK_CTRL_XKAN0_INTF_CLK_I_XKAN0_INTF_CLK_I_DIV                BITS(0,7)               /*!< xkan0_intf_clk_i */

/* ==========clk_ctrl_xkan1_clk_i========== */

#define CLK_CTRL_XKAN1_CLK_I_XKAN1_CLK_I_DIV                     BITS(0,7)                    /*!< xkan1_clk_i */

/* ==========clk_ctrl_xkan1_intf_clk_i========== */

#define CLK_CTRL_XKAN1_INTF_CLK_I_XKAN1_INTF_CLK_I_DIV                BITS(0,7)               /*!< xkan1_intf_clk_i */

/* ==========clk_ctrl_xkan2_clk_i========== */

#define CLK_CTRL_XKAN2_CLK_I_XKAN2_CLK_I_DIV                     BITS(0,7)                    /*!< xkan2_clk_i */

/* ==========clk_ctrl_xkan2_intf_clk_i========== */

#define CLK_CTRL_XKAN2_INTF_CLK_I_XKAN2_INTF_CLK_I_DIV                BITS(0,7)               /*!< xkan2_intf_clk_i */

/* ==========clk_ctrl_sai0_clk_i========== */

#define CLK_CTRL_SAI0_CLK_I_SAI0_CLK_I_DIV                      BITS(0,7)                     /*!< sai0_clk_i */

/* ==========clk_ctrl_sai0_s0_intf_clk_i========== */

#define CLK_CTRL_SAI0_S0_INTF_CLK_I_SAI0_S0_INTF_CLK_I_DIV              BITS(0,7)             /*!< sai0_s0_intf_clk_i */

/* ==========clk_ctrl_sai0_s1_intf_clk_i========== */

#define CLK_CTRL_SAI0_S1_INTF_CLK_I_SAI0_S1_INTF_CLK_I_DIV              BITS(0,7)             /*!< sai0_s1_intf_clk_i */

/* ==========clk_ctrl_sai0_s2_intf_clk_i========== */

#define CLK_CTRL_SAI0_S2_INTF_CLK_I_SAI0_S2_INTF_CLK_I_DIV              BITS(0,7)             /*!< sai0_s2_intf_clk_i */

/* ==========clk_ctrl_sai0_s3_intf_clk_i========== */

#define CLK_CTRL_SAI0_S3_INTF_CLK_I_SAI0_S3_INTF_CLK_I_DIV              BITS(0,7)             /*!< sai0_s3_intf_clk_i */

/* ==========clk_ctrl_lgpio0_clk_i========== */

#define CLK_CTRL_LGPIO0_CLK_I_LGPIO0_CLK_I_DIV                    BITS(0,7)                   /*!< lgpio0_clk_i */

/* ==========clk_ctrl_advanced_timer0_clk_i========== */

#define CLK_CTRL_ADVANCED_TIMER0_CLK_I_ADVANCED_TIMER0_CLK_I_DIV           BITS(0,7)          /*!< advanced_timer0_clk_i */

/* ==========clk_ctrl_advanced_timer1_clk_i========== */

#define CLK_CTRL_ADVANCED_TIMER1_CLK_I_ADVANCED_TIMER1_CLK_I_DIV           BITS(0,7)          /*!< advanced_timer1_clk_i */

/* ==========clk_ctrl_advanced_timer2_clk_i========== */

#define CLK_CTRL_ADVANCED_TIMER2_CLK_I_ADVANCED_TIMER2_CLK_I_DIV           BITS(0,7)          /*!< advanced_timer2_clk_i */

/* ==========clk_ctrl_advanced_timer3_clk_i========== */

#define CLK_CTRL_ADVANCED_TIMER3_CLK_I_ADVANCED_TIMER3_CLK_I_DIV           BITS(0,7)          /*!< advanced_timer3_clk_i */

/* ==========clk_ctrl_advanced_timer4_clk_i========== */

#define CLK_CTRL_ADVANCED_TIMER4_CLK_I_ADVANCED_TIMER4_CLK_I_DIV           BITS(0,7)          /*!< advanced_timer4_clk_i */

/* ==========clk_ctrl_advanced_timer5_clk_i========== */

#define CLK_CTRL_ADVANCED_TIMER5_CLK_I_ADVANCED_TIMER5_CLK_I_DIV           BITS(0,7)          /*!< advanced_timer5_clk_i */

/* ==========clk_ctrl_advanced_timer6_clk_i========== */

#define CLK_CTRL_ADVANCED_TIMER6_CLK_I_ADVANCED_TIMER6_CLK_I_DIV           BITS(0,7)          /*!< advanced_timer6_clk_i */

/* ==========clk_ctrl_advanced_timer7_clk_i========== */

#define CLK_CTRL_ADVANCED_TIMER7_CLK_I_ADVANCED_TIMER7_CLK_I_DIV           BITS(0,7)          /*!< advanced_timer7_clk_i */

/* ==========clk_ctrl_advanced_timer8_clk_i========== */

#define CLK_CTRL_ADVANCED_TIMER8_CLK_I_ADVANCED_TIMER8_CLK_I_DIV           BITS(0,7)          /*!< advanced_timer8_clk_i */

/* ==========clk_ctrl_advanced_timer9_clk_i========== */

#define CLK_CTRL_ADVANCED_TIMER9_CLK_I_ADVANCED_TIMER9_CLK_I_DIV           BITS(0,7)          /*!< advanced_timer9_clk_i */

/* ==========clk_ctrl_advanced_timer10_clk_i========== */

#define CLK_CTRL_ADVANCED_TIMER10_CLK_I_ADVANCED_TIMER10_CLK_I_DIV          BITS(0,7)         /*!< advanced_timer10_clk_i */

/* ==========clk_ctrl_advanced_timer11_clk_i========== */

#define CLK_CTRL_ADVANCED_TIMER11_CLK_I_ADVANCED_TIMER11_CLK_I_DIV          BITS(0,7)         /*!< advanced_timer11_clk_i */

/* ==========clk_ctrl_advanced_timer12_clk_i========== */

#define CLK_CTRL_ADVANCED_TIMER12_CLK_I_ADVANCED_TIMER12_CLK_I_DIV          BITS(0,7)         /*!< advanced_timer12_clk_i */

/* ==========clk_ctrl_advanced_timer13_clk_i========== */

#define CLK_CTRL_ADVANCED_TIMER13_CLK_I_ADVANCED_TIMER13_CLK_I_DIV          BITS(0,7)         /*!< advanced_timer13_clk_i */

/* ==========clk_ctrl_advanced_timer14_clk_i========== */

#define CLK_CTRL_ADVANCED_TIMER14_CLK_I_ADVANCED_TIMER14_CLK_I_DIV          BITS(0,7)         /*!< advanced_timer14_clk_i */

/* ==========clk_ctrl_advanced_timer15_clk_i========== */

#define CLK_CTRL_ADVANCED_TIMER15_CLK_I_ADVANCED_TIMER15_CLK_I_DIV          BITS(0,7)         /*!< advanced_timer15_clk_i */

/* ==========clk_ctrl_pcrc0_clk_i========== */

#define CLK_CTRL_PCRC0_CLK_I_PCRC0_CLK_I_DIV                     BITS(0,7)                    /*!< pcrc0_clk_i */

/* ==========clk_ctrl_disp0_clk_i========== */

#define CLK_CTRL_DISP0_CLK_I_DISP0_CLK_I_DIV                     BITS(0,7)                    /*!< disp0_clk_i */

/* ==========clk_ctrl_disp0_intf_clk_i========== */

#define CLK_CTRL_DISP0_INTF_CLK_I_DISP0_INTF_CLK_I_DIV                BITS(0,7)               /*!< disp0_intf_clk_i */

/* ==========clk_ctrl_dcmi0_clk_i========== */

#define CLK_CTRL_DCMI0_CLK_I_DCMI0_CLK_I_DIV                     BITS(0,7)                    /*!< dcmi0_clk_i */

/* ==========clk_ctrl_dcmi0_intf_clk_i========== */

#define CLK_CTRL_DCMI0_INTF_CLK_I_DCMI0_INTF_CLK_I_DIV                BITS(0,7)               /*!< dcmi0_intf_clk_i */

/* ==========clk_ctrl_gmc0_clk_i========== */

#define CLK_CTRL_GMC0_CLK_I_GMC0_CLK_I_DIV                      BITS(0,7)                     /*!< gmc0_clk_i */

/* ==========clk_ctrl_xec_gen20_sys_clk_i========== */

#define CLK_CTRL_XEC_GEN20_SYS_CLK_I_XEC_GEN20_SYS_CLK_I_DIV             BITS(0,7)            /*!< xec_gen20_sys_clk_i */

/* ==========clk_ctrl_xec_gen2_sys_clk_i========== */

#define CLK_CTRL_XEC_GEN2_SYS_CLK_I_XEC_GEN2_SYS_CLK_I_DIV              BITS(0,7)             /*!< xec_gen2_sys_clk_i */

/* ==========clk_ctrl_rmii_clk_ref_i========== */

#define CLK_CTRL_RMII_CLK_REF_I_RMII_CLK_REF_I_DIV                  BITS(0,7)                 /*!< rmii_clk_ref_i */

/* ==========clk_ctrl_ptp_ref_clk_i========== */

#define CLK_CTRL_PTP_REF_CLK_I_PTP_REF_CLK_I_DIV                   BITS(0,7)                  /*!< ptp_ref_clk_i */

/* ==========clk_ctrl_xuc0_clk_i========== */

#define CLK_CTRL_XUC0_CLK_I_XUC0_CLK_I_DIV                      BITS(0,7)                     /*!< xuc0_clk_i */

/* ==========clk_ctrl_xuc_clk_phy_i========== */

#define CLK_CTRL_XUC_CLK_PHY_I_XUC_CLK_PHY_I_DIV                   BITS(0,7)                  /*!< xuc_clk_phy_i */

/* ==========clk_ctrl_usb_top0_clk_i========== */

#define CLK_CTRL_USB_TOP0_CLK_I_USB_TOP0_CLK_I_DIV                  BITS(0,7)                 /*!< usb_top0_clk_i */

/* ==========clk_ctrl_usb_top0_scan_clk========== */

#define CLK_CTRL_USB_TOP0_SCAN_CLK_USB_TOP0_SCAN_CLK_480_DIV           BITS(0,7)          /*!< usb_top0_scan_clk_480 */

/* ==========clk_ctrl_usb_top_EXTREFCLK_i========== */

#define CLK_CTRL_USB_TOP_EXTREFCLK_I_USB_TOP_EXTREFCLK_I_MUX_SEL         BITS(0,2)        /*!< usb_top_EXTREFCLK_i_mux */

/* ==========clk_ctrl_usb_top_CLKCORE_i========== */

#define CLK_CTRL_USB_TOP_CLKCORE_I_USB_TOP_CLKCORE_I_DIV               BITS(0,7)              /*!< usb_top_CLKCORE_i */

/* ==========clk_ctrl_sdio0_clk_i========== */

#define CLK_CTRL_SDIO0_CLK_I_SDIO0_CLK_I_DIV                     BITS(0,7)                    /*!< sdio0_clk_i */

/* ==========clk_ctrl_sdio0_intf_clk_i========== */

#define CLK_CTRL_SDIO0_INTF_CLK_I_SDIO0_INTF_CLK_I_DIV                BITS(0,7)               /*!< sdio0_intf_clk_i */

/* ==========clk_ctrl_hs_sdio0_clk_i========== */

#define CLK_CTRL_HS_SDIO0_CLK_I_HS_SDIO0_CLK_I_DIV                  BITS(0,7)                 /*!< hs_sdio0_clk_i */

/* ==========clk_ctrl_hs_sdio0_intf_clk_i========== */

#define CLK_CTRL_HS_SDIO0_INTF_CLK_I_HS_SDIO0_INTF_CLK_I_DIV             BITS(0,7)            /*!< hs_sdio0_intf_clk_i */

/* ==========clk_ctrl_mdios0_clk_i========== */

#define CLK_CTRL_MDIOS0_CLK_I_MDIOS0_CLK_I_DIV                    BITS(0,7)                   /*!< mdios0_clk_i */

/* ==========clk_ctrl_cordic0_clk_i========== */

#define CLK_CTRL_CORDIC0_CLK_I_CORDIC0_CLK_I_DIV                   BITS(0,7)                  /*!< cordic0_clk_i */

/* ==========clk_ctrl_spdifrx0_clk_i========== */

#define CLK_CTRL_SPDIFRX0_CLK_I_SPDIFRX0_CLK_I_DIV                  BITS(0,7)                 /*!< spdifrx0_clk_i */

/* ==========clk_ctrl_spdifrx0_intf_clk_i========== */

#define CLK_CTRL_SPDIFRX0_INTF_CLK_I_SPDIFRX0_INTF_CLK_I_DIV             BITS(0,7)            /*!< spdifrx0_intf_clk_i */

/* ==========clk_ctrl_swpmi0_clk_i========== */

#define CLK_CTRL_SWPMI0_CLK_I_SWPMI0_CLK_I_DIV                    BITS(0,7)                   /*!< swpmi0_clk_i */

/* ==========clk_ctrl_swpmi0_intf_clk_i========== */

#define CLK_CTRL_SWPMI0_INTF_CLK_I_SWPMI0_INTF_CLK_I_DIV               BITS(0,7)              /*!< swpmi0_intf_clk_i */

/* ==========clk_ctrl_cec0_clk_i========== */

#define CLK_CTRL_CEC0_CLK_I_CEC0_CLK_I_DIV                      BITS(0,7)                     /*!< cec0_clk_i */

/* ==========clk_ctrl_cec0_intf_clk_i========== */

#define CLK_CTRL_CEC0_INTF_CLK_I_CEC0_INTF_CLK_I_DIV                 BITS(0,7)                /*!< cec0_intf_clk_i */

/* ==========clk_ctrl_dfsdm0_clk_i========== */

#define CLK_CTRL_DFSDM0_CLK_I_DFSDM0_CLK_I_DIV                    BITS(0,7)                   /*!< dfsdm0_clk_i */

/* ==========clk_ctrl_dfsdm0_intf_clk_i========== */

#define CLK_CTRL_DFSDM0_INTF_CLK_I_DFSDM0_INTF_CLK_I_DIV               BITS(0,7)              /*!< dfsdm0_intf_clk_i */

/* ==========clk_ctrl_capc0_clk_i========== */

#define CLK_CTRL_CAPC0_CLK_I_CAPC0_CLK_I_DIV                     BITS(0,7)                    /*!< capc0_clk_i */

/* ==========clk_ctrl_capc0_intf_clk_i========== */

#define CLK_CTRL_CAPC0_INTF_CLK_I_CAPC0_INTF_CLK_I_DIV                BITS(0,7)               /*!< capc0_intf_clk_i */

/* ==========clk_ctrl_basic_timer0_clk_i========== */

#define CLK_CTRL_BASIC_TIMER0_CLK_I_BASIC_TIMER0_CLK_I_DIV              BITS(0,7)             /*!< basic_timer0_clk_i */

/* ==========clk_ctrl_acryp0_clk_i========== */

#define CLK_CTRL_ACRYP0_CLK_I_ACRYP0_CLK_I_DIV                    BITS(0,7)                   /*!< acryp0_clk_i */

/* ==========clk_ctrl_cryp0_clk_i========== */

#define CLK_CTRL_CRYP0_CLK_I_CRYP0_CLK_I_DIV                     BITS(0,7)                    /*!< cryp0_clk_i */

/* ==========clk_ctrl_hash0_clk_i========== */

#define CLK_CTRL_HASH0_CLK_I_HASH0_CLK_I_DIV                     BITS(0,7)                    /*!< hash0_clk_i */

/* ==========clk_ctrl_trng0_clk_i========== */

#define CLK_CTRL_TRNG0_CLK_I_TRNG0_CLK_I_DIV                     BITS(0,7)                    /*!< trng0_clk_i */

/* ==========clk_ctrl_trng0_clk_smp_i========== */

#define CLK_CTRL_TRNG0_CLK_SMP_I_TRNG0_CLK_SMP_I_DIV                 BITS(0,7)                /*!< trng0_clk_smp_i */

/* ==========clk_ctrl_wwdg0_clk_i========== */

#define CLK_CTRL_WWDG0_CLK_I_WWDG0_CLK_I_DIV                     BITS(0,7)                    /*!< wwdg0_clk_i */

/* ==========clk_ctrl_wwdg1_clk_i========== */

#define CLK_CTRL_WWDG1_CLK_I_WWDG1_CLK_I_DIV                     BITS(0,7)                    /*!< wwdg1_clk_i */

/* ==========clk_ctrl_brom_clk_i========== */

#define CLK_CTRL_BROM_CLK_I_BROM_CLK_I_DIV                      BITS(0,7)                     /*!< brom_clk_i */

/* ==========clk_ctrl_tsens_intf_clk_i========== */

#define CLK_CTRL_TSENS_INTF_CLK_I_TSENS_INTF_CLK_I_DIV                BITS(0,7)               /*!< tsens_intf_clk_i */

/* ==========clk_ctrl_adc_clk_i========== */

#define CLK_CTRL_ADC_CLK_I_ADC_CLK_I_DIV                       BITS(0,7)                      /*!< adc_clk_i */

/* ==========clk_ctrl_dac_clk_i========== */

#define CLK_CTRL_DAC_CLK_I_DAC_CLK_I_DIV                       BITS(0,7)                      /*!< dac_clk_i */

/* ==========clk_ctrl_vref_clk_i========== */

#define CLK_CTRL_VREF_CLK_I_VREF_CLK_I_DIV                      BITS(0,7)                     /*!< vref_clk_i */

/* ==========clk_ctrl_tsens_clk_i========== */

#define CLK_CTRL_TSENS_CLK_I_TSENS_CLK_I_DIV                     BITS(0,7)                    /*!< tsens_clk_i */

/* ==========clk_ctrl_pvd_clk_i========== */

#define CLK_CTRL_PVD_CLK_I_PVD_CLK_I_DIV                       BITS(0,7)                      /*!< pvd_clk_i */

/* ==========clk_ctrl_comp_clk_i========== */

#define CLK_CTRL_COMP_CLK_I_COMP_CLK_I_DIV                      BITS(0,7)                     /*!< comp_clk_i */

/* ==========clk_ctrl_opamp_clk_i========== */

#define CLK_CTRL_OPAMP_CLK_I_OPAMP_CLK_I_DIV                     BITS(0,7)                    /*!< opamp_clk_i */

/* ==========clk_ctrl_ctc0_clk_i========== */

#define CLK_CTRL_CTC0_CLK_I_CTC0_CLK_I_DIV                      BITS(0,7)                     /*!< ctc0_clk_i */

/* ==========clk_ctrl_ctc0_ref_clk_i========== */

#define CLK_CTRL_CTC0_REF_CLK_I_CTC0_REF_CLK_I_DIV                  BITS(0,7)                 /*!< ctc0_ref_clk_i */

/* ==========pll_ctrl_sys_pll_clk========== */

#define PLL_CTRL_SYS_PLL_CLK_N                                   BITS(0,7)                                  /*!< N */

#define PLL_CTRL_SYS_PLL_CLK_M                                   BITS(8,17)                                  /*!< M */

#define PLL_CTRL_SYS_PLL_CLK_OD                                  BITS(18,23)                                 /*!< od */

#define PLL_CTRL_SYS_PLL_CLK_BP                                  BIT(24)                                 /*!< bp */

#define PLL_CTRL_SYS_PLL_CLK_LOCK                                BIT(25)                               /*!< lock */

/* ==========pll_ctrl_core1_pll_clk========== */

#define PLL_CTRL_CORE1_PLL_CLK_N                                   BITS(0,7)                                  /*!< N */

#define PLL_CTRL_CORE1_PLL_CLK_M                                   BITS(8,17)                                  /*!< M */

#define PLL_CTRL_CORE1_PLL_CLK_OD                                  BITS(18,23)                                 /*!< od */

#define PLL_CTRL_CORE1_PLL_CLK_BP                                  BIT(24)                                 /*!< bp */

#define PLL_CTRL_CORE1_PLL_CLK_LOCK                                BIT(25)                               /*!< lock */

/* ==========pll_ctrl_xuc_pll_clk========== */

#define PLL_CTRL_XUC_PLL_CLK_N                                   BITS(0,7)                                  /*!< N */

#define PLL_CTRL_XUC_PLL_CLK_M                                   BITS(8,17)                                  /*!< M */

#define PLL_CTRL_XUC_PLL_CLK_OD                                  BITS(18,23)                                 /*!< od */

#define PLL_CTRL_XUC_PLL_CLK_BP                                  BIT(24)                                 /*!< bp */

#define PLL_CTRL_XUC_PLL_CLK_LOCK                                BIT(25)                               /*!< lock */

/* ==========misc_ctrl0========== */

#define MISC_CTRL0_DBG_BK_EN                           BIT(2)                          /*!< dbg_bk */

#define MISC_CTRL0_DBG_JTAG_DWBYPASS                   BIT(1)                  /*!< dbg_jtag */

#define MISC_CTRL0_DBG_JTAG_DWEN                       BIT(0)                      /*!< dbg_jtag */

/* ==========misc_ctrl1========== */

#define MISC_CTRL1_CORE0_DCACHE_DISABLE_INIT           BIT(2)          /*!< core0_dcache_disable */

#define MISC_CTRL1_CORE0_ICACHE_DISABLE_INIT           BIT(1)          /*!< core0_icache_disable */

#define MISC_CTRL1_CORE0_OVERRIDE_DM_SLEEP             BIT(0)            /*!< core0_override_dm */

/* ==========misc_ctrl2========== */

#define MISC_CTRL2_HSE_DS                              BITS(0,2)                             /*!< hse */

/* ==========misc_ctrl3========== */

#define MISC_CTRL3_TESTMUX_D_TEST_SEL                  BITS(2,5)                 /*!< testmux_d_test */

#define MISC_CTRL3_TESTMUX_D_TESTMUX_BYPASS_MODE       BIT(1)      /*!< testmux_d_testmux_bypass */

#define MISC_CTRL3_TESTMUX_D_TEST_EN                   BIT(0)                  /*!< testmux_d_test */

/* ==========misc_ctrl4========== */

#define MISC_CTRL4_QSPI6_FLASH_SPARE_SEL               BIT(13)              /*!< qspi6_flash_spare */

#define MISC_CTRL4_QSPI6_FLASH_DW32_SEL                BIT(12)               /*!< qspi6_flash_dw32 */

#define MISC_CTRL4_QSPI5_FLASH_SPARE_SEL               BIT(11)              /*!< qspi5_flash_spare */

#define MISC_CTRL4_QSPI5_FLASH_DW32_SEL                BIT(10)               /*!< qspi5_flash_dw32 */

#define MISC_CTRL4_QSPI4_FLASH_SPARE_SEL               BIT(9)              /*!< qspi4_flash_spare */

#define MISC_CTRL4_QSPI4_FLASH_DW32_SEL                BIT(8)               /*!< qspi4_flash_dw32 */

#define MISC_CTRL4_QSPI3_FLASH_SPARE_SEL               BIT(7)              /*!< qspi3_flash_spare */

#define MISC_CTRL4_QSPI3_FLASH_DW32_SEL                BIT(6)               /*!< qspi3_flash_dw32 */

#define MISC_CTRL4_QSPI_XIP2_FLASH_SPARE_SEL           BIT(5)          /*!< qspi_xip2_flash_spare */

#define MISC_CTRL4_QSPI_XIP2_FLASH_DW32_SEL            BIT(4)           /*!< qspi_xip2_flash_dw32 */

#define MISC_CTRL4_QSPI_XIP1_FLASH_SPARE_SEL           BIT(3)          /*!< qspi_xip1_flash_spare */

#define MISC_CTRL4_QSPI_XIP1_FLASH_DW32_SEL            BIT(2)           /*!< qspi_xip1_flash_dw32 */

#define MISC_CTRL4_QSPI_XIP0_FLASH_SPARE_SEL           BIT(1)          /*!< qspi_xip0_flash_spare */

#define MISC_CTRL4_QSPI_XIP0_FLASH_DW32_SEL            BIT(0)           /*!< qspi_xip0_flash_dw32 */

/* ==========misc_ctrl7========== */

#define MISC_CTRL7_SOC_CLK_CLUSTER1_CORE0_HART_HALTED  BIT(7) /*!< soc_clk_cluster1_core0_hart */

#define MISC_CTRL7_SOC_CLK_CLUSTER1_CORE0_CORE_SLEEP_VALUE BIT(6)/*!< soc_clk_cluster1_core0_core_sleep */

#define MISC_CTRL7_SOC_CLK_CLUSTER1_CORE0_STOP_ON_RESET BIT(5)/*!< soc_clk_cluster1_core0_stop_on */

#define MISC_CTRL7_SOC_CLK_CLUSTER1_OVERRIDE_DM_SLEEP  BIT(4) /*!< soc_clk_cluster1_override_dm */

#define MISC_CTRL7_SOC_CLK_CLUSTER1_CORE0_BPU_DISABLE_INIT BIT(3)/*!< soc_clk_cluster1_core0_bpu_disable */

#define MISC_CTRL7_SOC_CLK_CLUSTER1_CORE0_MMU_TLB_DISABLE_INIT BIT(2)/*!< soc_clk_cluster1_core0_mmu_tlb_disable */

#define MISC_CTRL7_SOC_CLK_CLUSTER1_CORE0_ICACHE_DISABLE_INIT BIT(1)/*!< soc_clk_cluster1_core0_icache_disable */

#define MISC_CTRL7_SOC_CLK_CLUSTER1_CORE0_DCACHE_DISABLE_INIT BIT(0)/*!< soc_clk_cluster1_core0_dcache_disable */

/* ==========misc_ctrl8========== */

#define MISC_CTRL8_SOC_CLK_CLUSTER1_CORE1_HART_HALTED  BIT(6) /*!< soc_clk_cluster1_core1_hart */

#define MISC_CTRL8_SOC_CLK_CLUSTER1_CORE1_CORE_SLEEP_VALUE BIT(5)/*!< soc_clk_cluster1_core1_core_sleep */

#define MISC_CTRL8_SOC_CLK_CLUSTER1_CORE1_STOP_ON_RESET BIT(4)/*!< soc_clk_cluster1_core1_stop_on */

#define MISC_CTRL8_SOC_CLK_CLUSTER1_CORE1_BPU_DISABLE_INIT BIT(3)/*!< soc_clk_cluster1_core1_bpu_disable */

#define MISC_CTRL8_SOC_CLK_CLUSTER1_CORE1_MMU_TLB_DISABLE_INIT BIT(2)/*!< soc_clk_cluster1_core1_mmu_tlb_disable */

#define MISC_CTRL8_SOC_CLK_CLUSTER1_CORE1_ICACHE_DISABLE_INIT BIT(1)/*!< soc_clk_cluster1_core1_icache_disable */

#define MISC_CTRL8_SOC_CLK_CLUSTER1_CORE1_DCACHE_DISABLE_INIT BIT(0)/*!< soc_clk_cluster1_core1_dcache_disable */

/* ==========misc_ctrl9========== */

#define MISC_CTRL9_SOC_CLK_CLUSTER2_CORE0_CORE_SLEEP_VALUE BIT(6)/*!< soc_clk_cluster2_core0_core_sleep */

#define MISC_CTRL9_SOC_CLK_CLUSTER2_CORE0_STOP_ON_RESET BIT(5)/*!< soc_clk_cluster2_core0_stop_on */

#define MISC_CTRL9_SOC_CLK_CLUSTER2_OVERRIDE_DM_SLEEP  BIT(4) /*!< soc_clk_cluster2_override_dm */

#define MISC_CTRL9_SOC_CLK_CLUSTER2_CORE0_BPU_DISABLE_INIT BIT(3)/*!< soc_clk_cluster2_core0_bpu_disable */

#define MISC_CTRL9_SOC_CLK_CLUSTER2_CORE0_MMU_TLB_DISABLE_INIT BIT(2)/*!< soc_clk_cluster2_core0_mmu_tlb_disable */

#define MISC_CTRL9_SOC_CLK_CLUSTER2_CORE0_ICACHE_DISABLE_INIT BIT(1)/*!< soc_clk_cluster2_core0_icache_disable */

#define MISC_CTRL9_SOC_CLK_CLUSTER2_CORE0_DCACHE_DISABLE_INIT BIT(0)/*!< soc_clk_cluster2_core0_dcache_disable */

/* ==========misc_ctrl10========== */

#define MISC_CTRL10_SOC_CLK_CLUSTER2_CORE1_CORE_SLEEP_VALUE BIT(5)/*!< soc_clk_cluster2_core1_core_sleep */

#define MISC_CTRL10_SOC_CLK_CLUSTER2_CORE1_STOP_ON_RESET BIT(4)/*!< soc_clk_cluster2_core1_stop_on */

#define MISC_CTRL10_SOC_CLK_CLUSTER2_CORE1_BPU_DISABLE_INIT BIT(3)/*!< soc_clk_cluster2_core1_bpu_disable */

#define MISC_CTRL10_SOC_CLK_CLUSTER2_CORE1_MMU_TLB_DISABLE_INIT BIT(2)/*!< soc_clk_cluster2_core1_mmu_tlb_disable */

#define MISC_CTRL10_SOC_CLK_CLUSTER2_CORE1_ICACHE_DISABLE_INIT BIT(1)/*!< soc_clk_cluster2_core1_icache_disable */

#define MISC_CTRL10_SOC_CLK_CLUSTER2_CORE1_DCACHE_DISABLE_INIT BIT(0)/*!< soc_clk_cluster2_core1_dcache_disable */

/* ==========misc_ctrl11========== */

#define MISC_CTRL11_HSE_RESTART                         BIT(14)                        /*!< hse */

#define MISC_CTRL11_D_HSI_LDO_VOUT_TEST_EN              BIT(13)             /*!< d_hsi_ldo_vout_test */

#define MISC_CTRL11_D_HSI_DRFT_CTRL                     BITS(9,12)                    /*!< d_hsi_drft */

#define MISC_CTRL11_D_HSI_FREQ_CTRL                     BITS(3,8)                    /*!< d_hsi_freq */

#define MISC_CTRL11_D_HSI_LDO_VSET                      BITS(0,2)                     /*!< d_hsi_ldo */

/* ==========misc_ctrl12========== */

#define MISC_CTRL12_XUC_PLL_CLK_D_PLL_FORCE_LOCK        BIT(18)       /*!< xuc_pll_clk_d_pll_force */

#define MISC_CTRL12_CORE1_PLL_CLK_D_PLL_FORCE_LOCK      BIT(17)     /*!< core1_pll_clk_d_pll_force */

#define MISC_CTRL12_SYS_PLL_CLK_D_PLL_FORCE_LOCK        BIT(16)       /*!< sys_pll_clk_d_pll_force */

#define MISC_CTRL12_PLL_XUC_PLL_CLK_O_PLL_VSET          BITS(6,8)         /*!< pll_xuc_pll_clk_o_pll */

#define MISC_CTRL12_PLL_CORE1_PLL_CLK_O_PLL_VSET        BITS(3,5)       /*!< pll_core1_pll_clk_o_pll */

#define MISC_CTRL12_PLL_SYS_PLL_CLK_O_PLL_VSET          BITS(0,2)         /*!< pll_sys_pll_clk_o_pll */

/* ==========misc_ctrl13========== */

#define MISC_CTRL13_D_BGR_VREF_TEST_EN                  BIT(5)                 /*!< d_bgr_vref_test */

#define MISC_CTRL13_D_BGR_VBG_TEST_EN                   BIT(4)                  /*!< d_bgr_vbg_test */

#define MISC_CTRL13_D_BGR_VSET                          BITS(0,3)                         /*!< d_bgr */

/* ==========misc_ctrl14========== */

#define MISC_CTRL14_ddr_top0_DDR_DATA_RET               BIT(0)              /*!< ddr_top0_ddr_data */

/* ==========reset_ctrl========== */

#define RESET_CTRL_CLEAR_RESET_STATUS                  BIT(31)                 /*!< clear_reset */

#define RESET_CTRL_SOC_C2_SYSRSTREQ                    BIT(18)                   /*!< soc_c2 */

#define RESET_CTRL_SOC_C1_SYSRSTREQ                    BIT(17)                   /*!< soc_c1 */

#define RESET_CTRL_SOC_C0_SYSRSTREQ                    BIT(16)                   /*!< soc_c0 */

#define RESET_CTRL_SOC_RCC_CORE2_RST_N                 BIT(15)                /*!< soc_rcc_core2_rst */

#define RESET_CTRL_SOC_RCC_CORE1_RST_N                 BIT(14)                /*!< soc_rcc_core1_rst */

#define RESET_CTRL_SOC_RCC_CORE0_RST_N                 BIT(13)                /*!< soc_rcc_core0_rst */

#define RESET_CTRL_SOC_RCC_BDRST_N                     BIT(12)                    /*!< soc_rcc_bdrst */

#define RESET_CTRL_IWDG0_IWDG_RST_O                    BIT(11)                   /*!< iwdg0_iwdg_rst */

#define RESET_CTRL_WWDG1_WDOGRES                       BIT(10)                      /*!< wwdg1 */

#define RESET_CTRL_WWDG0_WDOGRES                       BIT(9)                      /*!< wwdg0 */

#define RESET_CTRL_BROM_CPU_RST_N_O                    BIT(8)                   /*!< brom_cpu_rst_n */

#define RESET_CTRL_CLUSTER2_SYSRSTREQ                  BIT(7)                 /*!< cluster2 */

#define RESET_CTRL_CLUSTER1_SYSRSTREQ                  BIT(6)                 /*!< cluster1 */

#define RESET_CTRL_CORE0_SYSRSTREQ                     BIT(5)                    /*!< core0 */

#define RESET_CTRL_PUDC_V33_FP                         BIT(4)                        /*!< pudc_v33 */

#define RESET_CTRL_POR_AON                             BIT(3)                            /*!< por */

#define RESET_CTRL_POR_PSI                             BIT(2)                            /*!< por */

#define RESET_CTRL_POR_SYS                             BIT(1)                            /*!< por */

#define RESET_CTRL_NRST                                BIT(0)                               /*!< nrst */

/* ==========subm_reset_ctrl0========== */

#define SUBM_RESET_CTRL0_LSI_8                               BIT(8)                              /*!< lsi */

#define SUBM_RESET_CTRL0_LDO_1A_7                            BIT(7)                           /*!< ldo_1a */

/* ==========subm_reset_ctrl1========== */

/* ==========subm_reset_ctrl2========== */

/* ==========subm_reset_ctrl3========== */

#define SUBM_RESET_CTRL3_IOMUX_AOND_101                      BIT(5)                     /*!< iomux_aond */

/* ==========subm_reset_ctrl4========== */

/* ==========subm_reset_ctrl5========== */

/* ==========subm_reset_ctrl6========== */

/* ==========subm_reset_ctrl7========== */

/* ==========subm_clk_ctrl0========== */

#define SUBM_CLK_CTRL0_LSI_8                               BIT(8)                              /*!< lsi */

#define SUBM_CLK_CTRL0_LDO_1A_7                            BIT(7)                           /*!< ldo_1a */

/* ==========subm_clk_ctrl1========== */

/* ==========subm_clk_ctrl2========== */

/* ==========subm_clk_ctrl3========== */

#define SUBM_CLK_CTRL3_IOMUX_AOND_101                      BIT(5)                     /*!< iomux_aond */

/* ==========subm_clk_ctrl4========== */

/* ==========subm_clk_ctrl5========== */

/* ==========subm_clk_ctrl6========== */

/* ==========subm_clk_ctrl7========== */

/* ==========clk_ctrl_hse_div_clk_d========== */

#define CLK_CTRL_HSE_DIV_CLK_D_HSE_DIV_512_CLK_D_DIV               BITS(0,9)              /*!< hse_512_clk_d */

/* ==========clk_ctrl_aond_sys_clk_s========== */

#define CLK_CTRL_AOND_SYS_CLK_S_AOND_SYS_CLK_S_MUX_SEL              BIT(0)             /*!< aond_sys_clk_s_mux */

/* ==========clk_ctrl_aond_sys_clk========== */

#define CLK_CTRL_AOND_SYS_CLK_AOND_SYS_CLK_DIV                    BITS(0,5)                   /*!< aond_sys_clk */

/* ==========clk_ctrl_rtc_clk_s========== */

#define CLK_CTRL_RTC_CLK_S_RTC_CLK_S_MUX_SEL                   BITS(0,1)                  /*!< rtc_clk_s_mux */

/* ==========clk_ctrl_clk_tmr_toggle_s========== */

#define CLK_CTRL_CLK_TMR_TOGGLE_S_CLK_TMR_TOGGLE_S_MUX_SEL            BITS(0,1)           /*!< clk_tmr_toggle_s_mux */

/* ==========clk_ctrl_clk_tmr_toggle========== */

#define CLK_CTRL_CLK_TMR_TOGGLE_CLK_TMR_TOGGLE_DIV                  BITS(0,7)                 /*!< clk_tmr_toggle */

/* ==========misc_ctrl0========== */

#define MISC_CTRL0_BKP_RAM_DS_N                        BIT(15)                       /*!< bkp_ram_ds */

#define MISC_CTRL0_BKP_RAM_PD_N                        BIT(14)                       /*!< bkp_ram_pd */

#define MISC_CTRL0_CLUSTER2_SYSRSTREQ_EN               BIT(13)              /*!< cluster2_sysrstreq */

#define MISC_CTRL0_CLUSTER1_SYSRSTREQ_EN               BIT(12)              /*!< cluster1_sysrstreq */

#define MISC_CTRL0_CORE0_SYSRSTREQ_EN                  BIT(11)                 /*!< core0_sysrstreq */

#define MISC_CTRL0_LSE_DS                              BITS(8,10)                             /*!< lse */

#define MISC_CTRL0_LSE_RESTART                         BIT(7)                        /*!< lse */

#define MISC_CTRL0_LSE_ON                              BIT(6)                             /*!< lse */

#define MISC_CTRL0_SOC_RCC_CORE2_RST_N                 BIT(3)                /*!< soc_rcc_core2_rst */

#define MISC_CTRL0_SOC_RCC_CORE1_RST_N                 BIT(2)                /*!< soc_rcc_core1_rst */

#define MISC_CTRL0_SOC_RCC_CORE0_RST_N                 BIT(1)                /*!< soc_rcc_core0_rst */

#define MISC_CTRL0_SOC_RCC_BDRST_N                     BIT(0)                    /*!< soc_rcc_bdrst */

/* ==========subm_reset_ctrl0========== */

/* ==========subm_reset_ctrl1========== */

/* ==========subm_reset_ctrl2========== */

#define SUBM_RESET_CTRL2_USB_TOP0_69                         BIT(5)                        /*!< usb_top0 */

/* ==========subm_reset_ctrl3========== */

/* ==========subm_reset_ctrl4========== */

/* ==========subm_reset_ctrl5========== */

/* ==========subm_reset_ctrl6========== */

/* ==========subm_reset_ctrl7========== */

/* ==========subm_clk_ctrl0========== */

/* ==========subm_clk_ctrl1========== */

/* ==========subm_clk_ctrl2========== */

#define SUBM_CLK_CTRL2_USB_TOP0_69                         BIT(5)                        /*!< usb_top0 */

/* ==========subm_clk_ctrl3========== */

/* ==========subm_clk_ctrl4========== */

/* ==========subm_clk_ctrl5========== */

/* ==========subm_clk_ctrl6========== */

/* ==========subm_clk_ctrl7========== */

/* ==========subm_reset_ctrl0========== */

/* ==========subm_reset_ctrl1========== */

/* ==========subm_reset_ctrl2========== */

#define SUBM_RESET_CTRL2_ddr_top0_70                         BIT(6)                        /*!< ddr_top0 */

/* ==========subm_reset_ctrl3========== */

/* ==========subm_reset_ctrl4========== */

/* ==========subm_reset_ctrl5========== */

/* ==========subm_reset_ctrl6========== */

/* ==========subm_reset_ctrl7========== */

/* ==========subm_clk_ctrl0========== */

/* ==========subm_clk_ctrl1========== */

/* ==========subm_clk_ctrl2========== */

#define SUBM_CLK_CTRL2_ddr_top0_70                         BIT(6)                        /*!< ddr_top0 */

/* ==========subm_clk_ctrl3========== */

/* ==========subm_clk_ctrl4========== */

/* ==========subm_clk_ctrl5========== */

/* ==========subm_clk_ctrl6========== */

/* ==========subm_clk_ctrl7========== */

/* ==========misc_ctrl0========== */

#define MISC_CTRL0_DDR_OSC_DS                          BITS(2,4)                         /*!< ddr_osc */

#define MISC_CTRL0_DDR_OSC_ON                          BIT(1)                         /*!< ddr_osc */

#define MISC_CTRL0_DDR_OSC_RESTART                     BIT(0)                    /*!< ddr_osc */

/* ==========subm_reset_ctrl0========== */

/* ==========subm_reset_ctrl1========== */

/* ==========subm_reset_ctrl2========== */

#define SUBM_RESET_CTRL2_XEC_GEN21_67                        BIT(3)                       /*!< xec_gen21 */

/* ==========subm_reset_ctrl3========== */

/* ==========subm_reset_ctrl4========== */

/* ==========subm_reset_ctrl5========== */

/* ==========subm_reset_ctrl6========== */

/* ==========subm_reset_ctrl7========== */

/* ==========subm_clk_ctrl0========== */

/* ==========subm_clk_ctrl1========== */

/* ==========subm_clk_ctrl2========== */

#define SUBM_CLK_CTRL2_XEC_GEN21_67                        BIT(3)                       /*!< xec_gen21 */

/* ==========subm_clk_ctrl3========== */

/* ==========subm_clk_ctrl4========== */

/* ==========subm_clk_ctrl5========== */

/* ==========subm_clk_ctrl6========== */

/* ==========subm_clk_ctrl7========== */

/* ==========subm_reset_ctrl0========== */

#define MISC_HAS_QSPI_XIP2_FRTDEC_RST

#define MISC_HAS_QSPI_XIP0_FRTDEC_RST

/* ==========subm_reset_ctrl1========== */

/* ==========subm_reset_ctrl2========== */

#define MISC_HAS_HASH0_RST

#define MISC_HAS_CRYP0_RST

#define MISC_HAS_ACRYP0_RST

#define MISC_HAS_TRNG0_RST

#define MISC_HAS_BROM_RST

#define MISC_HAS_EFUSE0_RST

#define MISC_HAS_HSM_UDMA_RST

#define MISC_HAS_CORE0_PPI_RST

#define MISC_HAS_BASIC_TIMER0_RST

/* ==========subm_reset_ctrl3========== */

/* ==========subm_reset_ctrl4========== */

/* ==========subm_reset_ctrl5========== */

/* ==========subm_reset_ctrl6========== */

/* ==========subm_reset_ctrl7========== */

/* ==========subm_clk_ctrl0========== */

#define MISC_HAS_QSPI_XIP2_FRTDEC_HAS_CLK

#define MISC_HAS_QSPI_XIP0_FRTDEC_HAS_CLK

/* ==========subm_clk_ctrl1========== */

/* ==========subm_clk_ctrl2========== */

#define MISC_HAS_HASH0_HAS_CLK

#define MISC_HAS_CRYP0_HAS_CLK

#define MISC_HAS_ACRYP0_HAS_CLK

#define MISC_HAS_TRNG0_HAS_CLK

#define MISC_HAS_BROM_HAS_CLK

#define MISC_HAS_EFUSE0_HAS_CLK

#define MISC_HAS_HSM_UDMA_HAS_CLK

#define MISC_HAS_CORE0_PPI_HAS_CLK

#define MISC_HAS_BASIC_TIMER0_HAS_CLK

/* ==========subm_clk_ctrl3========== */

/* ==========subm_clk_ctrl4========== */

/* ==========subm_clk_ctrl5========== */

/* ==========subm_clk_ctrl6========== */

/* ==========subm_clk_ctrl7========== */

/* ==========misc_ctrl0========== */

/* ==========subm_reset_ctrl0========== */

#define MISC_HAS_QSPI3_RST

#define MISC_HAS_QSPI_XIP2_RST

#define MISC_HAS_QSPI_XIP1_RST

#define MISC_HAS_QSPI_XIP0_RST

#define MISC_HAS_I2C3_RST

#define MISC_HAS_I2C2_RST

#define MISC_HAS_I2C1_RST

#define MISC_HAS_I2C0_RST

#define MISC_HAS_USART12_RST

#define MISC_HAS_USART11_RST

#define MISC_HAS_USART10_RST

#define MISC_HAS_USART9_RST

#define MISC_HAS_USART8_RST

#define MISC_HAS_USART7_RST

#define MISC_HAS_USART6_RST

#define MISC_HAS_USART5_RST

#define MISC_HAS_USART4_RST

#define MISC_HAS_USART3_RST

#define MISC_HAS_USART2_RST

#define MISC_HAS_USART1_RST

#define MISC_HAS_USART0_RST

#define MISC_HAS_OPAMP_RST

#define MISC_HAS_COMP_RST

#define MISC_HAS_VREF_RST

#define MISC_HAS_DAC_RST

#define MISC_HAS_TSENS_RST

#define MISC_HAS_ADC_RST

#define MISC_HAS_PID0_RST

/* ==========subm_reset_ctrl1========== */

#define MISC_HAS_FLT_MACC0_RST

#define MISC_HAS_FILTER0_RST

#define MISC_HAS_NACC0_RST

#define MISC_HAS_JPEG0_RST

#define MISC_HAS_G2D0_RST

#define MISC_HAS_DCMI0_RST

#define MISC_HAS_DISP0_RST

#define MISC_HAS_I2C2ICB0_RST

#define MISC_HAS_LGPIO0_RST

#define MISC_HAS_ADVANCED_TIMER15_RST

#define MISC_HAS_ADVANCED_TIMER14_RST

#define MISC_HAS_ADVANCED_TIMER13_RST

#define MISC_HAS_ADVANCED_TIMER12_RST

#define MISC_HAS_ADVANCED_TIMER11_RST

#define MISC_HAS_ADVANCED_TIMER10_RST

#define MISC_HAS_ADVANCED_TIMER9_RST

#define MISC_HAS_ADVANCED_TIMER8_RST

#define MISC_HAS_ADVANCED_TIMER7_RST

#define MISC_HAS_ADVANCED_TIMER6_RST

#define MISC_HAS_ADVANCED_TIMER5_RST

#define MISC_HAS_ADVANCED_TIMER4_RST

#define MISC_HAS_ADVANCED_TIMER3_RST

#define MISC_HAS_ADVANCED_TIMER2_RST

#define MISC_HAS_ADVANCED_TIMER1_RST

#define MISC_HAS_ADVANCED_TIMER0_RST

#define MISC_HAS_SAI0_RST

#define MISC_HAS_XKAN2_RST

#define MISC_HAS_XKAN1_RST

#define MISC_HAS_XKAN0_RST

#define MISC_HAS_QSPI6_RST

#define MISC_HAS_QSPI5_RST

#define MISC_HAS_QSPI4_RST

/* ==========subm_reset_ctrl2========== */

#define MISC_HAS_CTC0_RST

#define MISC_HAS_CAPC0_RST

#define MISC_HAS_DFSDM0_RST

#define MISC_HAS_CEC0_RST

#define MISC_HAS_SWPMI0_RST

#define MISC_HAS_SPDIFRX0_RST

#define MISC_HAS_CORDIC0_RST

#define MISC_HAS_MDIOS0_RST

#define MISC_HAS_I3C0_RST

#define MISC_HAS_HS_SDIO0_RST

#define MISC_HAS_SDIO0_RST

#define MISC_HAS_IOMUX_RST

#define MISC_HAS_SYS_UDMA_RST

#define MISC_HAS_PCRC0_RST

#define MISC_HAS_SOC_GLUE_RST

#define MISC_HAS_IDU_RST

#define MISC_HAS_XUC0_RST

#define MISC_HAS_XEC_GEN20_RST

#define MISC_HAS_GMC0_RST

#define MISC_HAS_FFT0_RST

/* ==========subm_reset_ctrl3========== */

#define MISC_HAS_ATB2AXI0_RST

#define MISC_HAS_SYS_CACHE_RST

#define MISC_HAS_ACC_UDMA1_RST

#define MISC_HAS_FLT_MACC_UDMA_RST

#define MISC_HAS_ACC_UDMA0_RST

/* ==========subm_reset_ctrl4========== */

/* ==========subm_reset_ctrl5========== */

/* ==========subm_reset_ctrl6========== */

/* ==========subm_reset_ctrl7========== */

/* ==========subm_clk_ctrl0========== */

#define MISC_HAS_QSPI3_HAS_CLK

#define MISC_HAS_QSPI_XIP2_HAS_CLK

#define MISC_HAS_QSPI_XIP1_HAS_CLK

#define MISC_HAS_QSPI_XIP0_HAS_CLK

#define MISC_HAS_I2C3_HAS_CLK

#define MISC_HAS_I2C2_HAS_CLK

#define MISC_HAS_I2C1_HAS_CLK

#define MISC_HAS_I2C0_HAS_CLK

#define MISC_HAS_USART12_HAS_CLK

#define MISC_HAS_USART11_HAS_CLK

#define MISC_HAS_USART10_HAS_CLK

#define MISC_HAS_USART9_HAS_CLK

#define MISC_HAS_USART8_HAS_CLK

#define MISC_HAS_USART7_HAS_CLK

#define MISC_HAS_USART6_HAS_CLK

#define MISC_HAS_USART5_HAS_CLK

#define MISC_HAS_USART4_HAS_CLK

#define MISC_HAS_USART3_HAS_CLK

#define MISC_HAS_USART2_HAS_CLK

#define MISC_HAS_USART1_HAS_CLK

#define MISC_HAS_USART0_HAS_CLK

#define MISC_HAS_OPAMP_HAS_CLK

#define MISC_HAS_COMP_HAS_CLK

#define MISC_HAS_VREF_HAS_CLK

#define MISC_HAS_DAC_HAS_CLK

#define MISC_HAS_TSENS_HAS_CLK

#define MISC_HAS_ADC_HAS_CLK

#define MISC_HAS_PID0_HAS_CLK

/* ==========subm_clk_ctrl1========== */

#define MISC_HAS_FLT_MACC0_HAS_CLK

#define MISC_HAS_FILTER0_HAS_CLK

#define MISC_HAS_NACC0_HAS_CLK

#define MISC_HAS_JPEG0_HAS_CLK

#define MISC_HAS_G2D0_HAS_CLK

#define MISC_HAS_DCMI0_HAS_CLK

#define MISC_HAS_DISP0_HAS_CLK

#define MISC_HAS_I2C2ICB0_HAS_CLK

#define MISC_HAS_LGPIO0_HAS_CLK

#define MISC_HAS_ADVANCED_TIMER15_HAS_CLK

#define MISC_HAS_ADVANCED_TIMER14_HAS_CLK

#define MISC_HAS_ADVANCED_TIMER13_HAS_CLK

#define MISC_HAS_ADVANCED_TIMER12_HAS_CLK

#define MISC_HAS_ADVANCED_TIMER11_HAS_CLK

#define MISC_HAS_ADVANCED_TIMER10_HAS_CLK

#define MISC_HAS_ADVANCED_TIMER9_HAS_CLK

#define MISC_HAS_ADVANCED_TIMER8_HAS_CLK

#define MISC_HAS_ADVANCED_TIMER7_HAS_CLK

#define MISC_HAS_ADVANCED_TIMER6_HAS_CLK

#define MISC_HAS_ADVANCED_TIMER5_HAS_CLK

#define MISC_HAS_ADVANCED_TIMER4_HAS_CLK

#define MISC_HAS_ADVANCED_TIMER3_HAS_CLK

#define MISC_HAS_ADVANCED_TIMER2_HAS_CLK

#define MISC_HAS_ADVANCED_TIMER1_HAS_CLK

#define MISC_HAS_ADVANCED_TIMER0_HAS_CLK

#define MISC_HAS_SAI0_HAS_CLK

#define MISC_HAS_XKAN2_HAS_CLK

#define MISC_HAS_XKAN1_HAS_CLK

#define MISC_HAS_XKAN0_HAS_CLK

#define MISC_HAS_QSPI6_HAS_CLK

#define MISC_HAS_QSPI5_HAS_CLK

#define MISC_HAS_QSPI4_HAS_CLK

/* ==========subm_clk_ctrl2========== */

#define MISC_HAS_CTC0_HAS_CLK

#define MISC_HAS_CAPC0_HAS_CLK

#define MISC_HAS_DFSDM0_HAS_CLK

#define MISC_HAS_CEC0_HAS_CLK

#define MISC_HAS_SWPMI0_HAS_CLK

#define MISC_HAS_SPDIFRX0_HAS_CLK

#define MISC_HAS_CORDIC0_HAS_CLK

#define MISC_HAS_MDIOS0_HAS_CLK

#define MISC_HAS_I3C0_HAS_CLK

#define MISC_HAS_HS_SDIO0_HAS_CLK

#define MISC_HAS_SDIO0_HAS_CLK

#define MISC_HAS_IOMUX_HAS_CLK

#define MISC_HAS_SYS_UDMA_HAS_CLK

#define MISC_HAS_PCRC0_HAS_CLK

#define MISC_HAS_SOC_GLUE_HAS_CLK

#define MISC_HAS_IDU_HAS_CLK

#define MISC_HAS_XUC0_HAS_CLK

#define MISC_HAS_XEC_GEN20_HAS_CLK

#define MISC_HAS_GMC0_HAS_CLK

#define MISC_HAS_FFT0_HAS_CLK

/* ==========subm_clk_ctrl3========== */

#define MISC_HAS_ATB2AXI0_HAS_CLK

#define MISC_HAS_SYS_CACHE_HAS_CLK

#define MISC_HAS_ACC_UDMA1_HAS_CLK

#define MISC_HAS_FLT_MACC_UDMA_HAS_CLK

#define MISC_HAS_ACC_UDMA0_HAS_CLK

/* ==========subm_clk_ctrl4========== */

/* ==========subm_clk_ctrl5========== */

/* ==========subm_clk_ctrl6========== */

/* ==========subm_clk_ctrl7========== */

/* ==========clk_ctrl_sys_pll_clk_s========== */

/* ==========clk_ctrl_sys_pll_clk_div2========== */

#define MISC_HAS_SYS_PLL_CLK_DIV2_DIV

/* ==========clk_ctrl_core1_pll_clk_s========== */

/* ==========clk_ctrl_xuc_pll_clk_s========== */

/* ==========clk_ctrl_sys_clk========== */

/* ==========clk_ctrl_sys_intf_clk========== */

/* ==========clk_ctrl_cluster1_clk========== */

/* ==========clk_ctrl_cluster2_clk========== */

/* ==========clk_ctrl_nacc0_clk_s========== */

/* ==========clk_ctrl_sai0_s0_clk_s========== */

/* ==========clk_ctrl_sai0_s1_clk_s========== */

/* ==========clk_ctrl_sai0_s2_clk_s========== */

/* ==========clk_ctrl_sai0_s3_clk_s========== */

/* ==========clk_ctrl_spdifrx0_clk_s========== */

/* ==========clk_ctrl_disp_pixel_clk_s========== */

/* ==========clk_ctrl_dcmi_pixel_clk_s========== */

/* ==========clk_ctrl_xec_sys_clk_s========== */

/* ==========clk_ctrl_xec_rmii_clk_s========== */

/* ==========clk_ctrl_xuc_clk_s========== */

/* ==========clk_ctrl_bkdr_efuse_clk_s========== */

/* ==========clk_ctrl_ctc0_clk_s========== */

/* ==========clk_ctrl_sys_clk_dft_div========== */

#define MISC_HAS_SYS_CLK_DFT_DIV_DIV

/* ==========clk_ctrl_sys_intf_clk_dft_div========== */

#define MISC_HAS_SYS_INTF_CLK_DFT_DIV_DIV

/* ==========clk_ctrl_pad_clk_dft_div========== */

#define MISC_HAS_PAD_CLK_DFT_DIV_1_DIV

/* ==========clk_ctrl_pad_clk_dft_div========== */

#define MISC_HAS_PAD_CLK_DFT_DIV_2_DIV

/* ==========clk_ctrl_g2d0_clk_i========== */

#define MISC_HAS_G2D0_CLK_DIV

/* ==========clk_ctrl_jpeg0_clk_i========== */

#define MISC_HAS_JPEG0_CLK_DIV

/* ==========clk_ctrl_flt_macc0_clk_i========== */

#define MISC_HAS_FLT_MACC0_CLK_DIV

/* ==========clk_ctrl_fft0_clk_i========== */

#define MISC_HAS_FFT0_CLK_DIV

/* ==========clk_ctrl_idu_clk_i========== */

#define MISC_HAS_IDU_CLK_DIV

/* ==========clk_ctrl_soc_glue_clk_i========== */

#define MISC_HAS_SOC_GLUE_CLK_DIV

/* ==========clk_ctrl_hsm_udma_clk_i========== */

#define MISC_HAS_HSM_UDMA_CLK_DIV

/* ==========clk_ctrl_sys_udma_clk_i========== */

#define MISC_HAS_SYS_UDMA_CLK_DIV

/* ==========clk_ctrl_acc_udma0_clk_i========== */

#define MISC_HAS_ACC_UDMA0_CLK_DIV

/* ==========clk_ctrl_acc_udma1_clk_i========== */

#define MISC_HAS_ACC_UDMA1_CLK_DIV

/* ==========clk_ctrl_flt_macc_udma_clk_i========== */

#define MISC_HAS_FLT_MACC_UDMA_CLK_DIV

/* ==========clk_ctrl_atb2axi_clk_i========== */

#define MISC_HAS_ATB2AXI_CLK_DIV

/* ==========clk_ctrl_hsm_rtc_clk_i========== */

#define MISC_HAS_HSM_RTC_CLK_DIV

/* ==========clk_ctrl_nacc0_clk_i========== */

#define MISC_HAS_NACC0_CLK_DIV

/* ==========clk_ctrl_filter0_clk_i========== */

#define MISC_HAS_FILTER0_CLK_DIV

/* ==========clk_ctrl_iomux_clk_i========== */

#define MISC_HAS_IOMUX_CLK_DIV

/* ==========clk_ctrl_usart0_clk_i========== */

#define MISC_HAS_USART0_CLK_DIV

/* ==========clk_ctrl_usart0_intf_clk_i========== */

#define MISC_HAS_USART0_INTF_CLK_DIV

/* ==========clk_ctrl_usart1_clk_i========== */

#define MISC_HAS_USART1_CLK_DIV

/* ==========clk_ctrl_usart1_intf_clk_i========== */

#define MISC_HAS_USART1_INTF_CLK_DIV

/* ==========clk_ctrl_usart2_clk_i========== */

#define MISC_HAS_USART2_CLK_DIV

/* ==========clk_ctrl_usart2_intf_clk_i========== */

#define MISC_HAS_USART2_INTF_CLK_DIV

/* ==========clk_ctrl_usart3_clk_i========== */

#define MISC_HAS_USART3_CLK_DIV

/* ==========clk_ctrl_usart3_intf_clk_i========== */

#define MISC_HAS_USART3_INTF_CLK_DIV

/* ==========clk_ctrl_usart4_clk_i========== */

#define MISC_HAS_USART4_CLK_DIV

/* ==========clk_ctrl_usart4_intf_clk_i========== */

#define MISC_HAS_USART4_INTF_CLK_DIV

/* ==========clk_ctrl_usart5_clk_i========== */

#define MISC_HAS_USART5_CLK_DIV

/* ==========clk_ctrl_usart5_intf_clk_i========== */

#define MISC_HAS_USART5_INTF_CLK_DIV

/* ==========clk_ctrl_usart6_clk_i========== */

#define MISC_HAS_USART6_CLK_DIV

/* ==========clk_ctrl_usart6_intf_clk_i========== */

#define MISC_HAS_USART6_INTF_CLK_DIV

/* ==========clk_ctrl_usart7_clk_i========== */

#define MISC_HAS_USART7_CLK_DIV

/* ==========clk_ctrl_usart7_intf_clk_i========== */

#define MISC_HAS_USART7_INTF_CLK_DIV

/* ==========clk_ctrl_usart8_clk_i========== */

#define MISC_HAS_USART8_CLK_DIV

/* ==========clk_ctrl_usart8_intf_clk_i========== */

#define MISC_HAS_USART8_INTF_CLK_DIV

/* ==========clk_ctrl_usart9_clk_i========== */

#define MISC_HAS_USART9_CLK_DIV

/* ==========clk_ctrl_usart9_intf_clk_i========== */

#define MISC_HAS_USART9_INTF_CLK_DIV

/* ==========clk_ctrl_usart10_clk_i========== */

#define MISC_HAS_USART10_CLK_DIV

/* ==========clk_ctrl_usart10_intf_clk_i========== */

#define MISC_HAS_USART10_INTF_CLK_DIV

/* ==========clk_ctrl_usart11_clk_i========== */

#define MISC_HAS_USART11_CLK_DIV

/* ==========clk_ctrl_usart11_intf_clk_i========== */

#define MISC_HAS_USART11_INTF_CLK_DIV

/* ==========clk_ctrl_usart12_clk_i========== */

#define MISC_HAS_USART12_CLK_DIV

/* ==========clk_ctrl_usart12_intf_clk_i========== */

#define MISC_HAS_USART12_INTF_CLK_DIV

/* ==========clk_ctrl_pid0_clk_i========== */

#define MISC_HAS_PID0_CLK_DIV

/* ==========clk_ctrl_i2c0_clk_i========== */

#define MISC_HAS_I2C0_CLK_DIV

/* ==========clk_ctrl_i2c0_intf_clk_i========== */

#define MISC_HAS_I2C0_INTF_CLK_DIV

/* ==========clk_ctrl_i2c1_clk_i========== */

#define MISC_HAS_I2C1_CLK_DIV

/* ==========clk_ctrl_i2c1_intf_clk_i========== */

#define MISC_HAS_I2C1_INTF_CLK_DIV

/* ==========clk_ctrl_i2c2_clk_i========== */

#define MISC_HAS_I2C2_CLK_DIV

/* ==========clk_ctrl_i2c2_intf_clk_i========== */

#define MISC_HAS_I2C2_INTF_CLK_DIV

/* ==========clk_ctrl_i2c3_clk_i========== */

#define MISC_HAS_I2C3_CLK_DIV

/* ==========clk_ctrl_i2c3_intf_clk_i========== */

#define MISC_HAS_I2C3_INTF_CLK_DIV

/* ==========clk_ctrl_i3c0_clk_i========== */

#define MISC_HAS_I3C0_CLK_DIV

/* ==========clk_ctrl_i3c0_intf_clk_i========== */

#define MISC_HAS_I3C0_INTF_CLK_DIV

/* ==========clk_ctrl_qspi_xip0_clk_i========== */

#define MISC_HAS_QSPI_XIP0_CLK_DIV

/* ==========clk_ctrl_qspi_xip0_intf_clk_i========== */

#define MISC_HAS_QSPI_XIP0_INTF_CLK_DIV

/* ==========clk_ctrl_qspi_xip1_clk_i========== */

#define MISC_HAS_QSPI_XIP1_CLK_DIV

/* ==========clk_ctrl_qspi_xip1_intf_clk_i========== */

#define MISC_HAS_QSPI_XIP1_INTF_CLK_DIV

/* ==========clk_ctrl_qspi_xip2_clk_i========== */

#define MISC_HAS_QSPI_XIP2_CLK_DIV

/* ==========clk_ctrl_qspi_xip2_intf_clk_i========== */

#define MISC_HAS_QSPI_XIP2_INTF_CLK_DIV

/* ==========clk_ctrl_qspi3_clk_i========== */

#define MISC_HAS_QSPI3_CLK_DIV

/* ==========clk_ctrl_qspi3_intf_clk_i========== */

#define MISC_HAS_QSPI3_INTF_CLK_DIV

/* ==========clk_ctrl_qspi4_clk_i========== */

#define MISC_HAS_QSPI4_CLK_DIV

/* ==========clk_ctrl_qspi4_intf_clk_i========== */

#define MISC_HAS_QSPI4_INTF_CLK_DIV

/* ==========clk_ctrl_qspi5_clk_i========== */

#define MISC_HAS_QSPI5_CLK_DIV

/* ==========clk_ctrl_qspi5_intf_clk_i========== */

#define MISC_HAS_QSPI5_INTF_CLK_DIV

/* ==========clk_ctrl_qspi6_clk_i========== */

#define MISC_HAS_QSPI6_CLK_DIV

/* ==========clk_ctrl_qspi6_intf_clk_i========== */

#define MISC_HAS_QSPI6_INTF_CLK_DIV

/* ==========clk_ctrl_xkan0_clk_i========== */

#define MISC_HAS_XKAN0_CLK_DIV

/* ==========clk_ctrl_xkan0_intf_clk_i========== */

#define MISC_HAS_XKAN0_INTF_CLK_DIV

/* ==========clk_ctrl_xkan1_clk_i========== */

#define MISC_HAS_XKAN1_CLK_DIV

/* ==========clk_ctrl_xkan1_intf_clk_i========== */

#define MISC_HAS_XKAN1_INTF_CLK_DIV

/* ==========clk_ctrl_xkan2_clk_i========== */

#define MISC_HAS_XKAN2_CLK_DIV

/* ==========clk_ctrl_xkan2_intf_clk_i========== */

#define MISC_HAS_XKAN2_INTF_CLK_DIV

/* ==========clk_ctrl_sai0_clk_i========== */

#define MISC_HAS_SAI0_CLK_DIV

/* ==========clk_ctrl_sai0_s0_intf_clk_i========== */

#define MISC_HAS_SAI0_S0_INTF_CLK_DIV

/* ==========clk_ctrl_sai0_s1_intf_clk_i========== */

#define MISC_HAS_SAI0_S1_INTF_CLK_DIV

/* ==========clk_ctrl_sai0_s2_intf_clk_i========== */

#define MISC_HAS_SAI0_S2_INTF_CLK_DIV

/* ==========clk_ctrl_sai0_s3_intf_clk_i========== */

#define MISC_HAS_SAI0_S3_INTF_CLK_DIV

/* ==========clk_ctrl_lgpio0_clk_i========== */

#define MISC_HAS_LGPIO0_CLK_DIV

/* ==========clk_ctrl_advanced_timer0_clk_i========== */

#define MISC_HAS_ADVANCED_TIMER0_CLK_DIV

/* ==========clk_ctrl_advanced_timer1_clk_i========== */

#define MISC_HAS_ADVANCED_TIMER1_CLK_DIV

/* ==========clk_ctrl_advanced_timer2_clk_i========== */

#define MISC_HAS_ADVANCED_TIMER2_CLK_DIV

/* ==========clk_ctrl_advanced_timer3_clk_i========== */

#define MISC_HAS_ADVANCED_TIMER3_CLK_DIV

/* ==========clk_ctrl_advanced_timer4_clk_i========== */

#define MISC_HAS_ADVANCED_TIMER4_CLK_DIV

/* ==========clk_ctrl_advanced_timer5_clk_i========== */

#define MISC_HAS_ADVANCED_TIMER5_CLK_DIV

/* ==========clk_ctrl_advanced_timer6_clk_i========== */

#define MISC_HAS_ADVANCED_TIMER6_CLK_DIV

/* ==========clk_ctrl_advanced_timer7_clk_i========== */

#define MISC_HAS_ADVANCED_TIMER7_CLK_DIV

/* ==========clk_ctrl_advanced_timer8_clk_i========== */

#define MISC_HAS_ADVANCED_TIMER8_CLK_DIV

/* ==========clk_ctrl_advanced_timer9_clk_i========== */

#define MISC_HAS_ADVANCED_TIMER9_CLK_DIV

/* ==========clk_ctrl_advanced_timer10_clk_i========== */

#define MISC_HAS_ADVANCED_TIMER10_CLK_DIV

/* ==========clk_ctrl_advanced_timer11_clk_i========== */

#define MISC_HAS_ADVANCED_TIMER11_CLK_DIV

/* ==========clk_ctrl_advanced_timer12_clk_i========== */

#define MISC_HAS_ADVANCED_TIMER12_CLK_DIV

/* ==========clk_ctrl_advanced_timer13_clk_i========== */

#define MISC_HAS_ADVANCED_TIMER13_CLK_DIV

/* ==========clk_ctrl_advanced_timer14_clk_i========== */

#define MISC_HAS_ADVANCED_TIMER14_CLK_DIV

/* ==========clk_ctrl_advanced_timer15_clk_i========== */

#define MISC_HAS_ADVANCED_TIMER15_CLK_DIV

/* ==========clk_ctrl_pcrc0_clk_i========== */

#define MISC_HAS_PCRC0_CLK_DIV

/* ==========clk_ctrl_disp0_clk_i========== */

#define MISC_HAS_DISP0_CLK_DIV

/* ==========clk_ctrl_disp0_intf_clk_i========== */

#define MISC_HAS_DISP0_INTF_CLK_DIV

/* ==========clk_ctrl_dcmi0_clk_i========== */

#define MISC_HAS_DCMI0_CLK_DIV

/* ==========clk_ctrl_dcmi0_intf_clk_i========== */

#define MISC_HAS_DCMI0_INTF_CLK_DIV

/* ==========clk_ctrl_gmc0_clk_i========== */

#define MISC_HAS_GMC0_CLK_DIV

/* ==========clk_ctrl_xec_gen20_sys_clk_i========== */

#define MISC_HAS_XEC_GEN20_SYS_CLK_DIV

/* ==========clk_ctrl_xec_gen2_sys_clk_i========== */

#define MISC_HAS_XEC_GEN2_SYS_CLK_DIV

/* ==========clk_ctrl_rmii_clk_ref_i========== */

#define MISC_HAS_RMII_CLK_REF_DIV

/* ==========clk_ctrl_ptp_ref_clk_i========== */

#define MISC_HAS_PTP_REF_CLK_DIV

/* ==========clk_ctrl_xuc0_clk_i========== */

#define MISC_HAS_XUC0_CLK_DIV

/* ==========clk_ctrl_xuc_clk_phy_i========== */

#define MISC_HAS_XUC_CLK_PHY_DIV

/* ==========clk_ctrl_usb_top0_clk_i========== */

#define MISC_HAS_USB_TOP0_CLK_DIV

/* ==========clk_ctrl_usb_top0_scan_clk========== */

#define MISC_HAS_USB_TOP0_SCAN_CLK_480_DIV

/* ==========clk_ctrl_usb_top_EXTREFCLK_i========== */

/* ==========clk_ctrl_usb_top_CLKCORE_i========== */

#define MISC_HAS_USB_TOP_CLKCORE_DIV

/* ==========clk_ctrl_sdio0_clk_i========== */

#define MISC_HAS_SDIO0_CLK_DIV

/* ==========clk_ctrl_sdio0_intf_clk_i========== */

#define MISC_HAS_SDIO0_INTF_CLK_DIV

/* ==========clk_ctrl_hs_sdio0_clk_i========== */

#define MISC_HAS_HS_SDIO0_CLK_DIV

/* ==========clk_ctrl_hs_sdio0_intf_clk_i========== */

#define MISC_HAS_HS_SDIO0_INTF_CLK_DIV

/* ==========clk_ctrl_mdios0_clk_i========== */

#define MISC_HAS_MDIOS0_CLK_DIV

/* ==========clk_ctrl_cordic0_clk_i========== */

#define MISC_HAS_CORDIC0_CLK_DIV

/* ==========clk_ctrl_spdifrx0_clk_i========== */

#define MISC_HAS_SPDIFRX0_CLK_DIV

/* ==========clk_ctrl_spdifrx0_intf_clk_i========== */

#define MISC_HAS_SPDIFRX0_INTF_CLK_DIV

/* ==========clk_ctrl_swpmi0_clk_i========== */

#define MISC_HAS_SWPMI0_CLK_DIV

/* ==========clk_ctrl_swpmi0_intf_clk_i========== */

#define MISC_HAS_SWPMI0_INTF_CLK_DIV

/* ==========clk_ctrl_cec0_clk_i========== */

#define MISC_HAS_CEC0_CLK_DIV

/* ==========clk_ctrl_cec0_intf_clk_i========== */

#define MISC_HAS_CEC0_INTF_CLK_DIV

/* ==========clk_ctrl_dfsdm0_clk_i========== */

#define MISC_HAS_DFSDM0_CLK_DIV

/* ==========clk_ctrl_dfsdm0_intf_clk_i========== */

#define MISC_HAS_DFSDM0_INTF_CLK_DIV

/* ==========clk_ctrl_capc0_clk_i========== */

#define MISC_HAS_CAPC0_CLK_DIV

/* ==========clk_ctrl_capc0_intf_clk_i========== */

#define MISC_HAS_CAPC0_INTF_CLK_DIV

/* ==========clk_ctrl_basic_timer0_clk_i========== */

#define MISC_HAS_BASIC_TIMER0_CLK_DIV

/* ==========clk_ctrl_acryp0_clk_i========== */

#define MISC_HAS_ACRYP0_CLK_DIV

/* ==========clk_ctrl_cryp0_clk_i========== */

#define MISC_HAS_CRYP0_CLK_DIV

/* ==========clk_ctrl_hash0_clk_i========== */

#define MISC_HAS_HASH0_CLK_DIV

/* ==========clk_ctrl_trng0_clk_i========== */

#define MISC_HAS_TRNG0_CLK_DIV

/* ==========clk_ctrl_trng0_clk_smp_i========== */

#define MISC_HAS_TRNG0_CLK_SMP_DIV

/* ==========clk_ctrl_wwdg0_clk_i========== */

#define MISC_HAS_WWDG0_CLK_DIV

/* ==========clk_ctrl_wwdg1_clk_i========== */

#define MISC_HAS_WWDG1_CLK_DIV

/* ==========clk_ctrl_brom_clk_i========== */

#define MISC_HAS_BROM_CLK_DIV

/* ==========clk_ctrl_tsens_intf_clk_i========== */

#define MISC_HAS_TSENS_INTF_CLK_DIV

/* ==========clk_ctrl_adc_clk_i========== */

#define MISC_HAS_ADC_CLK_DIV

/* ==========clk_ctrl_dac_clk_i========== */

#define MISC_HAS_DAC_CLK_DIV

/* ==========clk_ctrl_vref_clk_i========== */

#define MISC_HAS_VREF_CLK_DIV

/* ==========clk_ctrl_tsens_clk_i========== */

#define MISC_HAS_TSENS_CLK_DIV

/* ==========clk_ctrl_pvd_clk_i========== */

#define MISC_HAS_PVD_CLK_DIV

/* ==========clk_ctrl_comp_clk_i========== */

#define MISC_HAS_COMP_CLK_DIV

/* ==========clk_ctrl_opamp_clk_i========== */

#define MISC_HAS_OPAMP_CLK_DIV

/* ==========clk_ctrl_ctc0_clk_i========== */

#define MISC_HAS_CTC0_CLK_DIV

/* ==========clk_ctrl_ctc0_ref_clk_i========== */

#define MISC_HAS_CTC0_REF_CLK_DIV

/* ==========pll_ctrl_sys_pll_clk========== */

/* ==========pll_ctrl_core1_pll_clk========== */

/* ==========pll_ctrl_xuc_pll_clk========== */

/* ==========misc_ctrl0========== */

/* ==========misc_ctrl1========== */

/* ==========misc_ctrl2========== */

/* ==========misc_ctrl3========== */

/* ==========misc_ctrl4========== */

/* ==========misc_ctrl7========== */

/* ==========misc_ctrl8========== */

/* ==========misc_ctrl9========== */

/* ==========misc_ctrl10========== */

/* ==========misc_ctrl11========== */

/* ==========misc_ctrl12========== */

/* ==========misc_ctrl13========== */

/* ==========misc_ctrl14========== */

/* ==========reset_ctrl========== */

/* ==========subm_reset_ctrl0========== */

#define MISC_HAS_LSI_RST

#define MISC_HAS_LDO_1A_RST

/* ==========subm_reset_ctrl1========== */

/* ==========subm_reset_ctrl2========== */

/* ==========subm_reset_ctrl3========== */

#define MISC_HAS_IOMUX_AOND_RST

/* ==========subm_reset_ctrl4========== */

/* ==========subm_reset_ctrl5========== */

/* ==========subm_reset_ctrl6========== */

/* ==========subm_reset_ctrl7========== */

/* ==========subm_clk_ctrl0========== */

#define MISC_HAS_LSI_HAS_CLK

#define MISC_HAS_LDO_1A_HAS_CLK

/* ==========subm_clk_ctrl1========== */

/* ==========subm_clk_ctrl2========== */

/* ==========subm_clk_ctrl3========== */

#define MISC_HAS_IOMUX_AOND_HAS_CLK

/* ==========subm_clk_ctrl4========== */

/* ==========subm_clk_ctrl5========== */

/* ==========subm_clk_ctrl6========== */

/* ==========subm_clk_ctrl7========== */

/* ==========clk_ctrl_hse_div_clk_d========== */

#define MISC_HAS_HSE_DIV_512_CLK_D_DIV

/* ==========clk_ctrl_aond_sys_clk_s========== */

/* ==========clk_ctrl_aond_sys_clk========== */

#define MISC_HAS_AOND_SYS_CLK_DIV

/* ==========clk_ctrl_rtc_clk_s========== */

/* ==========clk_ctrl_clk_tmr_toggle_s========== */

/* ==========clk_ctrl_clk_tmr_toggle========== */

#define MISC_HAS_CLK_TMR_TOGGLE_DIV

/* ==========misc_ctrl0========== */

/* ==========subm_reset_ctrl0========== */

/* ==========subm_reset_ctrl1========== */

/* ==========subm_reset_ctrl2========== */

#define MISC_HAS_USB_TOP0_RST

/* ==========subm_reset_ctrl3========== */

/* ==========subm_reset_ctrl4========== */

/* ==========subm_reset_ctrl5========== */

/* ==========subm_reset_ctrl6========== */

/* ==========subm_reset_ctrl7========== */

/* ==========subm_clk_ctrl0========== */

/* ==========subm_clk_ctrl1========== */

/* ==========subm_clk_ctrl2========== */

#define MISC_HAS_USB_TOP0_HAS_CLK

/* ==========subm_clk_ctrl3========== */

/* ==========subm_clk_ctrl4========== */

/* ==========subm_clk_ctrl5========== */

/* ==========subm_clk_ctrl6========== */

/* ==========subm_clk_ctrl7========== */

/* ==========subm_reset_ctrl0========== */

/* ==========subm_reset_ctrl1========== */

/* ==========subm_reset_ctrl2========== */

#define MISC_HAS_ddr_top0_RST

/* ==========subm_reset_ctrl3========== */

/* ==========subm_reset_ctrl4========== */

/* ==========subm_reset_ctrl5========== */

/* ==========subm_reset_ctrl6========== */

/* ==========subm_reset_ctrl7========== */

/* ==========subm_clk_ctrl0========== */

/* ==========subm_clk_ctrl1========== */

/* ==========subm_clk_ctrl2========== */

#define MISC_HAS_ddr_top0_HAS_CLK

/* ==========subm_clk_ctrl3========== */

/* ==========subm_clk_ctrl4========== */

/* ==========subm_clk_ctrl5========== */

/* ==========subm_clk_ctrl6========== */

/* ==========subm_clk_ctrl7========== */

/* ==========misc_ctrl0========== */

/* ==========subm_reset_ctrl0========== */

/* ==========subm_reset_ctrl1========== */

/* ==========subm_reset_ctrl2========== */

#define MISC_HAS_XEC_GEN21_RST

/* ==========subm_reset_ctrl3========== */

/* ==========subm_reset_ctrl4========== */

/* ==========subm_reset_ctrl5========== */

/* ==========subm_reset_ctrl6========== */

/* ==========subm_reset_ctrl7========== */

/* ==========subm_clk_ctrl0========== */

/* ==========subm_clk_ctrl1========== */

/* ==========subm_clk_ctrl2========== */

#define MISC_HAS_XEC_GEN21_HAS_CLK

/* ==========subm_clk_ctrl3========== */

/* ==========subm_clk_ctrl4========== */

/* ==========subm_clk_ctrl5========== */

/* ==========subm_clk_ctrl6========== */

/* ==========subm_clk_ctrl7========== */

#define  SYS_PLL_CLK_S_MUX_SEL_HSI    (0UL)
#define  SYS_PLL_CLK_S_MUX_SEL_HSE    (1UL)
#define  SYS_PLL_CLK_S_MUX_SEL_CLK_IN1    (2UL)
#define  SYS_PLL_CLK_S_MUX_SEL_CLK_IN2    (3UL)

#define  CORE1_PLL_CLK_S_MUX_SEL_HSI    (0UL)
#define  CORE1_PLL_CLK_S_MUX_SEL_HSE    (1UL)
#define  CORE1_PLL_CLK_S_MUX_SEL_CLK_IN1    (2UL)
#define  CORE1_PLL_CLK_S_MUX_SEL_CLK_IN2    (3UL)

#define  XUC_PLL_CLK_S_MUX_SEL_HSI    (0UL)
#define  XUC_PLL_CLK_S_MUX_SEL_HSE    (1UL)
#define  XUC_PLL_CLK_S_MUX_SEL_CLK_IN1    (2UL)
#define  XUC_PLL_CLK_S_MUX_SEL_CLK_IN2    (3UL)

#define  SYS_CLK_MUX_SEL_HSI    (0UL)
#define  SYS_CLK_MUX_SEL_HSE    (1UL)
#define  SYS_CLK_MUX_SEL_SYS_PLL_CLK    (2UL)
#define  SYS_CLK_MUX_SEL_SYS_PLL_CLK_DIV2    (3UL)
#define  SYS_CLK_MUX_SEL_CORE1_PLL_CLK    (4UL)
#define  SYS_CLK_MUX_SEL_XUC_PLL_CLK    (5UL)

#define  SYS_INTF_CLK_MUX_SEL_HSI    (0UL)
#define  SYS_INTF_CLK_MUX_SEL_HSE    (1UL)
#define  SYS_INTF_CLK_MUX_SEL_SYS_PLL_CLK    (2UL)
#define  SYS_INTF_CLK_MUX_SEL_SYS_PLL_CLK_DIV2    (3UL)
#define  SYS_INTF_CLK_MUX_SEL_CORE1_PLL_CLK    (4UL)
#define  SYS_INTF_CLK_MUX_SEL_XUC_PLL_CLK    (5UL)

#define  CLUSTER1_CLK_MUX_SEL_HSI    (0UL)
#define  CLUSTER1_CLK_MUX_SEL_HSE    (1UL)
#define  CLUSTER1_CLK_MUX_SEL_SYS_PLL_CLK    (2UL)
#define  CLUSTER1_CLK_MUX_SEL_CORE1_PLL_CLK    (3UL)
#define  CLUSTER1_CLK_MUX_SEL_XUC_PLL_CLK    (4UL)

#define  CLUSTER2_CLK_MUX_SEL_HSI    (0UL)
#define  CLUSTER2_CLK_MUX_SEL_HSE    (1UL)
#define  CLUSTER2_CLK_MUX_SEL_SYS_PLL_CLK    (2UL)
#define  CLUSTER2_CLK_MUX_SEL_CORE1_PLL_CLK    (3UL)
#define  CLUSTER2_CLK_MUX_SEL_XUC_PLL_CLK    (4UL)

#define  NACC0_CLK_S_MUX_SEL_HSI    (0UL)
#define  NACC0_CLK_S_MUX_SEL_HSE    (1UL)
#define  NACC0_CLK_S_MUX_SEL_SYS_PLL_CLK    (2UL)
#define  NACC0_CLK_S_MUX_SEL_CORE1_PLL_CLK    (3UL)
#define  NACC0_CLK_S_MUX_SEL_XUC_PLL_CLK    (4UL)

#define  SAI0_S0_CLK_S_MUX_SEL_HSI    (0UL)
#define  SAI0_S0_CLK_S_MUX_SEL_SYS_PLL_CLK    (1UL)
#define  SAI0_S0_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2    (2UL)
#define  SAI0_S0_CLK_S_MUX_SEL_CORE1_PLL_CLK    (3UL)
#define  SAI0_S0_CLK_S_MUX_SEL_XUC_PLL_CLK    (4UL)
#define  SAI0_S0_CLK_S_MUX_SEL_CLK_IN1    (5UL)
#define  SAI0_S0_CLK_S_MUX_SEL_CLK_IN2    (6UL)
#define  SAI0_S0_CLK_S_MUX_SEL_CLK_IN3    (7UL)
#define  SAI0_S0_CLK_S_MUX_SEL_CLK_IN4    (8UL)

#define  SAI0_S1_CLK_S_MUX_SEL_HSI    (0UL)
#define  SAI0_S1_CLK_S_MUX_SEL_SYS_PLL_CLK    (1UL)
#define  SAI0_S1_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2    (2UL)
#define  SAI0_S1_CLK_S_MUX_SEL_CORE1_PLL_CLK    (3UL)
#define  SAI0_S1_CLK_S_MUX_SEL_XUC_PLL_CLK    (4UL)
#define  SAI0_S1_CLK_S_MUX_SEL_CLK_IN1    (5UL)
#define  SAI0_S1_CLK_S_MUX_SEL_CLK_IN2    (6UL)
#define  SAI0_S1_CLK_S_MUX_SEL_CLK_IN3    (7UL)
#define  SAI0_S1_CLK_S_MUX_SEL_CLK_IN4    (8UL)

#define  SAI0_S2_CLK_S_MUX_SEL_HSI    (0UL)
#define  SAI0_S2_CLK_S_MUX_SEL_SYS_PLL_CLK    (1UL)
#define  SAI0_S2_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2    (2UL)
#define  SAI0_S2_CLK_S_MUX_SEL_CORE1_PLL_CLK    (3UL)
#define  SAI0_S2_CLK_S_MUX_SEL_XUC_PLL_CLK    (4UL)
#define  SAI0_S2_CLK_S_MUX_SEL_CLK_IN1    (5UL)
#define  SAI0_S2_CLK_S_MUX_SEL_CLK_IN2    (6UL)
#define  SAI0_S2_CLK_S_MUX_SEL_CLK_IN3    (7UL)
#define  SAI0_S2_CLK_S_MUX_SEL_CLK_IN4    (8UL)

#define  SAI0_S3_CLK_S_MUX_SEL_HSI    (0UL)
#define  SAI0_S3_CLK_S_MUX_SEL_SYS_PLL_CLK    (1UL)
#define  SAI0_S3_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2    (2UL)
#define  SAI0_S3_CLK_S_MUX_SEL_CORE1_PLL_CLK    (3UL)
#define  SAI0_S3_CLK_S_MUX_SEL_XUC_PLL_CLK    (4UL)
#define  SAI0_S3_CLK_S_MUX_SEL_CLK_IN1    (5UL)
#define  SAI0_S3_CLK_S_MUX_SEL_CLK_IN2    (6UL)
#define  SAI0_S3_CLK_S_MUX_SEL_CLK_IN3    (7UL)
#define  SAI0_S3_CLK_S_MUX_SEL_CLK_IN4    (8UL)

#define  SPDIFRX0_CLK_S_MUX_SEL_HSI    (0UL)
#define  SPDIFRX0_CLK_S_MUX_SEL_SYS_PLL_CLK    (1UL)
#define  SPDIFRX0_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2    (2UL)
#define  SPDIFRX0_CLK_S_MUX_SEL_CORE1_PLL_CLK    (3UL)
#define  SPDIFRX0_CLK_S_MUX_SEL_XUC_PLL_CLK    (4UL)
#define  SPDIFRX0_CLK_S_MUX_SEL_CLK_IN1    (5UL)
#define  SPDIFRX0_CLK_S_MUX_SEL_CLK_IN2    (6UL)
#define  SPDIFRX0_CLK_S_MUX_SEL_CLK_IN3    (7UL)
#define  SPDIFRX0_CLK_S_MUX_SEL_CLK_IN4    (8UL)

#define  DISP_PIXEL_CLK_S_MUX_SEL_HSI    (0UL)
#define  DISP_PIXEL_CLK_S_MUX_SEL_SYS_PLL_CLK    (1UL)
#define  DISP_PIXEL_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2    (2UL)
#define  DISP_PIXEL_CLK_S_MUX_SEL_CORE1_PLL_CLK    (3UL)
#define  DISP_PIXEL_CLK_S_MUX_SEL_XUC_PLL_CLK    (4UL)
#define  DISP_PIXEL_CLK_S_MUX_SEL_CLK_IN1    (5UL)
#define  DISP_PIXEL_CLK_S_MUX_SEL_CLK_IN2    (6UL)

#define  DCMI_PIXEL_CLK_S_MUX_SEL_HSI    (0UL)
#define  DCMI_PIXEL_CLK_S_MUX_SEL_SYS_PLL_CLK    (1UL)
#define  DCMI_PIXEL_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2    (2UL)
#define  DCMI_PIXEL_CLK_S_MUX_SEL_CORE1_PLL_CLK    (3UL)
#define  DCMI_PIXEL_CLK_S_MUX_SEL_XUC_PLL_CLK    (4UL)
#define  DCMI_PIXEL_CLK_S_MUX_SEL_CLK_IN1    (5UL)
#define  DCMI_PIXEL_CLK_S_MUX_SEL_CLK_IN2    (6UL)

#define  XEC_SYS_CLK_S_MUX_SEL_HSI    (0UL)
#define  XEC_SYS_CLK_S_MUX_SEL_SYS_PLL_CLK    (1UL)
#define  XEC_SYS_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2    (2UL)
#define  XEC_SYS_CLK_S_MUX_SEL_CORE1_PLL_CLK    (3UL)
#define  XEC_SYS_CLK_S_MUX_SEL_XUC_PLL_CLK    (4UL)
#define  XEC_SYS_CLK_S_MUX_SEL_CLK_IN1    (5UL)
#define  XEC_SYS_CLK_S_MUX_SEL_CLK_IN2    (6UL)

#define  XEC_RMII_CLK_S_MUX_SEL_HSI    (0UL)
#define  XEC_RMII_CLK_S_MUX_SEL_SYS_PLL_CLK    (1UL)
#define  XEC_RMII_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2    (2UL)
#define  XEC_RMII_CLK_S_MUX_SEL_CORE1_PLL_CLK    (3UL)
#define  XEC_RMII_CLK_S_MUX_SEL_XUC_PLL_CLK    (4UL)
#define  XEC_RMII_CLK_S_MUX_SEL_CLK_IN1    (5UL)
#define  XEC_RMII_CLK_S_MUX_SEL_CLK_IN2    (6UL)

#define  XUC_CLK_S_MUX_SEL_HSI    (0UL)
#define  XUC_CLK_S_MUX_SEL_SYS_PLL_CLK    (1UL)
#define  XUC_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2    (2UL)
#define  XUC_CLK_S_MUX_SEL_CORE1_PLL_CLK    (3UL)
#define  XUC_CLK_S_MUX_SEL_XUC_PLL_CLK    (4UL)
#define  XUC_CLK_S_MUX_SEL_CLK_IN1    (5UL)
#define  XUC_CLK_S_MUX_SEL_CLK_IN2    (6UL)

#define  BKDR_EFUSE_CLK_S_MUX_SEL_HSI    (0UL)
#define  BKDR_EFUSE_CLK_S_MUX_SEL_HSE    (1UL)
#define  BKDR_EFUSE_CLK_S_MUX_SEL_CLK_IN1    (2UL)
#define  BKDR_EFUSE_CLK_S_MUX_SEL_CLK_IN2    (3UL)

#define  CTC0_CLK_S_MUX_SEL_LSI    (0UL)
#define  CTC0_CLK_S_MUX_SEL_LSE    (1UL)
#define  CTC0_CLK_S_MUX_SEL_HSI    (2UL)
#define  CTC0_CLK_S_MUX_SEL_HSE    (3UL)
#define  CTC0_CLK_S_MUX_SEL_SYS_PLL_CLK    (4UL)
#define  CTC0_CLK_S_MUX_SEL_CORE1_PLL_CLK    (5UL)
#define  CTC0_CLK_S_MUX_SEL_XUC_PLL_CLK    (6UL)
#define  CTC0_CLK_S_MUX_SEL_CLK_IN1    (7UL)
#define  CTC0_CLK_S_MUX_SEL_CLK_IN2    (8UL)
#define  CTC0_CLK_S_MUX_SEL_CLK_IN3    (9UL)
#define  CTC0_CLK_S_MUX_SEL_CLK_IN4    (10UL)

#define  USB_TOP_EXTREFCLK_I_MUX_SEL_HSE    (0UL)
#define  USB_TOP_EXTREFCLK_I_MUX_SEL_XUC_PLL_CLK    (1UL)
#define  USB_TOP_EXTREFCLK_I_MUX_SEL_CLK_IN1    (2UL)
#define  USB_TOP_EXTREFCLK_I_MUX_SEL_CLK_IN2    (3UL)
#define  USB_TOP_EXTREFCLK_I_MUX_SEL_CLK_IN3    (4UL)
#define  USB_TOP_EXTREFCLK_I_MUX_SEL_CLK_IN4    (5UL)

#define  AOND_SYS_CLK_S_MUX_SEL_HSI    (0UL)
#define  AOND_SYS_CLK_S_MUX_SEL_HSE    (1UL)
#define  AOND_SYS_CLK_S_MUX_SEL_SYS_PLL_CLK    (2UL)
#define  AOND_SYS_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2    (3UL)
#define  AOND_SYS_CLK_S_MUX_SEL_CORE1_PLL_CLK    (4UL)
#define  AOND_SYS_CLK_S_MUX_SEL_XUC_PLL_CLK    (5UL)

#define  RTC_CLK_S_MUX_SEL_LSI    (0UL)
#define  RTC_CLK_S_MUX_SEL_LSE    (1UL)
#define  RTC_CLK_S_MUX_SEL_HSE_DIV_512_CLK_D    (2UL)

#define  CLK_TMR_TOGGLE_S_MUX_SEL_LSI    (0UL)
#define  CLK_TMR_TOGGLE_S_MUX_SEL_LSE    (1UL)
#define  CLK_TMR_TOGGLE_S_MUX_SEL_AOND_SYS_CLK    (2UL)

void qspi_xip2_frtdec_set_rst(ControlStatus status);

void qspi_xip0_frtdec_set_rst(ControlStatus status);

void hash0_set_rst(ControlStatus status);

void cryp0_set_rst(ControlStatus status);

void acryp0_set_rst(ControlStatus status);

void trng0_set_rst(ControlStatus status);

void brom_set_rst(ControlStatus status);

void efuse0_set_rst(ControlStatus status);

void hsm_udma_set_rst(ControlStatus status);

void core0_ppi_set_rst(ControlStatus status);

void basic_timer0_set_rst(ControlStatus status);

void qspi_xip2_frtdec_clk_en(ControlStatus status);

void qspi_xip0_frtdec_clk_en(ControlStatus status);

void hash0_clk_en(ControlStatus status);

void cryp0_clk_en(ControlStatus status);

void acryp0_clk_en(ControlStatus status);

void trng0_clk_en(ControlStatus status);

void brom_clk_en(ControlStatus status);

void efuse0_clk_en(ControlStatus status);

void hsm_udma_clk_en(ControlStatus status);

void core0_ppi_clk_en(ControlStatus status);

void basic_timer0_clk_en(ControlStatus status);

void qspi3_set_rst(ControlStatus status);

void qspi_xip2_set_rst(ControlStatus status);

void qspi_xip1_set_rst(ControlStatus status);

void qspi_xip0_set_rst(ControlStatus status);

void i2c3_set_rst(ControlStatus status);

void i2c2_set_rst(ControlStatus status);

void i2c1_set_rst(ControlStatus status);

void i2c0_set_rst(ControlStatus status);

void usart12_set_rst(ControlStatus status);

void usart11_set_rst(ControlStatus status);

void usart10_set_rst(ControlStatus status);

void usart9_set_rst(ControlStatus status);

void usart8_set_rst(ControlStatus status);

void usart7_set_rst(ControlStatus status);

void usart6_set_rst(ControlStatus status);

void usart5_set_rst(ControlStatus status);

void usart4_set_rst(ControlStatus status);

void usart3_set_rst(ControlStatus status);

void usart2_set_rst(ControlStatus status);

void usart1_set_rst(ControlStatus status);

void usart0_set_rst(ControlStatus status);

void opamp_set_rst(ControlStatus status);

void comp_set_rst(ControlStatus status);

void vref_set_rst(ControlStatus status);

void dac_set_rst(ControlStatus status);

void tsens_set_rst(ControlStatus status);

void adc_set_rst(ControlStatus status);

void pid0_set_rst(ControlStatus status);

void flt_macc0_set_rst(ControlStatus status);

void filter0_set_rst(ControlStatus status);

void nacc0_set_rst(ControlStatus status);

void jpeg0_set_rst(ControlStatus status);

void g2d0_set_rst(ControlStatus status);

void dcmi0_set_rst(ControlStatus status);

void disp0_set_rst(ControlStatus status);

void i2c2icb0_set_rst(ControlStatus status);

void lgpio0_set_rst(ControlStatus status);

void advanced_timer15_set_rst(ControlStatus status);

void advanced_timer14_set_rst(ControlStatus status);

void advanced_timer13_set_rst(ControlStatus status);

void advanced_timer12_set_rst(ControlStatus status);

void advanced_timer11_set_rst(ControlStatus status);

void advanced_timer10_set_rst(ControlStatus status);

void advanced_timer9_set_rst(ControlStatus status);

void advanced_timer8_set_rst(ControlStatus status);

void advanced_timer7_set_rst(ControlStatus status);

void advanced_timer6_set_rst(ControlStatus status);

void advanced_timer5_set_rst(ControlStatus status);

void advanced_timer4_set_rst(ControlStatus status);

void advanced_timer3_set_rst(ControlStatus status);

void advanced_timer2_set_rst(ControlStatus status);

void advanced_timer1_set_rst(ControlStatus status);

void advanced_timer0_set_rst(ControlStatus status);

void sai0_set_rst(ControlStatus status);

void xkan2_set_rst(ControlStatus status);

void xkan1_set_rst(ControlStatus status);

void xkan0_set_rst(ControlStatus status);

void qspi6_set_rst(ControlStatus status);

void qspi5_set_rst(ControlStatus status);

void qspi4_set_rst(ControlStatus status);

void ctc0_set_rst(ControlStatus status);

void capc0_set_rst(ControlStatus status);

void dfsdm0_set_rst(ControlStatus status);

void cec0_set_rst(ControlStatus status);

void swpmi0_set_rst(ControlStatus status);

void spdifrx0_set_rst(ControlStatus status);

void cordic0_set_rst(ControlStatus status);

void mdios0_set_rst(ControlStatus status);

void i3c0_set_rst(ControlStatus status);

void hs_sdio0_set_rst(ControlStatus status);

void sdio0_set_rst(ControlStatus status);

void iomux_set_rst(ControlStatus status);

void sys_udma_set_rst(ControlStatus status);

void pcrc0_set_rst(ControlStatus status);

void soc_glue_set_rst(ControlStatus status);

void idu_set_rst(ControlStatus status);

void xuc0_set_rst(ControlStatus status);

void xec_gen20_set_rst(ControlStatus status);

void gmc0_set_rst(ControlStatus status);

void fft0_set_rst(ControlStatus status);

void atb2axi0_set_rst(ControlStatus status);

void sys_cache_set_rst(ControlStatus status);

void acc_udma1_set_rst(ControlStatus status);

void flt_macc_udma_set_rst(ControlStatus status);

void acc_udma0_set_rst(ControlStatus status);

void qspi3_clk_en(ControlStatus status);

void qspi_xip2_clk_en(ControlStatus status);

void qspi_xip1_clk_en(ControlStatus status);

void qspi_xip0_clk_en(ControlStatus status);

void i2c3_clk_en(ControlStatus status);

void i2c2_clk_en(ControlStatus status);

void i2c1_clk_en(ControlStatus status);

void i2c0_clk_en(ControlStatus status);

void usart12_clk_en(ControlStatus status);

void usart11_clk_en(ControlStatus status);

void usart10_clk_en(ControlStatus status);

void usart9_clk_en(ControlStatus status);

void usart8_clk_en(ControlStatus status);

void usart7_clk_en(ControlStatus status);

void usart6_clk_en(ControlStatus status);

void usart5_clk_en(ControlStatus status);

void usart4_clk_en(ControlStatus status);

void usart3_clk_en(ControlStatus status);

void usart2_clk_en(ControlStatus status);

void usart1_clk_en(ControlStatus status);

void usart0_clk_en(ControlStatus status);

void opamp_clk_en(ControlStatus status);

void comp_clk_en(ControlStatus status);

void vref_clk_en(ControlStatus status);

void dac_clk_en(ControlStatus status);

void tsens_clk_en(ControlStatus status);

void adc_clk_en(ControlStatus status);

void pid0_clk_en(ControlStatus status);

void flt_macc0_clk_en(ControlStatus status);

void filter0_clk_en(ControlStatus status);

void nacc0_clk_en(ControlStatus status);

void jpeg0_clk_en(ControlStatus status);

void g2d0_clk_en(ControlStatus status);

void dcmi0_clk_en(ControlStatus status);

void disp0_clk_en(ControlStatus status);

void i2c2icb0_clk_en(ControlStatus status);

void lgpio0_clk_en(ControlStatus status);

void advanced_timer15_clk_en(ControlStatus status);

void advanced_timer14_clk_en(ControlStatus status);

void advanced_timer13_clk_en(ControlStatus status);

void advanced_timer12_clk_en(ControlStatus status);

void advanced_timer11_clk_en(ControlStatus status);

void advanced_timer10_clk_en(ControlStatus status);

void advanced_timer9_clk_en(ControlStatus status);

void advanced_timer8_clk_en(ControlStatus status);

void advanced_timer7_clk_en(ControlStatus status);

void advanced_timer6_clk_en(ControlStatus status);

void advanced_timer5_clk_en(ControlStatus status);

void advanced_timer4_clk_en(ControlStatus status);

void advanced_timer3_clk_en(ControlStatus status);

void advanced_timer2_clk_en(ControlStatus status);

void advanced_timer1_clk_en(ControlStatus status);

void advanced_timer0_clk_en(ControlStatus status);

void sai0_clk_en(ControlStatus status);

void xkan2_clk_en(ControlStatus status);

void xkan1_clk_en(ControlStatus status);

void xkan0_clk_en(ControlStatus status);

void qspi6_clk_en(ControlStatus status);

void qspi5_clk_en(ControlStatus status);

void qspi4_clk_en(ControlStatus status);

void ctc0_clk_en(ControlStatus status);

void capc0_clk_en(ControlStatus status);

void dfsdm0_clk_en(ControlStatus status);

void cec0_clk_en(ControlStatus status);

void swpmi0_clk_en(ControlStatus status);

void spdifrx0_clk_en(ControlStatus status);

void cordic0_clk_en(ControlStatus status);

void mdios0_clk_en(ControlStatus status);

void i3c0_clk_en(ControlStatus status);

void hs_sdio0_clk_en(ControlStatus status);

void sdio0_clk_en(ControlStatus status);

void iomux_clk_en(ControlStatus status);

void sys_udma_clk_en(ControlStatus status);

void pcrc0_clk_en(ControlStatus status);

void soc_glue_clk_en(ControlStatus status);

void idu_clk_en(ControlStatus status);

void xuc0_clk_en(ControlStatus status);

void xec_gen20_clk_en(ControlStatus status);

void gmc0_clk_en(ControlStatus status);

void fft0_clk_en(ControlStatus status);

void atb2axi0_clk_en(ControlStatus status);

void sys_cache_clk_en(ControlStatus status);

void acc_udma1_clk_en(ControlStatus status);

void flt_macc_udma_clk_en(ControlStatus status);

void acc_udma0_clk_en(ControlStatus status);

void sys_pll_clk2_div(uint32_t div_val) ;

void sys_clk_dft_div(uint32_t div_val) ;

void sys_intf_clk_dft_div(uint32_t div_val) ;

void pad_clk_dft_1_div(uint32_t div_val) ;

void pad_clk_dft_2_div(uint32_t div_val) ;

void g2d0_clk_div(uint32_t div_val) ;

void jpeg0_clk_div(uint32_t div_val) ;

void flt_macc0_clk_div(uint32_t div_val) ;

void fft0_clk_div(uint32_t div_val) ;

void idu_clk_div(uint32_t div_val) ;

void soc_glue_clk_div(uint32_t div_val) ;

void hsm_udma_clk_div(uint32_t div_val) ;

void sys_udma_clk_div(uint32_t div_val) ;

void acc_udma0_clk_div(uint32_t div_val) ;

void acc_udma1_clk_div(uint32_t div_val) ;

void flt_macc_udma_clk_div(uint32_t div_val) ;

void atb2axi_clk_div(uint32_t div_val) ;

void hsm_rtc_clk_div(uint32_t div_val) ;

void nacc0_clk_div(uint32_t div_val) ;

void filter0_clk_div(uint32_t div_val) ;

void iomux_clk_div(uint32_t div_val) ;

void usart0_clk_div(uint32_t div_val) ;

void usart0_intf_clk_div(uint32_t div_val) ;

void usart1_clk_div(uint32_t div_val) ;

void usart1_intf_clk_div(uint32_t div_val) ;

void usart2_clk_div(uint32_t div_val) ;

void usart2_intf_clk_div(uint32_t div_val) ;

void usart3_clk_div(uint32_t div_val) ;

void usart3_intf_clk_div(uint32_t div_val) ;

void usart4_clk_div(uint32_t div_val) ;

void usart4_intf_clk_div(uint32_t div_val) ;

void usart5_clk_div(uint32_t div_val) ;

void usart5_intf_clk_div(uint32_t div_val) ;

void usart6_clk_div(uint32_t div_val) ;

void usart6_intf_clk_div(uint32_t div_val) ;

void usart7_clk_div(uint32_t div_val) ;

void usart7_intf_clk_div(uint32_t div_val) ;

void usart8_clk_div(uint32_t div_val) ;

void usart8_intf_clk_div(uint32_t div_val) ;

void usart9_clk_div(uint32_t div_val) ;

void usart9_intf_clk_div(uint32_t div_val) ;

void usart10_clk_div(uint32_t div_val) ;

void usart10_intf_clk_div(uint32_t div_val) ;

void usart11_clk_div(uint32_t div_val) ;

void usart11_intf_clk_div(uint32_t div_val) ;

void usart12_clk_div(uint32_t div_val) ;

void usart12_intf_clk_div(uint32_t div_val) ;

void pid0_clk_div(uint32_t div_val) ;

void i2c0_clk_div(uint32_t div_val) ;

void i2c0_intf_clk_div(uint32_t div_val) ;

void i2c1_clk_div(uint32_t div_val) ;

void i2c1_intf_clk_div(uint32_t div_val) ;

void i2c2_clk_div(uint32_t div_val) ;

void i2c2_intf_clk_div(uint32_t div_val) ;

void i2c3_clk_div(uint32_t div_val) ;

void i2c3_intf_clk_div(uint32_t div_val) ;

void i3c0_clk_div(uint32_t div_val) ;

void i3c0_intf_clk_div(uint32_t div_val) ;

void qspi_xip0_clk_div(uint32_t div_val) ;

void qspi_xip0_intf_clk_div(uint32_t div_val) ;

void qspi_xip1_clk_div(uint32_t div_val) ;

void qspi_xip1_intf_clk_div(uint32_t div_val) ;

void qspi_xip2_clk_div(uint32_t div_val) ;

void qspi_xip2_intf_clk_div(uint32_t div_val) ;

void qspi3_clk_div(uint32_t div_val) ;

void qspi3_intf_clk_div(uint32_t div_val) ;

void qspi4_clk_div(uint32_t div_val) ;

void qspi4_intf_clk_div(uint32_t div_val) ;

void qspi5_clk_div(uint32_t div_val) ;

void qspi5_intf_clk_div(uint32_t div_val) ;

void qspi6_clk_div(uint32_t div_val) ;

void qspi6_intf_clk_div(uint32_t div_val) ;

void xkan0_clk_div(uint32_t div_val) ;

void xkan0_intf_clk_div(uint32_t div_val) ;

void xkan1_clk_div(uint32_t div_val) ;

void xkan1_intf_clk_div(uint32_t div_val) ;

void xkan2_clk_div(uint32_t div_val) ;

void xkan2_intf_clk_div(uint32_t div_val) ;

void sai0_clk_div(uint32_t div_val) ;

void sai0_s0_intf_clk_div(uint32_t div_val) ;

void sai0_s1_intf_clk_div(uint32_t div_val) ;

void sai0_s2_intf_clk_div(uint32_t div_val) ;

void sai0_s3_intf_clk_div(uint32_t div_val) ;

void lgpio0_clk_div(uint32_t div_val) ;

void advanced_timer0_clk_div(uint32_t div_val) ;

void advanced_timer1_clk_div(uint32_t div_val) ;

void advanced_timer2_clk_div(uint32_t div_val) ;

void advanced_timer3_clk_div(uint32_t div_val) ;

void advanced_timer4_clk_div(uint32_t div_val) ;

void advanced_timer5_clk_div(uint32_t div_val) ;

void advanced_timer6_clk_div(uint32_t div_val) ;

void advanced_timer7_clk_div(uint32_t div_val) ;

void advanced_timer8_clk_div(uint32_t div_val) ;

void advanced_timer9_clk_div(uint32_t div_val) ;

void advanced_timer10_clk_div(uint32_t div_val) ;

void advanced_timer11_clk_div(uint32_t div_val) ;

void advanced_timer12_clk_div(uint32_t div_val) ;

void advanced_timer13_clk_div(uint32_t div_val) ;

void advanced_timer14_clk_div(uint32_t div_val) ;

void advanced_timer15_clk_div(uint32_t div_val) ;

void pcrc0_clk_div(uint32_t div_val) ;

void disp0_clk_div(uint32_t div_val) ;

void disp0_intf_clk_div(uint32_t div_val) ;

void dcmi0_clk_div(uint32_t div_val) ;

void dcmi0_intf_clk_div(uint32_t div_val) ;

void gmc0_clk_div(uint32_t div_val) ;

void xec_gen20_sys_clk_div(uint32_t div_val) ;

void xec_gen2_sys_clk_div(uint32_t div_val) ;

void rmii_clk_ref_div(uint32_t div_val) ;

void ptp_ref_clk_div(uint32_t div_val) ;

void xuc0_clk_div(uint32_t div_val) ;

void xuc_clk_phy_div(uint32_t div_val) ;

void usb_top0_clk_div(uint32_t div_val) ;

void usb_top0_scan_clk_480_div(uint32_t div_val) ;

void usb_top_clkcore_div(uint32_t div_val) ;

void sdio0_clk_div(uint32_t div_val) ;

void sdio0_intf_clk_div(uint32_t div_val) ;

void hs_sdio0_clk_div(uint32_t div_val) ;

void hs_sdio0_intf_clk_div(uint32_t div_val) ;

void mdios0_clk_div(uint32_t div_val) ;

void cordic0_clk_div(uint32_t div_val) ;

void spdifrx0_clk_div(uint32_t div_val) ;

void spdifrx0_intf_clk_div(uint32_t div_val) ;

void swpmi0_clk_div(uint32_t div_val) ;

void swpmi0_intf_clk_div(uint32_t div_val) ;

void cec0_clk_div(uint32_t div_val) ;

void cec0_intf_clk_div(uint32_t div_val) ;

void dfsdm0_clk_div(uint32_t div_val) ;

void dfsdm0_intf_clk_div(uint32_t div_val) ;

void capc0_clk_div(uint32_t div_val) ;

void capc0_intf_clk_div(uint32_t div_val) ;

void basic_timer0_clk_div(uint32_t div_val) ;

void acryp0_clk_div(uint32_t div_val) ;

void cryp0_clk_div(uint32_t div_val) ;

void hash0_clk_div(uint32_t div_val) ;

void trng0_clk_div(uint32_t div_val) ;

void trng0_clk_smp_div(uint32_t div_val) ;

void wwdg0_clk_div(uint32_t div_val) ;

void wwdg1_clk_div(uint32_t div_val) ;

void brom_clk_div(uint32_t div_val) ;

void tsens_intf_clk_div(uint32_t div_val) ;

void adc_clk_div(uint32_t div_val) ;

void dac_clk_div(uint32_t div_val) ;

void vref_clk_div(uint32_t div_val) ;

void tsens_clk_div(uint32_t div_val) ;

void pvd_clk_div(uint32_t div_val) ;

void comp_clk_div(uint32_t div_val) ;

void opamp_clk_div(uint32_t div_val) ;

void ctc0_clk_div(uint32_t div_val) ;

void ctc0_ref_clk_div(uint32_t div_val) ;

void lsi_set_rst(ControlStatus status);

void ldo_1a_set_rst(ControlStatus status);

void iomux_aond_set_rst(ControlStatus status);

void lsi_clk_en(ControlStatus status);

void ldo_1a_clk_en(ControlStatus status);

void iomux_aond_clk_en(ControlStatus status);

void hse_512_clk_d_div(uint32_t div_val) ;

void aond_sys_clk_div(uint32_t div_val) ;

void clk_tmr_toggle_div(uint32_t div_val) ;

void usb_top0_set_rst(ControlStatus status);

void usb_top0_clk_en(ControlStatus status);

void ddr_top0_set_rst(ControlStatus status);

void ddr_top0_clk_en(ControlStatus status);

void xec_gen21_set_rst(ControlStatus status);

void xec_gen21_clk_en(ControlStatus status);

#define QSPI_XIP2_FRTDEC_ABORT_EVENT
void qspi_xip2_frtdec_abort_event(ControlStatus status);

#define QSPI_XIP0_FRTDEC_ABORT_EVENT
void qspi_xip0_frtdec_abort_event(ControlStatus status);

void sys_pll_clk_s_mux_sel(uint32_t src_sel);

void core1_pll_clk_s_mux_sel(uint32_t src_sel);

void xuc_pll_clk_s_mux_sel(uint32_t src_sel);

void sys_clk_mux_sel(uint32_t src_sel);

void sys_intf_clk_mux_sel(uint32_t src_sel);

void cluster1_clk_mux_sel(uint32_t src_sel);

void cluster2_clk_mux_sel(uint32_t src_sel);

void nacc0_clk_s_mux_sel(uint32_t src_sel);

void sai0_s0_clk_s_mux_sel(uint32_t src_sel);

void sai0_s1_clk_s_mux_sel(uint32_t src_sel);

void sai0_s2_clk_s_mux_sel(uint32_t src_sel);

void sai0_s3_clk_s_mux_sel(uint32_t src_sel);

void spdifrx0_clk_s_mux_sel(uint32_t src_sel);

void disp_pixel_clk_s_mux_sel(uint32_t src_sel);

void dcmi_pixel_clk_s_mux_sel(uint32_t src_sel);

void xec_sys_clk_s_mux_sel(uint32_t src_sel);

void xec_rmii_clk_s_mux_sel(uint32_t src_sel);

void xuc_clk_s_mux_sel(uint32_t src_sel);

void bkdr_efuse_clk_s_mux_sel(uint32_t src_sel);

void ctc0_clk_s_mux_sel(uint32_t src_sel);

void usb_top_extrefclk_i_mux_sel(uint32_t src_sel);

void pll_ctrl0_sys_pll_clk(ControlStatus status);
uint32_t pll_ctrl0_sys_pll_clk_lock(void);
void pll_ctrl0_sys_pll_clk_bp(ControlStatus Status);

void pll_ctrl1_core1_pll_clk(ControlStatus status);
uint32_t pll_ctrl1_core1_pll_clk_lock(void);
void pll_ctrl1_core1_pll_clk_bp(ControlStatus Status);

void pll_ctrl2_xuc_pll_clk(ControlStatus status);
uint32_t pll_ctrl2_xuc_pll_clk_lock(void);
void pll_ctrl2_xuc_pll_clk_bp(ControlStatus Status);

#define DBG_BK_EN
void dbg_bk_en(ControlStatus status);

#define DBG_JTAG_DWBYPASS
void dbg_jtag_dwbypass(ControlStatus status);

#define DBG_JTAG_DWEN
uint32_t dbg_jtag_dwen(void);

#define CORE0_DCACHE_DISABLE_INIT
void core0_dcache_disable_init(ControlStatus status);

#define CORE0_ICACHE_DISABLE_INIT
void core0_icache_disable_init(ControlStatus status);

#define CORE0_OVERRIDE_DM_SLEEP
void core0_override_dm_sleep(ControlStatus status);

#define HSE_DS
void hse_ds(uint32_t val);
#define MISC_HAS_HSE_DS

#define TESTMUX_D_TEST_SEL
void testmux_d_test_sel(uint32_t val);
#define MISC_HAS_TESTMUX_D_TEST_SEL

#define TESTMUX_D_TESTMUX_BYPASS_MODE
void testmux_d_testmux_bypass_mode(ControlStatus status);

#define TESTMUX_D_TEST_EN
void testmux_d_test_en(ControlStatus status);

#define QSPI6_FLASH_SPARE_SEL
void qspi6_flash_spare_sel(ControlStatus status);

#define QSPI6_FLASH_DW32_SEL
void qspi6_flash_dw32_sel(ControlStatus status);

#define QSPI5_FLASH_SPARE_SEL
void qspi5_flash_spare_sel(ControlStatus status);

#define QSPI5_FLASH_DW32_SEL
void qspi5_flash_dw32_sel(ControlStatus status);

#define QSPI4_FLASH_SPARE_SEL
void qspi4_flash_spare_sel(ControlStatus status);

#define QSPI4_FLASH_DW32_SEL
void qspi4_flash_dw32_sel(ControlStatus status);

#define QSPI3_FLASH_SPARE_SEL
void qspi3_flash_spare_sel(ControlStatus status);

#define QSPI3_FLASH_DW32_SEL
void qspi3_flash_dw32_sel(ControlStatus status);

#define QSPI_XIP2_FLASH_SPARE_SEL
void qspi_xip2_flash_spare_sel(ControlStatus status);

#define QSPI_XIP2_FLASH_DW32_SEL
void qspi_xip2_flash_dw32_sel(ControlStatus status);

#define QSPI_XIP1_FLASH_SPARE_SEL
void qspi_xip1_flash_spare_sel(ControlStatus status);

#define QSPI_XIP1_FLASH_DW32_SEL
void qspi_xip1_flash_dw32_sel(ControlStatus status);

#define QSPI_XIP0_FLASH_SPARE_SEL
void qspi_xip0_flash_spare_sel(ControlStatus status);

#define QSPI_XIP0_FLASH_DW32_SEL
void qspi_xip0_flash_dw32_sel(ControlStatus status);

#define SOC_CLK_CLUSTER1_CORE0_HART_HALTED
uint32_t soc_clk_cluster1_core0_hart_halted(void);

#define SOC_CLK_CLUSTER1_CORE0_CORE_SLEEP_VALUE
uint32_t soc_clk_cluster1_core0_core_sleep_value(void);

#define SOC_CLK_CLUSTER1_CORE0_STOP_ON_RESET
void soc_clk_cluster1_core0_stop_on_reset(ControlStatus status);

#define SOC_CLK_CLUSTER1_OVERRIDE_DM_SLEEP
void soc_clk_cluster1_override_dm_sleep(ControlStatus status);

#define SOC_CLK_CLUSTER1_CORE0_BPU_DISABLE_INIT
void soc_clk_cluster1_core0_bpu_disable_init(ControlStatus status);

#define SOC_CLK_CLUSTER1_CORE0_MMU_TLB_DISABLE_INIT
void soc_clk_cluster1_core0_mmu_tlb_disable_init(ControlStatus status);

#define SOC_CLK_CLUSTER1_CORE0_ICACHE_DISABLE_INIT
void soc_clk_cluster1_core0_icache_disable_init(ControlStatus status);

#define SOC_CLK_CLUSTER1_CORE0_DCACHE_DISABLE_INIT
void soc_clk_cluster1_core0_dcache_disable_init(ControlStatus status);

#define SOC_CLK_CLUSTER1_CORE1_HART_HALTED
uint32_t soc_clk_cluster1_core1_hart_halted(void);

#define SOC_CLK_CLUSTER1_CORE1_CORE_SLEEP_VALUE
uint32_t soc_clk_cluster1_core1_core_sleep_value(void);

#define SOC_CLK_CLUSTER1_CORE1_STOP_ON_RESET
void soc_clk_cluster1_core1_stop_on_reset(ControlStatus status);

#define SOC_CLK_CLUSTER1_CORE1_BPU_DISABLE_INIT
void soc_clk_cluster1_core1_bpu_disable_init(ControlStatus status);

#define SOC_CLK_CLUSTER1_CORE1_MMU_TLB_DISABLE_INIT
void soc_clk_cluster1_core1_mmu_tlb_disable_init(ControlStatus status);

#define SOC_CLK_CLUSTER1_CORE1_ICACHE_DISABLE_INIT
void soc_clk_cluster1_core1_icache_disable_init(ControlStatus status);

#define SOC_CLK_CLUSTER1_CORE1_DCACHE_DISABLE_INIT
void soc_clk_cluster1_core1_dcache_disable_init(ControlStatus status);

#define SOC_CLK_CLUSTER2_CORE0_CORE_SLEEP_VALUE
uint32_t soc_clk_cluster2_core0_core_sleep_value(void);

#define SOC_CLK_CLUSTER2_CORE0_STOP_ON_RESET
void soc_clk_cluster2_core0_stop_on_reset(ControlStatus status);

#define SOC_CLK_CLUSTER2_OVERRIDE_DM_SLEEP
void soc_clk_cluster2_override_dm_sleep(ControlStatus status);

#define SOC_CLK_CLUSTER2_CORE0_BPU_DISABLE_INIT
void soc_clk_cluster2_core0_bpu_disable_init(ControlStatus status);

#define SOC_CLK_CLUSTER2_CORE0_MMU_TLB_DISABLE_INIT
void soc_clk_cluster2_core0_mmu_tlb_disable_init(ControlStatus status);

#define SOC_CLK_CLUSTER2_CORE0_ICACHE_DISABLE_INIT
void soc_clk_cluster2_core0_icache_disable_init(ControlStatus status);

#define SOC_CLK_CLUSTER2_CORE0_DCACHE_DISABLE_INIT
void soc_clk_cluster2_core0_dcache_disable_init(ControlStatus status);

#define SOC_CLK_CLUSTER2_CORE1_CORE_SLEEP_VALUE
uint32_t soc_clk_cluster2_core1_core_sleep_value(void);

#define SOC_CLK_CLUSTER2_CORE1_STOP_ON_RESET
void soc_clk_cluster2_core1_stop_on_reset(ControlStatus status);

#define SOC_CLK_CLUSTER2_CORE1_BPU_DISABLE_INIT
void soc_clk_cluster2_core1_bpu_disable_init(ControlStatus status);

#define SOC_CLK_CLUSTER2_CORE1_MMU_TLB_DISABLE_INIT
void soc_clk_cluster2_core1_mmu_tlb_disable_init(ControlStatus status);

#define SOC_CLK_CLUSTER2_CORE1_ICACHE_DISABLE_INIT
void soc_clk_cluster2_core1_icache_disable_init(ControlStatus status);

#define SOC_CLK_CLUSTER2_CORE1_DCACHE_DISABLE_INIT
void soc_clk_cluster2_core1_dcache_disable_init(ControlStatus status);

#define HSE_RESTART
void hse_restart(ControlStatus status);

#define D_HSI_LDO_VOUT_TEST_EN
void d_hsi_ldo_vout_test_en(ControlStatus status);

#define D_HSI_DRFT_CTRL
void d_hsi_drft_ctrl(uint32_t val);
#define MISC_HAS_D_HSI_DRFT_CTRL

#define D_HSI_FREQ_CTRL
void d_hsi_freq_ctrl(uint32_t val);
#define MISC_HAS_D_HSI_FREQ_CTRL

#define D_HSI_LDO_VSET
void d_hsi_ldo_vset(uint32_t val);
#define MISC_HAS_D_HSI_LDO_VSET

#define XUC_PLL_CLK_D_PLL_FORCE_LOCK
void xuc_pll_clk_d_pll_force_lock(ControlStatus status);

#define CORE1_PLL_CLK_D_PLL_FORCE_LOCK
void core1_pll_clk_d_pll_force_lock(ControlStatus status);

#define SYS_PLL_CLK_D_PLL_FORCE_LOCK
void sys_pll_clk_d_pll_force_lock(ControlStatus status);

#define PLL_XUC_PLL_CLK_O_PLL_VSET
void pll_xuc_pll_clk_o_pll_vset(uint32_t val);
#define MISC_HAS_PLL_XUC_PLL_CLK_O_PLL_VSET

#define PLL_CORE1_PLL_CLK_O_PLL_VSET
void pll_core1_pll_clk_o_pll_vset(uint32_t val);
#define MISC_HAS_PLL_CORE1_PLL_CLK_O_PLL_VSET

#define PLL_SYS_PLL_CLK_O_PLL_VSET
void pll_sys_pll_clk_o_pll_vset(uint32_t val);
#define MISC_HAS_PLL_SYS_PLL_CLK_O_PLL_VSET

#define D_BGR_VREF_TEST_EN
void d_bgr_vref_test_en(ControlStatus status);

#define D_BGR_VBG_TEST_EN
void d_bgr_vbg_test_en(ControlStatus status);

#define D_BGR_VSET
void d_bgr_vset(uint32_t val);
#define MISC_HAS_D_BGR_VSET

#define ddr_top0_DDR_DATA_RET
void ddr_top0_ddr_data_ret(ControlStatus status);

#define CLEAR_RESET_STATUS
void clear_reset_status(void);
#define GET_STATUS_SOC_C2_SYSRSTREQ
uint32_t get_status_soc_c2_sysrstreq(void);
uint32_t Get_status_soc_c2_sysrstreq(void);
#define GET_STATUS_SOC_C1_SYSRSTREQ
uint32_t get_status_soc_c1_sysrstreq(void);
uint32_t Get_status_soc_c1_sysrstreq(void);
#define GET_STATUS_SOC_C0_SYSRSTREQ
uint32_t get_status_soc_c0_sysrstreq(void);
uint32_t Get_status_soc_c0_sysrstreq(void);
#define GET_STATUS_SOC_RCC_CORE2_RST_N
uint32_t get_status_soc_rcc_core2_rst_n(void);
uint32_t Get_status_soc_rcc_core2_rst_n(void);
#define GET_STATUS_SOC_RCC_CORE1_RST_N
uint32_t get_status_soc_rcc_core1_rst_n(void);
uint32_t Get_status_soc_rcc_core1_rst_n(void);
#define GET_STATUS_SOC_RCC_CORE0_RST_N
uint32_t get_status_soc_rcc_core0_rst_n(void);
uint32_t Get_status_soc_rcc_core0_rst_n(void);
#define GET_STATUS_SOC_RCC_BDRST_N
uint32_t get_status_soc_rcc_bdrst_n(void);
uint32_t Get_status_soc_rcc_bdrst_n(void);
#define GET_STATUS_IWDG0_IWDG_RST_O
uint32_t get_status_iwdg0_iwdg_rst_o(void);
uint32_t Get_status_iwdg0_iwdg_rst_o(void);
#define GET_STATUS_WWDG1_WDOGRES
uint32_t get_status_wwdg1_wdogres(void);
uint32_t Get_status_wwdg1_WDOGRES(void);
#define GET_STATUS_WWDG0_WDOGRES
uint32_t get_status_wwdg0_wdogres(void);
uint32_t Get_status_wwdg0_WDOGRES(void);
#define GET_STATUS_BROM_CPU_RST_N_O
uint32_t get_status_brom_cpu_rst_n_o(void);
uint32_t Get_status_brom_cpu_rst_n_o(void);
#define GET_STATUS_CLUSTER2_SYSRSTREQ
uint32_t get_status_cluster2_sysrstreq(void);
uint32_t Get_status_cluster2_sysrstreq(void);
#define GET_STATUS_CLUSTER1_SYSRSTREQ
uint32_t get_status_cluster1_sysrstreq(void);
uint32_t Get_status_cluster1_sysrstreq(void);
#define GET_STATUS_CORE0_SYSRSTREQ
uint32_t get_status_core0_sysrstreq(void);
uint32_t Get_status_core0_sysrstreq(void);
#define GET_STATUS_PUDC_V33_FP
uint32_t get_status_pudc_v33_fp(void);
uint32_t Get_status_pudc_v33_FP(void);
#define GET_STATUS_POR_AON
uint32_t get_status_por_aon(void);
uint32_t Get_status_por_aon(void);
#define GET_STATUS_POR_PSI
uint32_t get_status_por_psi(void);
uint32_t Get_status_por_psi(void);
#define GET_STATUS_POR_SYS
uint32_t get_status_por_sys(void);
uint32_t Get_status_por_sys(void);
#define GET_STATUS_NRST
uint32_t get_status_nrst(void);
uint32_t Get_status_nrst(void);

void aond_sys_clk_s_mux_sel(uint32_t src_sel);

void rtc_clk_s_mux_sel(uint32_t src_sel);

void clk_tmr_toggle_s_mux_sel(uint32_t src_sel);

#define BKP_RAM_DS_N
void bkp_ram_ds_n(ControlStatus status);

#define BKP_RAM_PD_N
void bkp_ram_pd_n(ControlStatus status);

#define CLUSTER2_SYSRSTREQ_EN
void cluster2_sysrstreq_en(ControlStatus status);

#define CLUSTER1_SYSRSTREQ_EN
void cluster1_sysrstreq_en(ControlStatus status);

#define CORE0_SYSRSTREQ_EN
void core0_sysrstreq_en(ControlStatus status);

#define LSE_DS
void lse_ds(uint32_t val);
#define MISC_HAS_LSE_DS

#define LSE_RESTART
void lse_restart(ControlStatus status);

#define LSE_ON
void lse_on(ControlStatus status);

#define SOC_RCC_CORE2_RST_N
void soc_rcc_core2_rst_n(ControlStatus status);

#define SOC_RCC_CORE1_RST_N
void soc_rcc_core1_rst_n(ControlStatus status);

#define SOC_RCC_CORE0_RST_N
void soc_rcc_core0_rst_n(ControlStatus status);

#define SOC_RCC_BDRST_N
void soc_rcc_bdrst_n(ControlStatus status);

#define DDR_OSC_DS
void ddr_osc_ds(uint32_t val);
#define MISC_HAS_DDR_OSC_DS

#define DDR_OSC_ON
void ddr_osc_on(ControlStatus status);

#define DDR_OSC_RESTART
void ddr_osc_restart(ControlStatus status);

void all_clk_div(uint32_t div_val);

#ifdef __cplusplus
}
#endif

#endif

/* _T0_MISC_H */
