#ifndef _T0_XUC_H_
#define _T0_XUC_H_
/**
 * @file    t0_xuc.h
 * @brief   This file contains all the functions prototypes for the xuc firmware
 */
#include "t0.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
  USB_DEVICE_MODE  = 0,
  USB_HOST_MODE    = 1,
  USB_DRD_MODE     = 2
} USB_OTG_ModeTypeDef;

typedef enum
{
  USB_EP_MODE_ISOC    = 0,
  USB_EP_MODE_BULK    = 1,
  USB_EP_MODE_INT     = 2,
  USB_EP_MODE_CTRL    = 3
} USB_EP_ModeTypeDef;

typedef enum
{
  USB_LS_SPEED      = 0,
  USB_FS_SPEED      = 1,
  USB_HS_SPEED      = 2,
} USB_EP_SpeedTypeDef;

typedef enum
{
    USB_PHY_INNER     = 0,
    USB_PHY_ULPI      = 1,
    USB_PHY_TOP       = 2,
} USB_EP_PHYTypeDef;

/**
 * @brief       USB initialization configuration structure
 * @note        Used by usb_init() to configure the USB controller:
 *              work mode, PHY type and bus speed.
 */
typedef struct
{
    USB_OTG_ModeTypeDef  mode;     /*!< USB work mode: USB_DEVICE_MODE / USB_HOST_MODE */
    USB_EP_PHYTypeDef    phy_type; /*!< USB PHY type: USB_PHY_INNER / USB_PHY_ULPI */
    USB_EP_SpeedTypeDef  speed;    /*!< USB bus speed: USB_LS_SPEED / USB_FS_SPEED / USB_HS_SPEED */
} usb_cfg_t;

#define USB_OTG_SPEED_HIGH                    1U
#define USB_OTG_SPEED_FULL                    0U
#define USB_OTG_SPEED_LOW                     2U

#define USB_EP_OUT 0
#define USB_EP_IN  1
#define USB_EP_IN_OUT  1

/* ===== USB PHY initialization constants ===== */
/*
 * Standalone USB TOP PHY register block. USB_TOP0_CFG_PHY in t0.h uses the
 * undefined type USB_TOP_CFG_PHY_TypeDef, so it is accessed as USB_TOP_TypeDef,
 * the same way USB_DEMO_HID does.
 */
#define USB_TOP_PHY_REGS                ((USB_TOP_TypeDef *) USB_TOP0_CFG_PHY_BASE)

#define USB_PHY_MISC_VAL                0x24072807UL                  /*!< PHY_TIM_CFG17(0x80) */
#define USB_TEST_PKT_INTV_VAL           0xA80UL                       /*!< TEST_PACKET_INTVAL(0xB0) */
#define USB_PHY_TUNE_FS                 ((59785UL << 16) | 59999UL)   /*!< MFRAME_CYCLES(0xD0): FS tuning for host role */
#define USB_PHY_TUNE_ULPI_HS            ((7489UL << 16) | 7499UL)     /*!< MFRAME_CYCLES(0xD0): ULPI / usb-top */
#define USB_PHY_TUNE_INNER_HS           0xe989ea5fUL                  /*!< MFRAME_CYCLES(0xD0): inside PHY, device role */
#define USB_PHY_XRSTN_DELAY_MS          200UL                         /*!< XRSTN reset hold time */

#define USB_ID_OFFSET                                                 0x0 /*!< USB ID */
#define USB_GLB_CFG_OFFSET                                            0x4 /*!< Global Configure */
#define USB_EP_INT_OFFSET                                             0x8 /*!< Endpoint Interrupt Status */
#define USB_EP_INT_EN_OFFSET                                          0xc /*!< Endpoint Interrupt Enable */
#define USB_GLB_INT_OFFSET                                            0x10 /*!< Connection Interrupt Status */
#define USB_GLB_INT_EN_OFFSET                                         0x14 /*!< Connection Interrupt Enable */
#define USB_FRAME_NUM_OFFSET                                          0x18 /*!< Frame Number */
#define USB_TEST_MODE_OFFSET                                          0x1c /*!< Test Mode */
#define USB_CMD_SENT_INTV_OFFSET                                      0x24 /*!< Command Sent Interval */
#define USB_TRANS_INTV_OFFSET                                         0x28 /*!< Transaction Interval */
#define USB_ISO_INTV_OFFSET                                           0x2c /*!< Isochronous Transaction Interval */
#define USB_BULK_SS2NEXT_INTV_OFFSET                                  0x30 /*!< Bulk Start-Split to Next Command Interval */
#define USB_BULK_CS2NEXT_INTV_OFFSET                                  0x34 /*!< Bulk Complete-Split to Next Command Interval */
#define USB_BULK_CS2IMM_INTV_OFFSET                                   0x38 /*!< Bulk Complete-Split to Immediate Complete-Split Interval */
#define USB_INT_INTV_OFFSET                                           0x3c /*!< Interrupt Transaction Interval */
#define USB_PHY_TIM_CFG1_OFFSET                                       0x40 /*!< Time Configure-1 for PHY Control */
#define USB_PHY_TIM_CFG2_OFFSET                                       0x44 /*!< Time Configure-2 for PHY Control */
#define USB_PHY_TIM_CFG3_OFFSET                                       0x48 /*!< Time Configure-3 for PHY Control */
#define USB_PHY_TIM_CFG4_OFFSET                                       0x4c /*!< Time Configure-4 for PHY Control */
#define USB_PHY_TIM_CFG5_OFFSET                                       0x50 /*!< Time Configure-5 for PHY Control */
#define USB_PHY_TIM_CFG6_OFFSET                                       0x54 /*!< Time Configure-6 for PHY Control */
#define USB_PHY_TIM_CFG7_OFFSET                                       0x58 /*!< Time Configure-7 for PHY Control */
#define USB_PHY_TIM_CFG8_OFFSET                                       0x5c /*!< Time Configure-8 for PHY Control */
#define USB_PHY_TIM_CFG9_OFFSET                                       0x60 /*!< Time Configure-9 for PHY Control */
#define USB_PHY_TIM_CFG10_OFFSET                                      0x64 /*!< Time Configure-10 for PHY Control */
#define USB_PHY_TIM_CFG11_OFFSET                                      0x68 /*!< Time Configure-11 for PHY Control */
#define USB_PHY_TIM_CFG12_OFFSET                                      0x6c /*!< Time Configure-12 for PHY Control */
#define USB_PHY_TIM_CFG13_OFFSET                                      0x70 /*!< Time Configure-13 for PHY Control */
#define USB_PHY_TIM_CFG14_OFFSET                                      0x74 /*!< Time Configure-14 for PHY Control */
#define USB_PHY_TIM_CFG15_OFFSET                                      0x78 /*!< Time Configure-15 for PHY Control */
#define USB_PHY_TIM_CFG16_OFFSET                                      0x7c /*!< Time Configure-16 for PHY Control */
#define USB_PHY_TIM_CFG17_OFFSET                                      0x80 /*!< Time Configure-17 for PHY Control */
#define USB_PHY_TIM_CFG18_OFFSET                                      0x84 /*!< Time Configure-18 for PHY Control */
#define USB_PHY_TIM_CFG19_OFFSET                                      0x88 /*!< Time Configure-19 for PHY Control */
#define USB_PHY_TIM_CFG20_OFFSET                                      0x8c /*!< Time Configure-20 for PHY Control */
#define USB_PHY_TIM_CFG21_OFFSET                                      0x90 /*!< Time Configure-21 for PHY Control */
#define USB_PHY_TIM_CFG22_OFFSET                                      0x94 /*!< Time Configure-22 for PHY Control */
#define USB_PHY_TIM_CFG23_OFFSET                                      0x98 /*!< Time Configure-23 for PHY Control */
#define USB_PHY_CTRL_OFFSET                                           0xa0 /*!< PHY Control */
#define USB_OTG_CTRL_OFFSET                                           0xa4 /*!< OTG Control */
#define USB_PHY_STATUS_OFFSET                                         0xa8 /*!< PHY Control status */
#define USB_PHY_CFG_OFFSET                                            0xac /*!< N/A */
#define USB_TEST_PACKET_INTVAL_OFFSET                                 0xb0 /*!< Test Packet Interval */
#define USB_HS_EOF_CFG_OFFSET                                         0xb4 /*!< HS EOF Configure */
#define USB_FS_EOF_CFG_OFFSET                                         0xb8 /*!< FS EOF Configure */
#define USB_LS_EOF_CFG_OFFSET                                         0xbc /*!< LS EOF Configure */
#define USB_XCLK_XRST_CFG_OFFSET                                      0xc0 /*!< XCLK XRST Configure */
#define USB_PHY_DEBUG_OFFSET                                          0xc4 /*!< PHY Debug Register */
#define USB_MFRAME_CYCLES_OFFSET                                      0xd0 /*!< Micro Frame Cycles */
#define USB_EP_ST_OFFSET                                              0xd4 /*!< EP IDLE State */
#define USB_EP0_FIFO_ENTRY_OFFSET                                     0x100 /*!< EP0 FIFO Entry */
#define USB_EP0_FIFO_SIZE_ADDR_OFFSET                                 0x104 /*!< EP0 FIFO Size and Address */
#define USB_EP0_COM_CFG_OFFSET                                        0x108 /*!< EP0 Common Configure Registers */
#define USB_EP0_HUB_CFG_OFFSET                                        0x10c /*!< EP0 Hub Configure Registers */
#define USB_EP0_CFG_OFFSET                                            0x110 /*!< EP0 Configure */
#define USB_EP0_RX_BYTES_OFFSET                                       0x120 /*!< EP0 Receive FIFO Byte Count */
#define USB_EP0_TX_BYTES_OFFSET                                       0x124 /*!< EP0 Transmit FIFO Byte Count */
#define USB_EP0_DETAIL_INT_ST_OFFSET                                  0x128 /*!< EP0 Detailed Interrupt Status */
#define USB_EP0_DETAIL_INT_EN_OFFSET                                  0x12c /*!< EP0 Detailed Interrupt Enable */
#define USB_EP1_FIFO_ENTRY_OFFSET                                     0x140 /*!< EP1 FIFO Entry */
#define USB_EP1_FIFO_SIZE_ADDR_OFFSET                                 0x144 /*!< EP1 FIFO Size and Address */
#define USB_EP1_COM_CFG_OFFSET                                        0x148 /*!< EP1 Common Configure Registers */
#define USB_EP1_HUB_CFG_OFFSET                                        0x14c /*!< EP1 Hub Configure Registers */
#define USB_EP1_CFG_OFFSET                                            0x150 /*!< EP1 Configure Registers */
#define USB_EP1_REQ_PKT_CNT_OFFSET                                    0x154 /*!< EP1 Request Packet Count */
#define USB_EP1_EPX_TRAN_OFFSET                                       0x158 /*!< EP1 Transaction Configure */
#define USB_EP1_RX_BYTES_OFFSET                                       0x160 /*!< EP1 Receive FIFO Byte Count */
#define USB_EP1_TX_BYTES_OFFSET                                       0x164 /*!< EP1 Transmit FIFO Byte Count */
#define USB_EP1_DETAIL_INT_ST_OFFSET                                  0x168 /*!< EP1 Detailed Interrupt Status */
#define USB_EP1_DETAIL_INT_EN_OFFSET                                  0x16c /*!< EP1 Detailed Interrupt Enable */
#define USB_EP2_FIFO_ENTRY_OFFSET                                     0x180 /*!< EP2 FIFO Entry */
#define USB_EP2_FIFO_SIZE_ADDR_OFFSET                                 0x184 /*!< EP2 FIFO Size and Address */
#define USB_EP2_COM_CFG_OFFSET                                        0x188 /*!< EP2 Common Configure Registers */
#define USB_EP2_HUB_CFG_OFFSET                                        0x18c /*!< EP2 Hub Configure Registers */
#define USB_EP2_CFG_OFFSET                                            0x190 /*!< EP2 Configure Registers */
#define USB_EP2_REQ_PKT_CNT_OFFSET                                    0x194 /*!< EP2 Request Packet Count */
#define USB_EP2_EPX_TRAN_OFFSET                                       0x198 /*!< EP2 Transaction Configure */
#define USB_EP2_RX_BYTES_OFFSET                                       0x1a0 /*!< EP2 Receive FIFO Byte Count */
#define USB_EP2_TX_BYTES_OFFSET                                       0x1a4 /*!< EP2 Transmit FIFO Byte Count */
#define USB_EP2_DETAIL_INT_ST_OFFSET                                  0x1a8 /*!< EP2 Detailed Interrupt Status */
#define USB_EP2_DETAIL_INT_EN_OFFSET                                  0x1ac /*!< EP2 Detailed Interrupt Enable */
#define USB_EP3_FIFO_ENTRY_OFFSET                                     0x1c0 /*!< EP3 FIFO Entry */
#define USB_EP3_FIFO_SIZE_ADDR_OFFSET                                 0x1c4 /*!< EP3 FIFO Size and Address */
#define USB_EP3_COM_CFG_OFFSET                                        0x1c8 /*!< EP3 Common Configure Registers */
#define USB_EP3_HUB_CFG_OFFSET                                        0x1cc /*!< EP3 Hub Configure Registers */
#define USB_EP3_CFG_OFFSET                                            0x1d0 /*!< EP3 Configure Registers */
#define USB_EP3_REQ_PKT_CNT_OFFSET                                    0x1d4 /*!< EP3 Request Packet Count */
#define USB_EP3_EPX_TRAN_OFFSET                                       0x1d8 /*!< EP3 Transaction Configure */
#define USB_EP3_RX_BYTES_OFFSET                                       0x1e0 /*!< EP3 Receive FIFO Byte Count */
#define USB_EP3_TX_BYTES_OFFSET                                       0x1e4 /*!< EP3 Transmit FIFO Byte Count */
#define USB_EP3_DETAIL_INT_ST_OFFSET                                  0x1e8 /*!< EP3 Detailed Interrupt Status */
#define USB_EP3_DETAIL_INT_EN_OFFSET                                  0x1ec /*!< EP3 Detailed Interrupt Enable */
#define USB_EP4_FIFO_ENTRY_OFFSET                                     0x200 /*!< EP4 FIFO Entry */
#define USB_EP4_FIFO_SIZE_ADDR_OFFSET                                 0x204 /*!< EP4 FIFO Size and Address */
#define USB_EP4_COM_CFG_OFFSET                                        0x208 /*!< EP4 Common Configure Registers */
#define USB_EP4_HUB_CFG_OFFSET                                        0x20c /*!< EP4 Hub Configure Registers */
#define USB_EP4_CFG_OFFSET                                            0x210 /*!< EP4 Configure Registers */
#define USB_EP4_REQ_PKT_CNT_OFFSET                                    0x214 /*!< EP4 Request Packet Count */
#define USB_EP4_EPX_TRAN_OFFSET                                       0x218 /*!< EP4 Transaction Configure */
#define USB_EP4_RX_BYTES_OFFSET                                       0x220 /*!< EP4 Receive FIFO Byte Count */
#define USB_EP4_TX_BYTES_OFFSET                                       0x224 /*!< EP4 Transmit FIFO Byte Count */
#define USB_EP4_DETAIL_INT_ST_OFFSET                                  0x228 /*!< EP4 Detailed Interrupt Status */
#define USB_EP4_DETAIL_INT_EN_OFFSET                                  0x22c /*!< EP4 Detailed Interrupt Enable */
#define USB_EP5_FIFO_ENTRY_OFFSET                                     0x240 /*!< EP5 FIFO Entry */
#define USB_EP5_FIFO_SIZE_ADDR_OFFSET                                 0x244 /*!< EP5 FIFO Size and Address */
#define USB_EP5_COM_CFG_OFFSET                                        0x248 /*!< EP5 Common Configure Registers */
#define USB_EP5_HUB_CFG_OFFSET                                        0x24c /*!< EP5 Hub Configure Registers */
#define USB_EP5_CFG_OFFSET                                            0x250 /*!< EP5 Configure Registers */
#define USB_EP5_REQ_PKT_CNT_OFFSET                                    0x254 /*!< EP5 Request Packet Count */
#define USB_EP5_EPX_TRAN_OFFSET                                       0x258 /*!< EP5 Transaction Configure */
#define USB_EP5_RX_BYTES_OFFSET                                       0x260 /*!< EP5 Receive FIFO Byte Count */
#define USB_EP5_TX_BYTES_OFFSET                                       0x264 /*!< EP5 Transmit FIFO Byte Count */
#define USB_EP5_DETAIL_INT_ST_OFFSET                                  0x268 /*!< EP5 Detailed Interrupt Status */
#define USB_EP5_DETAIL_INT_EN_OFFSET                                  0x26c /*!< EP5 Detailed Interrupt Enable */
#define USB_EP6_FIFO_ENTRY_OFFSET                                     0x280 /*!< EP6 FIFO Entry */
#define USB_EP6_FIFO_SIZE_ADDR_OFFSET                                 0x284 /*!< EP6 FIFO Size and Address */
#define USB_EP6_COM_CFG_OFFSET                                        0x288 /*!< EP6 Common Configure Registers */
#define USB_EP6_HUB_CFG_OFFSET                                        0x28c /*!< EP6 Hub Configure Registers */
#define USB_EP6_CFG_OFFSET                                            0x290 /*!< EP6 Configure Registers */
#define USB_EP6_REQ_PKT_CNT_OFFSET                                    0x294 /*!< EP6 Request Packet Count */
#define USB_EP6_EPX_TRAN_OFFSET                                       0x298 /*!< EP6 Transaction Configure */
#define USB_EP6_RX_BYTES_OFFSET                                       0x2a0 /*!< EP6 Receive FIFO Byte Count */
#define USB_EP6_TX_BYTES_OFFSET                                       0x2a4 /*!< EP6 Transmit FIFO Byte Count */
#define USB_EP6_DETAIL_INT_ST_OFFSET                                  0x2a8 /*!< EP6 Detailed Interrupt Status */
#define USB_EP6_DETAIL_INT_EN_OFFSET                                  0x2ac /*!< EP6 Detailed Interrupt Enable */
#define USB_IP_VERSION_OFFSET                                         0x4fc /*!< IP Version */
#define USB_IDMA_IDMA_CHNL0_CTRL_OFFSET                                    0x500 /*!< IDMA Channel 0 Configure  */
#define USB_IDMA_IDMA_CHNL0_START_ADDR_L_OFFSET                            0x504 /*!< IDMA Channel 0 Start Low Address */
#define USB_IDMA_IDMA_CHNL0_START_ADDR_H_OFFSET                            0x508 /*!< IDMA Channel 0 to Stream Engine high address */
#define USB_IDMA_DMA_CHNL0_COUNT_OFFSET                                    0x50c /*!< IDMA Channel 0 Count Configure */
#define USB_IDMA_DMA_CHNL0_INT_ST_OFFSET                                   0x510 /*!< IDMA Channel 0 Detailed Interrupt Status */
#define USB_IDMA_DMA_CHNL0_INT_EN_OFFSET                                   0x514 /*!< IDMA Channel 0 Interrupt Enable */
#define USB_IDMA_IDMA_CHNL1_CTRL_OFFSET                                    0x520 /*!< IDMA Channel 1 Configure  */
#define USB_IDMA_IDMA_CHNL1_START_ADDR_L_OFFSET                            0x524 /*!< IDMA Channel 1 Start Low Address */
#define USB_IDMA_IDMA_CHNL1_START_ADDR_H_OFFSET                            0x528 /*!< IDMA Channel 1 to Stream Engine high address */
#define USB_IDMA_DMA_CHNL1_COUNT_OFFSET                                    0x52c /*!< IDMA Channel 1 Count Configure */
#define USB_IDMA_DMA_CHNL1_INT_ST_OFFSET                                   0x530 /*!< IDMA Channel 1 Detailed Interrupt Status */
#define USB_IDMA_DMA_CHNL1_INT_EN_OFFSET                                   0x534 /*!< IDMA Channel 1 Interrupt Enable */
#define USB_IDMA_IDMA_CHNL2_CTRL_OFFSET                                    0x540 /*!< IDMA Channel 2 Configure  */
#define USB_IDMA_IDMA_CHNL2_START_ADDR_L_OFFSET                            0x544 /*!< IDMA Channel 2 Start Low Address */
#define USB_IDMA_IDMA_CHNL2_START_ADDR_H_OFFSET                            0x548 /*!< IDMA Channel 2 to Stream Engine high address */
#define USB_IDMA_DMA_CHNL2_COUNT_OFFSET                                    0x54c /*!< IDMA Channel 2 Count Configure */
#define USB_IDMA_DMA_CHNL2_INT_ST_OFFSET                                   0x550 /*!< IDMA Channel 2 Detailed Interrupt Status */
#define USB_IDMA_DMA_CHNL2_INT_EN_OFFSET                                   0x554 /*!< IDMA Channel 2 Interrupt Enable */
#define USB_IDMA_IDMA_CHNL3_CTRL_OFFSET                                    0x560 /*!< IDMA Channel 3 Configure  */
#define USB_IDMA_IDMA_CHNL3_START_ADDR_L_OFFSET                            0x564 /*!< IDMA Channel 3 Start Low Address */
#define USB_IDMA_IDMA_CHNL3_START_ADDR_H_OFFSET                            0x568 /*!< IDMA Channel 3 to Stream Engine high address */
#define USB_IDMA_DMA_CHNL3_COUNT_OFFSET                                    0x56c /*!< IDMA Channel 3 Count Configure */
#define USB_IDMA_DMA_CHNL3_INT_ST_OFFSET                                   0x570 /*!< IDMA Channel 3 Detailed Interrupt Status */
#define USB_IDMA_DMA_CHNL3_INT_EN_OFFSET                                   0x574 /*!< IDMA Channel 3 Interrupt Enable */
#define USB_IDMA_IDMA_CHNL4_CTRL_OFFSET                                    0x580 /*!< IDMA Channel 4 Configure  */
#define USB_IDMA_IDMA_CHNL4_START_ADDR_L_OFFSET                            0x584 /*!< IDMA Channel 4 Start Low Address */
#define USB_IDMA_IDMA_CHNL4_START_ADDR_H_OFFSET                            0x588 /*!< IDMA Channel 4 to Stream Engine high address */
#define USB_IDMA_DMA_CHNL4_COUNT_OFFSET                                    0x58c /*!< IDMA Channel 4 Count Configure */
#define USB_IDMA_DMA_CHNL4_INT_ST_OFFSET                                   0x590 /*!< IDMA Channel 4 Detailed Interrupt Status */
#define USB_IDMA_DMA_CHNL4_INT_EN_OFFSET                                   0x594 /*!< IDMA Channel 4 Interrupt Enable */
#define USB_IDMA_IDMA_CHNL5_CTRL_OFFSET                                    0x5a0 /*!< IDMA Channel 5 Configure  */
#define USB_IDMA_IDMA_CHNL5_START_ADDR_L_OFFSET                            0x5a4 /*!< IDMA Channel 5 Start Low Address */
#define USB_IDMA_IDMA_CHNL5_START_ADDR_H_OFFSET                            0x5a8 /*!< IDMA Channel 5 to Stream Engine high address */
#define USB_IDMA_DMA_CHNL5_COUNT_OFFSET                                    0x5ac /*!< IDMA Channel 5 Count Configure */
#define USB_IDMA_DMA_CHNL5_INT_ST_OFFSET                                   0x5b0 /*!< IDMA Channel 5 Detailed Interrupt Status */
#define USB_IDMA_DMA_CHNL5_INT_EN_OFFSET                                   0x5b4 /*!< IDMA Channel 5 Interrupt Enable */
#define USB_IDMA_DMA_TIMEOUT_OFFSET                                        0x700 /*!< IDMA Request Timeout Configure */
#define USB_IDMA_DMA_CHNL_INT_ST_OFFSET                                    0x704 /*!< IDMA Overall Channel Interrupt Status */

 /* ===== USB ID Register definition ===== */
#define USB_ID_CUST                         BITS(0,15)
#define USB_ID_DEV                          BITS(16,31)

 /* ===== USB GLB_CFG Register definition ===== */
#define USB_GLB_CFG_HOST_MODE                    BIT(0)                                      /*!< If set, the controller act as a host. Otherwise, it act as a peripheral. */
#define USB_GLB_CFG_HOST_MODE_OFS                0U                                          /*!< USB GLB CFG: HOST_MODE Bit Offset */
#define USB_GLB_CFG_HOST_MODE_VAL(regval)            (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB GLB CFG: HOST_MODE Bit Value */
#define USB_GLB_CFG_SOFT_RST                     BIT(1)                                      /*!< If set, soft reset the controller. This bit would be cleared automatically. */
#define USB_GLB_CFG_SOFT_RST_OFS                 1U                                          /*!< USB GLB CFG: SOFT_RST Bit Offset */
#define USB_GLB_CFG_SOFT_RST_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB GLB CFG: SOFT_RST Bit Value */
#define USB_GLB_CFG_RSVD_7_2                     BITS(2,7)
#define USB_GLB_CFG_FUNC_ADDR_MASK               BITS(8,14)                                   /*!< USB GLB CFG: FUNC_ADDR Bit Mask */
#define USB_GLB_CFG_FUNC_ADDR_OFS                8U                                          /*!< USB GLB CFG: FUNC_ADDR Bit Offset */
#define USB_GLB_CFG_FUNC_ADDR(regval)            (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< USB GLB CFG: FUNC_ADDR Bit Value */
#define USB_GLB_CFG_RSVD_15_15                   BIT(15)                                      /*!< Reserved */
#define USB_GLB_CFG_TX_EP_NUM                    BITS(16,19)
#define USB_GLB_CFG_RX_EP_NUM                    BITS(20,23)
#define USB_GLB_CFG_RSVD_24_31                   BITS(24,31)

 /* ===== USB EP_INT Register definition ===== */
#define USB_EP_INT_EP0                          BIT(0)                                      /*!< EP0 interrupt status. This bit would be cleared if EP0_DETAIL_INT_ST was cleared. */
#define USB_EP_INT_EP1_TX                       BIT(1)                                      /*!< EP1 TX interrupt status. This bit would be cleared if EP1_DETAIL_INT_ST was cleared.. */
#define USB_EP_INT_EP2_TX                       BIT(2)                                      /*!< EP2 TX interrupt status. This bit would be cleared if EP2_DETAIL_INT_ST was cleared.. */
#define USB_EP_INT_EP3_TX                       BIT(3)                                      /*!< EP3 TX interrupt status. This bit would be cleared if EP3_DETAIL_INT_ST was cleared.. */
#define USB_EP_INT_EP4_TX                       BIT(4)                                      /*!< EP4 TX interrupt status. This bit would be cleared if EP4_DETAIL_INT_ST was cleared.. */
#define USB_EP_INT_EP5_TX                       BIT(5)                                      /*!< EP5 TX interrupt status. This bit would be cleared if EP5_DETAIL_INT_ST was cleared.. */
#define USB_EP_INT_EP6_TX                       BIT(6)                                      /*!< EP6 TX interrupt status. This bit would be cleared if EP6_DETAIL_INT_ST was cleared.. */
#define USB_EP_INT_RSVD_7_15                    BITS(7,15)
#define USB_EP_INT_RSVD_16_16                   BIT(16)                                      /*!< Reserved */
#define USB_EP_INT_EP1_RX                       BIT(17)                                      /*!< EP1 RX interrupt status. This bit would be cleared if EP1_DETAIL_INT_ST was cleared.. */
#define USB_EP_INT_EP2_RX                       BIT(18)                                      /*!< EP2 RX interrupt status. This bit would be cleared if EP2_DETAIL_INT_ST was cleared.. */
#define USB_EP_INT_EP3_RX                       BIT(19)                                      /*!< EP3 RX interrupt status. This bit would be cleared if EP3_DETAIL_INT_ST was cleared.. */
#define USB_EP_INT_EP4_RX                       BIT(20)                                      /*!< EP4 RX interrupt status. This bit would be cleared if EP4_DETAIL_INT_ST was cleared.. */
#define USB_EP_INT_EP5_RX                       BIT(21)                                      /*!< EP5 RX interrupt status. This bit would be cleared if EP5_DETAIL_INT_ST was cleared.. */
#define USB_EP_INT_EP6_RX                       BIT(22)                                      /*!< EP6 RX interrupt status. This bit would be cleared if EP6_DETAIL_INT_ST was cleared.. */
#define USB_EP_INT_RSVD_23_31                   BITS(23,31)

 /* ===== USB EP_INT_EN Register definition ===== */
#define USB_EP_INT_EN_EP0                          BIT(0)                                      /*!< EP0 interrupt enable */
#define USB_EP_INT_EN_EP0_OFS                      0U                                          /*!< USB EP INT EN: EP0 Bit Offset */
#define USB_EP_INT_EN_EP0_VAL(regval)                  (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP INT EN: EP0 Bit Value */
#define USB_EP_INT_EN_EP1_TX                       BIT(1)                                      /*!< EP1 TX interrupt enable */
#define USB_EP_INT_EN_EP1_TX_OFS                   1U                                          /*!< USB EP INT EN: EP1_TX Bit Offset */
#define USB_EP_INT_EN_EP1_TX_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP INT EN: EP1_TX Bit Value */
#define USB_EP_INT_EN_EP2_TX                       BIT(2)                                      /*!< EP2 TX interrupt enable */
#define USB_EP_INT_EN_EP2_TX_OFS                   2U                                          /*!< USB EP INT EN: EP2_TX Bit Offset */
#define USB_EP_INT_EN_EP2_TX_VAL(regval)               (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB EP INT EN: EP2_TX Bit Value */
#define USB_EP_INT_EN_EP3_TX                       BIT(3)                                      /*!< EP3 TX interrupt enable */
#define USB_EP_INT_EN_EP3_TX_OFS                   3U                                          /*!< USB EP INT EN: EP3_TX Bit Offset */
#define USB_EP_INT_EN_EP3_TX_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP INT EN: EP3_TX Bit Value */
#define USB_EP_INT_EN_EP4_TX                       BIT(4)                                      /*!< EP4 TX interrupt enable */
#define USB_EP_INT_EN_EP4_TX_OFS                   4U                                          /*!< USB EP INT EN: EP4_TX Bit Offset */
#define USB_EP_INT_EN_EP4_TX_VAL(regval)               (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP INT EN: EP4_TX Bit Value */
#define USB_EP_INT_EN_EP5_TX                       BIT(5)                                      /*!< EP5 TX interrupt enable */
#define USB_EP_INT_EN_EP5_TX_OFS                   5U                                          /*!< USB EP INT EN: EP5_TX Bit Offset */
#define USB_EP_INT_EN_EP5_TX_VAL(regval)               (BIT(5) & ((uint32_t)(regval) << 5))        /*!< USB EP INT EN: EP5_TX Bit Value */
#define USB_EP_INT_EN_EP6_TX                       BIT(6)                                      /*!< EP6 TX interrupt enable */
#define USB_EP_INT_EN_EP6_TX_OFS                   6U                                          /*!< USB EP INT EN: EP6_TX Bit Offset */
#define USB_EP_INT_EN_EP6_TX_VAL(regval)               (BIT(6) & ((uint32_t)(regval) << 6))        /*!< USB EP INT EN: EP6_TX Bit Value */
#define USB_EP_INT_EN_RSVD_7_15                    BITS(7,15)
#define USB_EP_INT_EN_RSVD_16_16                   BIT(16)                                      /*!< Reserved */
#define USB_EP_INT_EN_EP1_RX                       BIT(17)                                      /*!< EP1 RX interrupt enable */
#define USB_EP_INT_EN_EP1_RX_OFS                   17U                                          /*!< USB EP INT EN: EP1_RX Bit Offset */
#define USB_EP_INT_EN_EP1_RX_VAL(regval)               (BIT(17) & ((uint32_t)(regval) << 17))        /*!< USB EP INT EN: EP1_RX Bit Value */
#define USB_EP_INT_EN_EP2_RX                       BIT(18)                                      /*!< EP2 RX interrupt enable */
#define USB_EP_INT_EN_EP2_RX_OFS                   18U                                          /*!< USB EP INT EN: EP2_RX Bit Offset */
#define USB_EP_INT_EN_EP2_RX_VAL(regval)               (BIT(18) & ((uint32_t)(regval) << 18))        /*!< USB EP INT EN: EP2_RX Bit Value */
#define USB_EP_INT_EN_EP3_RX                       BIT(19)                                      /*!< EP3 RX interrupt enable */
#define USB_EP_INT_EN_EP3_RX_OFS                   19U                                          /*!< USB EP INT EN: EP3_RX Bit Offset */
#define USB_EP_INT_EN_EP3_RX_VAL(regval)               (BIT(19) & ((uint32_t)(regval) << 19))        /*!< USB EP INT EN: EP3_RX Bit Value */
#define USB_EP_INT_EN_EP4_RX                       BIT(20)                                      /*!< EP4 RX interrupt enable */
#define USB_EP_INT_EN_EP4_RX_OFS                   20U                                          /*!< USB EP INT EN: EP4_RX Bit Offset */
#define USB_EP_INT_EN_EP4_RX_VAL(regval)               (BIT(20) & ((uint32_t)(regval) << 20))        /*!< USB EP INT EN: EP4_RX Bit Value */
#define USB_EP_INT_EN_EP5_RX                       BIT(21)                                      /*!< EP5 RX interrupt enable */
#define USB_EP_INT_EN_EP5_RX_OFS                   21U                                          /*!< USB EP INT EN: EP5_RX Bit Offset */
#define USB_EP_INT_EN_EP5_RX_VAL(regval)               (BIT(21) & ((uint32_t)(regval) << 21))        /*!< USB EP INT EN: EP5_RX Bit Value */
#define USB_EP_INT_EN_EP6_RX                       BIT(22)                                      /*!< EP6 RX interrupt enable */
#define USB_EP_INT_EN_EP6_RX_OFS                   22U                                          /*!< USB EP INT EN: EP6_RX Bit Offset */
#define USB_EP_INT_EN_EP6_RX_VAL(regval)               (BIT(22) & ((uint32_t)(regval) << 22))        /*!< USB EP INT EN: EP6_RX Bit Value */
#define USB_EP_INT_EN_RSVD_23_31                   BITS(23,31)

 /* ===== USB GLB_INT Register definition ===== */
#define USB_GLB_INT_SUSPEND                      BIT(0)                                      /*!< Set when Suspend signaling is detected on the bus. Only valid in peripheral mode. */
#define USB_GLB_INT_SUSPEND_OFS                  0U                                          /*!< USB GLB INT: SUSPEND Bit Offset */
#define USB_GLB_INT_SUSPEND_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB GLB INT: SUSPEND Bit Value */
#define USB_GLB_INT_RESUME                       BIT(1)                                      /*!< Set when Resume signaling is detected on the bus */
#define USB_GLB_INT_RESUME_OFS                   1U                                          /*!< USB GLB INT: RESUME Bit Offset */
#define USB_GLB_INT_RESUME_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB GLB INT: RESUME Bit Value */
#define USB_GLB_INT_RESET                        BIT(2)                                      /*!< Set when Reset signaling is detected on the bus. Only valid in peripheral mode. */
#define USB_GLB_INT_RESET_OFS                    2U                                          /*!< USB GLB INT: RESET Bit Offset */
#define USB_GLB_INT_RESET_VAL(regval)                (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB GLB INT: RESET Bit Value */
#define USB_GLB_INT_BABBLE                       BIT(3)                                      /*!< Set when babble is detected. Only valid in host mode. */
#define USB_GLB_INT_BABBLE_OFS                   3U                                          /*!< USB GLB INT: BABBLE Bit Offset */
#define USB_GLB_INT_BABBLE_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB GLB INT: BABBLE Bit Value */
#define USB_GLB_INT_SOF                          BIT(4)                                      /*!< Set when a new frame starts. Only valid in peripheral mode. */
#define USB_GLB_INT_SOF_OFS                      4U                                          /*!< USB GLB INT: SOF Bit Offset */
#define USB_GLB_INT_SOF_VAL(regval)                  (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB GLB INT: SOF Bit Value */
#define USB_GLB_INT_CONN                         BIT(5)                                      /*!< Set when detect a device connected. Only valid in Host mode. */
#define USB_GLB_INT_CONN_OFS                     5U                                          /*!< USB GLB INT: CONN Bit Offset */
#define USB_GLB_INT_CONN_VAL(regval)                 (BIT(5) & ((uint32_t)(regval) << 5))        /*!< USB GLB INT: CONN Bit Value */
#define USB_GLB_INT_DISCONN                      BIT(6)                                      /*!< In host mode, set when detect a device disconnect. In peripheral mode, set when a session end. */
#define USB_GLB_INT_DISCONN_OFS                  6U                                          /*!< USB GLB INT: DISCONN Bit Offset */
#define USB_GLB_INT_DISCONN_VAL(regval)              (BIT(6) & ((uint32_t)(regval) << 6))        /*!< USB GLB INT: DISCONN Bit Value */
#define USB_GLB_INT_VBUS_ERR                     BIT(7)                                      /*!< Set when VBUS drop below the VBUS Valid threshold during a session. */
#define USB_GLB_INT_VBUS_ERR_OFS                 7U                                          /*!< USB GLB INT: VBUS_ERR Bit Offset */
#define USB_GLB_INT_VBUS_ERR_VAL(regval)             (BIT(7) & ((uint32_t)(regval) << 7))        /*!< USB GLB INT: VBUS_ERR Bit Value */
#define USB_GLB_INT_SRP_DET                      BIT(8)                                      /*!< Set when session request signal is detected. Only used by a A device. It will be cleared by CPU read. */
#define USB_GLB_INT_SRP_DET_OFS                  8U                                          /*!< USB GLB INT: SRP_DET Bit Offset */
#define USB_GLB_INT_SRP_DET_VAL(regval)              (BIT(8) & ((uint32_t)(regval) << 8))        /*!< USB GLB INT: SRP_DET Bit Value */
#define USB_GLB_INT_ERR_DET                      BIT(9)                                      /*!< Set when error detect in packet decoder module. */
#define USB_GLB_INT_ERR_DET_OFS                  9U                                          /*!< USB GLB INT: ERR_DET Bit Offset */
#define USB_GLB_INT_ERR_DET_VAL(regval)              (BIT(9) & ((uint32_t)(regval) << 9))        /*!< USB GLB INT: ERR_DET Bit Value */
#define USB_GLB_INT_RSVD_10_31                   BITS(10,31)

 /* ===== USB GLB_INT_EN Register definition ===== */
#define USB_GLB_INT_EN_SUSPEND                      BIT(0)                                      /*!< Suspend interrupt enable. */
#define USB_GLB_INT_EN_SUSPEND_OFS                  0U                                          /*!< USB GLB INT EN: SUSPEND Bit Offset */
#define USB_GLB_INT_EN_SUSPEND_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB GLB INT EN: SUSPEND Bit Value */
#define USB_GLB_INT_EN_RESUME                       BIT(1)                                      /*!< Resume interrupt enable. */
#define USB_GLB_INT_EN_RESUME_OFS                   1U                                          /*!< USB GLB INT EN: RESUME Bit Offset */
#define USB_GLB_INT_EN_RESUME_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB GLB INT EN: RESUME Bit Value */
#define USB_GLB_INT_EN_RESET                        BIT(2)                                      /*!< Reset interrupt enable. */
#define USB_GLB_INT_EN_RESET_OFS                    2U                                          /*!< USB GLB INT EN: RESET Bit Offset */
#define USB_GLB_INT_EN_RESET_VAL(regval)                (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB GLB INT EN: RESET Bit Value */
#define USB_GLB_INT_EN_BABBLE                       BIT(3)                                      /*!< Babble interrupt enable. */
#define USB_GLB_INT_EN_BABBLE_OFS                   3U                                          /*!< USB GLB INT EN: BABBLE Bit Offset */
#define USB_GLB_INT_EN_BABBLE_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB GLB INT EN: BABBLE Bit Value */
#define USB_GLB_INT_EN_SOF                          BIT(4)                                      /*!< SOF interrupt enable. */
#define USB_GLB_INT_EN_SOF_OFS                      4U                                          /*!< USB GLB INT EN: SOF Bit Offset */
#define USB_GLB_INT_EN_SOF_VAL(regval)                  (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB GLB INT EN: SOF Bit Value */
#define USB_GLB_INT_EN_CONN                         BIT(5)                                      /*!< Connection Interrupt Enable */
#define USB_GLB_INT_EN_CONN_OFS                     5U                                          /*!< USB GLB INT EN: CONN Bit Offset */
#define USB_GLB_INT_EN_CONN_VAL(regval)                 (BIT(5) & ((uint32_t)(regval) << 5))        /*!< USB GLB INT EN: CONN Bit Value */
#define USB_GLB_INT_EN_DISCONN                      BIT(6)                                      /*!< Disconnection interrupt enable. */
#define USB_GLB_INT_EN_DISCONN_OFS                  6U                                          /*!< USB GLB INT EN: DISCONN Bit Offset */
#define USB_GLB_INT_EN_DISCONN_VAL(regval)              (BIT(6) & ((uint32_t)(regval) << 6))        /*!< USB GLB INT EN: DISCONN Bit Value */
#define USB_GLB_INT_EN_VBUS_ERR                     BIT(7)                                      /*!< VBUS error interrupt enable. */
#define USB_GLB_INT_EN_VBUS_ERR_OFS                 7U                                          /*!< USB GLB INT EN: VBUS_ERR Bit Offset */
#define USB_GLB_INT_EN_VBUS_ERR_VAL(regval)             (BIT(7) & ((uint32_t)(regval) << 7))        /*!< USB GLB INT EN: VBUS_ERR Bit Value */
#define USB_GLB_INT_EN_SRP_DET                      BIT(8)                                      /*!< SRP detect interrupt enable. */
#define USB_GLB_INT_EN_SRP_DET_OFS                  8U                                          /*!< USB GLB INT EN: SRP_DET Bit Offset */
#define USB_GLB_INT_EN_SRP_DET_VAL(regval)              (BIT(8) & ((uint32_t)(regval) << 8))        /*!< USB GLB INT EN: SRP_DET Bit Value */
#define USB_GLB_INT_EN_ERR_DET                      BIT(9)                                      /*!< Error detect interrupt enable. */
#define USB_GLB_INT_EN_ERR_DET_OFS                  9U                                          /*!< USB GLB INT EN: ERR_DET Bit Offset */
#define USB_GLB_INT_EN_ERR_DET_VAL(regval)              (BIT(9) & ((uint32_t)(regval) << 9))        /*!< USB GLB INT EN: ERR_DET Bit Value */
#define USB_GLB_INT_EN_RSVD_10_31                   BITS(10,31)

 /* ===== USB FRAME_NUM Register definition ===== */
#define USB_FRAME_NUM_NO                           BITS(0,10)
#define USB_FRAME_NUM_RSVD_11_31                   BITS(11,31)

 /* ===== USB TEST_MODE Register definition ===== */
#define USB_TEST_MODE_TEST_SE0_NAK                 BIT(0)                                      /*!< The CPU sets this bit to enter the test_se0_nak test mode in USB 2.0 spec 7.1.20, in this mode controller remains in high speed mode but responds to any valid IN token with a Nak. */
#define USB_TEST_MODE_TEST_SE0_NAK_OFS             0U                                          /*!< USB TEST MODE: TEST_SE0_NAK Bit Offset */
#define USB_TEST_MODE_TEST_SE0_NAK_VAL(regval)         (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB TEST MODE: TEST_SE0_NAK Bit Value */
#define USB_TEST_MODE_TEST_J                       BIT(1)                                      /*!< The CPU sets this bit to enter the test_j test mode in USB 2.0 spec 7.1.20. in this mode the controller transmit a continue J on the bus. */
#define USB_TEST_MODE_TEST_J_OFS                   1U                                          /*!< USB TEST MODE: TEST_J Bit Offset */
#define USB_TEST_MODE_TEST_J_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB TEST MODE: TEST_J Bit Value */
#define USB_TEST_MODE_TEST_K                       BIT(2)                                      /*!< The CPU sets this bit to enter the test_k test mode in USB 2.0 spec 7.1.20. in this mode the controller transmit a continue K on the bus. */
#define USB_TEST_MODE_TEST_K_OFS                   2U                                          /*!< USB TEST MODE: TEST_K Bit Offset */
#define USB_TEST_MODE_TEST_K_VAL(regval)               (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB TEST MODE: TEST_K Bit Value */
#define USB_TEST_MODE_TEST_PACKET                  BIT(3)                                      /*!< The CPU sets this bit to enter the test_packet mode in USB 2.0 spec 7.1.20. in this mode the controller repetitively trans on the bus a 53-bytes test packet, which is defined in the USB 2.0 spec 7.1.20; */
#define USB_TEST_MODE_TEST_PACKET_OFS              3U                                          /*!< USB TEST MODE: TEST_PACKET Bit Offset */
#define USB_TEST_MODE_TEST_PACKET_VAL(regval)          (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB TEST MODE: TEST_PACKET Bit Value */
#define USB_TEST_MODE_FORCE_HS                     BIT(4)                                      /*!< The CPU sets this bit either in conjunction with bit 6 below or to force the controller into high speed mode when it receives a USB reset. */
#define USB_TEST_MODE_FORCE_HS_OFS                 4U                                          /*!< USB TEST MODE: FORCE_HS Bit Offset */
#define USB_TEST_MODE_FORCE_HS_VAL(regval)             (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB TEST MODE: FORCE_HS Bit Value */
#define USB_TEST_MODE_FORCE_FS                     BIT(5)                                      /*!< The CPU sets this bit either in conjunction with bit 6 below or to force the controller into full speed mode when it receives a USB reset. */
#define USB_TEST_MODE_FORCE_FS_OFS                 5U                                          /*!< USB TEST MODE: FORCE_FS Bit Offset */
#define USB_TEST_MODE_FORCE_FS_VAL(regval)             (BIT(5) & ((uint32_t)(regval) << 5))        /*!< USB TEST MODE: FORCE_FS Bit Value */
#define USB_TEST_MODE_FORCE_HOST                   BIT(6)                                      /*!< The CPU sets this bit to instruct the core to enter host mode when the session bit is set, regardless of if there is a peripheral connected or not. The core will remain in host mode until the session bit is cleared. The operating speed is determined from the force HS and force FS bits above. {Force_HS,  Force_FS} - 2'b11: ndef: undefined - 2'b10: high: host high speed - 2'b01: full: host full speed - 2'b00: low: host low speed */
#define USB_TEST_MODE_FORCE_HOST_OFS               6U                                          /*!< USB TEST MODE: FORCE_HOST Bit Offset */
#define USB_TEST_MODE_FORCE_HOST_VAL(regval)           (BIT(6) & ((uint32_t)(regval) << 6))        /*!< USB TEST MODE: FORCE_HOST Bit Value */
#define USB_TEST_MODE_FORCE_HOST_NDEF                   USB_TEST_MODE_FORCE_HOST(3)                                             /*!< NDEF */
#define USB_TEST_MODE_FORCE_HOST_HIGH                   USB_TEST_MODE_FORCE_HOST(2)                                             /*!< HIGH */
#define USB_TEST_MODE_FORCE_HOST_FULL                   BIT(6)                                                   /*!< FULL */
#define USB_TEST_MODE_FORCE_HOST_LOW                    0x0UL                                           /*!< LOW */

/**
  * \brief Check the USB test_mode force_host bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid force_host bit.
  * \retval 1 This is a valid force_host bit.
  */
#define IS_USB_TEST_MODE_FORCE_HOST(regval)             (\
                                       ((regval) == USB_TEST_MODE_FORCE_HOST_NDEF                ) || \
                                       ((regval) == USB_TEST_MODE_FORCE_HOST_HIGH                ) || \
                                       ((regval) == USB_TEST_MODE_FORCE_HOST_FULL                ) || \
                                       ((regval) == USB_TEST_MODE_FORCE_HOST_LOW                 )  \
                                                 )

#define USB_TEST_MODE_RSVD_7_7                     BIT(7)                                      /*!< Reserved */
#define USB_TEST_MODE_TEST_EN                      BIT(8)                                      /*!< The bit used to test mode which will accelerate simulation of UTMI control FSM. This bit only used for debug. */
#define USB_TEST_MODE_TEST_EN_OFS                  8U                                          /*!< USB TEST MODE: TEST_EN Bit Offset */
#define USB_TEST_MODE_TEST_EN_VAL(regval)              (BIT(8) & ((uint32_t)(regval) << 8))        /*!< USB TEST MODE: TEST_EN Bit Value */
#define USB_TEST_MODE_RSVD_9_31                    BITS(9,31)

 /* ===== USB CMD_SENT_INTV Register definition ===== */
#define USB_CMD_SENT_INTV__MASK                        BITS(0,14)                                   /*!< USB CMD SENT INTV:  Bit Mask */
#define USB_CMD_SENT_INTV__OFS                         0U                                          /*!< USB CMD SENT INTV:  Bit Offset */
#define USB_CMD_SENT_INTV_(regval)                     (BITS(0,14) & ((uint32_t)(regval) << 0))        /*!< USB CMD SENT INTV:  Bit Value */
#define USB_CMD_SENT_INTV_RSVD_15_31                   BITS(15,31)

 /* ===== USB TRANS_INTV Register definition ===== */
#define USB_TRANS_INTV_DIFF_DIR_MASK                BITS(0,14)                                   /*!< USB TRANS INTV: DIFF_DIR Bit Mask */
#define USB_TRANS_INTV_DIFF_DIR_OFS                 0U                                          /*!< USB TRANS INTV: DIFF_DIR Bit Offset */
#define USB_TRANS_INTV_DIFF_DIR(regval)             (BITS(0,14) & ((uint32_t)(regval) << 0))        /*!< USB TRANS INTV: DIFF_DIR Bit Value */
#define USB_TRANS_INTV_RSVD_15_15                   BIT(15)                                      /*!< Reserved */
#define USB_TRANS_INTV_SAME_DIR_MASK                BITS(16,30)                                   /*!< USB TRANS INTV: SAME_DIR Bit Mask */
#define USB_TRANS_INTV_SAME_DIR_OFS                 16U                                          /*!< USB TRANS INTV: SAME_DIR Bit Offset */
#define USB_TRANS_INTV_SAME_DIR(regval)             (BITS(16,30) & ((uint32_t)(regval) << 16))        /*!< USB TRANS INTV: SAME_DIR Bit Value */
#define USB_TRANS_INTV_RSVD_31_31                   BIT(31)                                      /*!< Reserved */

 /* ===== USB ISO_INTV Register definition ===== */
#define USB_ISO_INTV_NEXT_ISO_MASK                BITS(0,14)                                   /*!< USB ISO INTV: NEXT_ISO Bit Mask */
#define USB_ISO_INTV_NEXT_ISO_OFS                 0U                                          /*!< USB ISO INTV: NEXT_ISO Bit Offset */
#define USB_ISO_INTV_NEXT_ISO(regval)             (BITS(0,14) & ((uint32_t)(regval) << 0))        /*!< USB ISO INTV: NEXT_ISO Bit Value */
#define USB_ISO_INTV_RSVD_15_15                   BIT(15)                                      /*!< Reserved */
#define USB_ISO_INTV_TX_ISO_MASK                  BITS(16,30)                                   /*!< USB ISO INTV: TX_ISO Bit Mask */
#define USB_ISO_INTV_TX_ISO_OFS                   16U                                          /*!< USB ISO INTV: TX_ISO Bit Offset */
#define USB_ISO_INTV_TX_ISO(regval)               (BITS(16,30) & ((uint32_t)(regval) << 16))        /*!< USB ISO INTV: TX_ISO Bit Value */
#define USB_ISO_INTV_RSVD_31_31                   BIT(31)                                      /*!< Reserved */

 /* ===== USB BULK_SS2NEXT_INTV Register definition ===== */
#define USB_BULK_SS2NEXT_INTV_BULK_SS2CS_INTVAL_MASK       BITS(0,14)                                   /*!< USB BULK SS2NEXT INTV: BULK_SS2CS_INTVAL Bit Mask */
#define USB_BULK_SS2NEXT_INTV_BULK_SS2CS_INTVAL_OFS        0U                                          /*!< USB BULK SS2NEXT INTV: BULK_SS2CS_INTVAL Bit Offset */
#define USB_BULK_SS2NEXT_INTV_BULK_SS2CS_INTVAL(regval)    (BITS(0,14) & ((uint32_t)(regval) << 0))        /*!< USB BULK SS2NEXT INTV: BULK_SS2CS_INTVAL Bit Value */
#define USB_BULK_SS2NEXT_INTV_RSVD_15_15                   BIT(15)                                      /*!< Reserved */
#define USB_BULK_SS2NEXT_INTV_SS2SS_MASK                   BITS(16,30)                                   /*!< USB BULK SS2NEXT INTV: SS2SS Bit Mask */
#define USB_BULK_SS2NEXT_INTV_SS2SS_OFS                    16U                                          /*!< USB BULK SS2NEXT INTV: SS2SS Bit Offset */
#define USB_BULK_SS2NEXT_INTV_SS2SS(regval)                (BITS(16,30) & ((uint32_t)(regval) << 16))        /*!< USB BULK SS2NEXT INTV: SS2SS Bit Value */
#define USB_BULK_SS2NEXT_INTV_RSVD_31_31                   BIT(31)                                      /*!< Reserved */

 /* ===== USB BULK_CS2NEXT_INTV Register definition ===== */
#define USB_BULK_CS2NEXT_INTV_BULK_CS2CS_INTVAL_MASK       BITS(0,14)                                   /*!< USB BULK CS2NEXT INTV: BULK_CS2CS_INTVAL Bit Mask */
#define USB_BULK_CS2NEXT_INTV_BULK_CS2CS_INTVAL_OFS        0U                                          /*!< USB BULK CS2NEXT INTV: BULK_CS2CS_INTVAL Bit Offset */
#define USB_BULK_CS2NEXT_INTV_BULK_CS2CS_INTVAL(regval)    (BITS(0,14) & ((uint32_t)(regval) << 0))        /*!< USB BULK CS2NEXT INTV: BULK_CS2CS_INTVAL Bit Value */
#define USB_BULK_CS2NEXT_INTV_RSVD_15_15                   BIT(15)                                      /*!< Reserved */
#define USB_BULK_CS2NEXT_INTV_BULK_CS2SS_INTVAL_MASK       BITS(16,30)                                   /*!< USB BULK CS2NEXT INTV: BULK_CS2SS_INTVAL Bit Mask */
#define USB_BULK_CS2NEXT_INTV_BULK_CS2SS_INTVAL_OFS        16U                                          /*!< USB BULK CS2NEXT INTV: BULK_CS2SS_INTVAL Bit Offset */
#define USB_BULK_CS2NEXT_INTV_BULK_CS2SS_INTVAL(regval)    (BITS(16,30) & ((uint32_t)(regval) << 16))        /*!< USB BULK CS2NEXT INTV: BULK_CS2SS_INTVAL Bit Value */
#define USB_BULK_CS2NEXT_INTV_RSVD_31_31                   BIT(31)                                      /*!< Reserved */

 /* ===== USB BULK_CS2IMM_INTV Register definition ===== */
#define USB_BULK_CS2IMM_INTV_PER_CS2CSIMM_INTVAL_MASK     BITS(0,14)                                   /*!< USB BULK CS2IMM INTV: PER_CS2CSIMM_INTVAL Bit Mask */
#define USB_BULK_CS2IMM_INTV_PER_CS2CSIMM_INTVAL_OFS      0U                                          /*!< USB BULK CS2IMM INTV: PER_CS2CSIMM_INTVAL Bit Offset */
#define USB_BULK_CS2IMM_INTV_PER_CS2CSIMM_INTVAL(regval)  (BITS(0,14) & ((uint32_t)(regval) << 0))        /*!< USB BULK CS2IMM INTV: PER_CS2CSIMM_INTVAL Bit Value */
#define USB_BULK_CS2IMM_INTV_RSVD_15_15                   BIT(15)                                      /*!< Reserved */
#define USB_BULK_CS2IMM_INTV_BULK_CS2CSIMM_INTVAL_MASK    BITS(16,30)                                   /*!< USB BULK CS2IMM INTV: BULK_CS2CSIMM_INTVAL Bit Mask */
#define USB_BULK_CS2IMM_INTV_BULK_CS2CSIMM_INTVAL_OFS     16U                                          /*!< USB BULK CS2IMM INTV: BULK_CS2CSIMM_INTVAL Bit Offset */
#define USB_BULK_CS2IMM_INTV_BULK_CS2CSIMM_INTVAL(regval) (BITS(16,30) & ((uint32_t)(regval) << 16))        /*!< USB BULK CS2IMM INTV: BULK_CS2CSIMM_INTVAL Bit Value */
#define USB_BULK_CS2IMM_INTV_RSVD_31_31                   BIT(31)                                      /*!< Reserved */

 /* ===== USB INT_INTV Register definition ===== */
#define USB_INT_INTV_NEXT_ISO_MASK                BITS(0,14)                                   /*!< USB INT INTV: NEXT_ISO Bit Mask */
#define USB_INT_INTV_NEXT_ISO_OFS                 0U                                          /*!< USB INT INTV: NEXT_ISO Bit Offset */
#define USB_INT_INTV_NEXT_ISO(regval)             (BITS(0,14) & ((uint32_t)(regval) << 0))        /*!< USB INT INTV: NEXT_ISO Bit Value */
#define USB_INT_INTV_RSVD_15_15                   BIT(15)                                      /*!< Reserved */
#define USB_INT_INTV_SPLIT_CS2IDLE_INTVAL_MASK    BITS(16,30)                                   /*!< USB INT INTV: SPLIT_CS2IDLE_INTVAL Bit Mask */
#define USB_INT_INTV_SPLIT_CS2IDLE_INTVAL_OFS     16U                                          /*!< USB INT INTV: SPLIT_CS2IDLE_INTVAL Bit Offset */
#define USB_INT_INTV_SPLIT_CS2IDLE_INTVAL(regval) (BITS(16,30) & ((uint32_t)(regval) << 16))        /*!< USB INT INTV: SPLIT_CS2IDLE_INTVAL Bit Value */
#define USB_INT_INTV_RSVD_31_31                   BIT(31)                                      /*!< Reserved */

 /* ===== USB PHY_TIM_CFG1 Register definition ===== */
#define USB_PHY_TIM_CFG1_T_AVRISE_MASK                BITS(0,23)                                   /*!< USB PHY TIM CFG1: T_AVRISE Bit Mask */
#define USB_PHY_TIM_CFG1_T_AVRISE_OFS                 0U                                          /*!< USB PHY TIM CFG1: T_AVRISE Bit Offset */
#define USB_PHY_TIM_CFG1_T_AVRISE(regval)             (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG1: T_AVRISE Bit Value */
#define USB_PHY_TIM_CFG1_RSVD_24_31                   BITS(24,31)

 /* ===== USB PHY_TIM_CFG2 Register definition ===== */
#define USB_PHY_TIM_CFG2_T_ACON_MASK                  BITS(0,23)                                   /*!< USB PHY TIM CFG2: T_ACON Bit Mask */
#define USB_PHY_TIM_CFG2_T_ACON_OFS                   0U                                          /*!< USB PHY TIM CFG2: T_ACON Bit Offset */
#define USB_PHY_TIM_CFG2_T_ACON(regval)               (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG2: T_ACON Bit Value */
#define USB_PHY_TIM_CFG2_RSVD_24_31                   BITS(24,31)

 /* ===== USB PHY_TIM_CFG3 Register definition ===== */
#define USB_PHY_TIM_CFG3_T_FSTO_MASK                  BITS(0,19)                                   /*!< USB PHY TIM CFG3: T_FSTO Bit Mask */
#define USB_PHY_TIM_CFG3_T_FSTO_OFS                   0U                                          /*!< USB PHY TIM CFG3: T_FSTO Bit Offset */
#define USB_PHY_TIM_CFG3_T_FSTO(regval)               (BITS(0,19) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG3: T_FSTO Bit Value */
#define USB_PHY_TIM_CFG3_RSVD_20_31                   BITS(20,31)

 /* ===== USB PHY_TIM_CFG4 Register definition ===== */
#define USB_PHY_TIM_CFG4_T_ADEVTO_MASK                BITS(0,19)                                   /*!< USB PHY TIM CFG4: T_ADEVTO Bit Mask */
#define USB_PHY_TIM_CFG4_T_ADEVTO_OFS                 0U                                          /*!< USB PHY TIM CFG4: T_ADEVTO Bit Offset */
#define USB_PHY_TIM_CFG4_T_ADEVTO(regval)             (BITS(0,19) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG4: T_ADEVTO Bit Value */
#define USB_PHY_TIM_CFG4_RSVD_20_31                   BITS(20,31)

 /* ===== USB PHY_TIM_CFG5 Register definition ===== */
#define USB_PHY_TIM_CFG5_T_UCH_MASK                   BITS(0,19)                                   /*!< USB PHY TIM CFG5: T_UCH Bit Mask */
#define USB_PHY_TIM_CFG5_T_UCH_OFS                    0U                                          /*!< USB PHY TIM CFG5: T_UCH Bit Offset */
#define USB_PHY_TIM_CFG5_T_UCH(regval)                (BITS(0,19) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG5: T_UCH Bit Value */
#define USB_PHY_TIM_CFG5_RSVD_20_31                   BITS(20,31)

 /* ===== USB PHY_TIM_CFG6 Register definition ===== */
#define USB_PHY_TIM_CFG6_T_WTREV_MASK                 BITS(0,19)                                   /*!< USB PHY TIM CFG6: T_WTREV Bit Mask */
#define USB_PHY_TIM_CFG6_T_WTREV_OFS                  0U                                          /*!< USB PHY TIM CFG6: T_WTREV Bit Offset */
#define USB_PHY_TIM_CFG6_T_WTREV(regval)              (BITS(0,19) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG6: T_WTREV Bit Value */
#define USB_PHY_TIM_CFG6_RSVD_20_31                   BITS(20,31)

 /* ===== USB PHY_TIM_CFG7 Register definition ===== */
#define USB_PHY_TIM_CFG7_T_BWHNP_MASK                 BITS(0,19)                                   /*!< USB PHY TIM CFG7: T_BWHNP Bit Mask */
#define USB_PHY_TIM_CFG7_T_BWHNP_OFS                  0U                                          /*!< USB PHY TIM CFG7: T_BWHNP Bit Offset */
#define USB_PHY_TIM_CFG7_T_BWHNP(regval)              (BITS(0,19) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG7: T_BWHNP Bit Value */
#define USB_PHY_TIM_CFG7_RSVD_20_31                   BITS(20,31)

 /* ===== USB PHY_TIM_CFG8 Register definition ===== */
#define USB_PHY_TIM_CFG8_T_DPLENT_MASK                BITS(0,19)                                   /*!< USB PHY TIM CFG8: T_DPLENT Bit Mask */
#define USB_PHY_TIM_CFG8_T_DPLENT_OFS                 0U                                          /*!< USB PHY TIM CFG8: T_DPLENT Bit Offset */
#define USB_PHY_TIM_CFG8_T_DPLENT(regval)             (BITS(0,19) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG8: T_DPLENT Bit Value */
#define USB_PHY_TIM_CFG8_RSVD_20_31                   BITS(20,31)

 /* ===== USB PHY_TIM_CFG9 Register definition ===== */
#define USB_PHY_TIM_CFG9_T_DPLEN_MASK                 BITS(0,19)                                   /*!< USB PHY TIM CFG9: T_DPLEN Bit Mask */
#define USB_PHY_TIM_CFG9_T_DPLEN_OFS                  0U                                          /*!< USB PHY TIM CFG9: T_DPLEN Bit Offset */
#define USB_PHY_TIM_CFG9_T_DPLEN(regval)              (BITS(0,19) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG9: T_DPLEN Bit Value */
#define USB_PHY_TIM_CFG9_RSVD_20_31                   BITS(20,31)

 /* ===== USB PHY_TIM_CFG10 Register definition ===== */
#define USB_PHY_TIM_CFG10_T_VPLENT_MASK                BITS(0,19)                                   /*!< USB PHY TIM CFG10: T_VPLENT Bit Mask */
#define USB_PHY_TIM_CFG10_T_VPLENT_OFS                 0U                                          /*!< USB PHY TIM CFG10: T_VPLENT Bit Offset */
#define USB_PHY_TIM_CFG10_T_VPLENT(regval)             (BITS(0,19) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG10: T_VPLENT Bit Value */
#define USB_PHY_TIM_CFG10_RSVD_20_31                   BITS(20,31)

 /* ===== USB PHY_TIM_CFG11 Register definition ===== */
#define USB_PHY_TIM_CFG11_T_HNPDIS_MASK                BITS(0,19)                                   /*!< USB PHY TIM CFG11: T_HNPDIS Bit Mask */
#define USB_PHY_TIM_CFG11_T_HNPDIS_OFS                 0U                                          /*!< USB PHY TIM CFG11: T_HNPDIS Bit Offset */
#define USB_PHY_TIM_CFG11_T_HNPDIS(regval)             (BITS(0,19) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG11: T_HNPDIS Bit Value */
#define USB_PHY_TIM_CFG11_RSVD_20_31                   BITS(20,31)

 /* ===== USB PHY_TIM_CFG12 Register definition ===== */
#define USB_PHY_TIM_CFG12_T_WTHHS_MASK                 BITS(0,19)                                   /*!< USB PHY TIM CFG12: T_WTHHS Bit Mask */
#define USB_PHY_TIM_CFG12_T_WTHHS_OFS                  0U                                          /*!< USB PHY TIM CFG12: T_WTHHS Bit Offset */
#define USB_PHY_TIM_CFG12_T_WTHHS(regval)              (BITS(0,19) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG12: T_WTHHS Bit Value */
#define USB_PHY_TIM_CFG12_RSVD_20_31                   BITS(20,31)

 /* ===== USB PHY_TIM_CFG13 Register definition ===== */
#define USB_PHY_TIM_CFG13_T_SRPINIT_MASK               BITS(0,19)                                   /*!< USB PHY TIM CFG13: T_SRPINIT Bit Mask */
#define USB_PHY_TIM_CFG13_T_SRPINIT_OFS                0U                                          /*!< USB PHY TIM CFG13: T_SRPINIT Bit Offset */
#define USB_PHY_TIM_CFG13_T_SRPINIT(regval)            (BITS(0,19) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG13: T_SRPINIT Bit Value */
#define USB_PHY_TIM_CFG13_RSVD_20_31                   BITS(20,31)

 /* ===== USB PHY_TIM_CFG14 Register definition ===== */
#define USB_PHY_TIM_CFG14_T_WUCHP_MASK                 BITS(0,7)                                   /*!< USB PHY TIM CFG14: T_WUCHP Bit Mask */
#define USB_PHY_TIM_CFG14_T_WUCHP_OFS                  0U                                          /*!< USB PHY TIM CFG14: T_WUCHP Bit Offset */
#define USB_PHY_TIM_CFG14_T_WUCHP(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG14: T_WUCHP Bit Value */
#define USB_PHY_TIM_CFG14_T_WTRSTFS_MASK               BITS(8,15)                                   /*!< USB PHY TIM CFG14: T_WTRSTFS Bit Mask */
#define USB_PHY_TIM_CFG14_T_WTRSTFS_OFS                8U                                          /*!< USB PHY TIM CFG14: T_WTRSTFS Bit Offset */
#define USB_PHY_TIM_CFG14_T_WTRSTFS(regval)            (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< USB PHY TIM CFG14: T_WTRSTFS Bit Value */
#define USB_PHY_TIM_CFG14_T_HSRECOV_MASK               BITS(16,23)                                   /*!< USB PHY TIM CFG14: T_HSRECOV Bit Mask */
#define USB_PHY_TIM_CFG14_T_HSRECOV_OFS                16U                                          /*!< USB PHY TIM CFG14: T_HSRECOV Bit Offset */
#define USB_PHY_TIM_CFG14_T_HSRECOV(regval)            (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< USB PHY TIM CFG14: T_HSRECOV Bit Value */
#define USB_PHY_TIM_CFG14_T_RSE0_MASK                  BITS(24,31)                                   /*!< USB PHY TIM CFG14: T_RSE0 Bit Mask */
#define USB_PHY_TIM_CFG14_T_RSE0_OFS                   24U                                          /*!< USB PHY TIM CFG14: T_RSE0 Bit Offset */
#define USB_PHY_TIM_CFG14_T_RSE0(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< USB PHY TIM CFG14: T_RSE0 Bit Value */

 /* ===== USB PHY_TIM_CFG15 Register definition ===== */
#define USB_PHY_TIM_CFG15_T_ACONT_MASK                 BITS(0,7)                                   /*!< USB PHY TIM CFG15: T_ACONT Bit Mask */
#define USB_PHY_TIM_CFG15_T_ACONT_OFS                  0U                                          /*!< USB PHY TIM CFG15: T_ACONT Bit Offset */
#define USB_PHY_TIM_CFG15_T_ACONT(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG15: T_ACONT Bit Value */
#define USB_PHY_TIM_CFG15_T_HEOCT_MASK                 BITS(8,15)                                   /*!< USB PHY TIM CFG15: T_HEOCT Bit Mask */
#define USB_PHY_TIM_CFG15_T_HEOCT_OFS                  8U                                          /*!< USB PHY TIM CFG15: T_HEOCT Bit Offset */
#define USB_PHY_TIM_CFG15_T_HEOCT(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< USB PHY TIM CFG15: T_HEOCT Bit Value */
#define USB_PHY_TIM_CFG15_T_HHSRTNT_MASK               BITS(16,23)                                   /*!< USB PHY TIM CFG15: T_HHSRTNT Bit Mask */
#define USB_PHY_TIM_CFG15_T_HHSRTNT_OFS                16U                                          /*!< USB PHY TIM CFG15: T_HHSRTNT Bit Offset */
#define USB_PHY_TIM_CFG15_T_HHSRTNT(regval)            (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< USB PHY TIM CFG15: T_HHSRTNT Bit Value */
#define USB_PHY_TIM_CFG15_T_WTIDT_MASK                 BITS(24,31)                                   /*!< USB PHY TIM CFG15: T_WTIDT Bit Mask */
#define USB_PHY_TIM_CFG15_T_WTIDT_OFS                  24U                                          /*!< USB PHY TIM CFG15: T_WTIDT Bit Offset */
#define USB_PHY_TIM_CFG15_T_WTIDT(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< USB PHY TIM CFG15: T_WTIDT Bit Value */

 /* ===== USB PHY_TIM_CFG16 Register definition ===== */
#define USB_PHY_TIM_CFG16_T_HSRTN_MASK                 BITS(0,7)                                   /*!< USB PHY TIM CFG16: T_HSRTN Bit Mask */
#define USB_PHY_TIM_CFG16_T_HSRTN_OFS                  0U                                          /*!< USB PHY TIM CFG16: T_HSRTN Bit Offset */
#define USB_PHY_TIM_CFG16_T_HSRTN(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG16: T_HSRTN Bit Value */
#define USB_PHY_TIM_CFG16_T_VPLEN_MASK                 BITS(8,15)                                   /*!< USB PHY TIM CFG16: T_VPLEN Bit Mask */
#define USB_PHY_TIM_CFG16_T_VPLEN_OFS                  8U                                          /*!< USB PHY TIM CFG16: T_VPLEN Bit Offset */
#define USB_PHY_TIM_CFG16_T_VPLEN(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< USB PHY TIM CFG16: T_VPLEN Bit Value */
#define USB_PHY_TIM_CFG16_T_FLIT_MASK                  BITS(16,23)                                   /*!< USB PHY TIM CFG16: T_FLIT Bit Mask */
#define USB_PHY_TIM_CFG16_T_FLIT_OFS                   16U                                          /*!< USB PHY TIM CFG16: T_FLIT Bit Offset */
#define USB_PHY_TIM_CFG16_T_FLIT(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< USB PHY TIM CFG16: T_FLIT Bit Value */
#define USB_PHY_TIM_CFG16_T_FSDISCON_MASK              BITS(24,31)                                   /*!< USB PHY TIM CFG16: T_FSDISCON Bit Mask */
#define USB_PHY_TIM_CFG16_T_FSDISCON_OFS               24U                                          /*!< USB PHY TIM CFG16: T_FSDISCON Bit Offset */
#define USB_PHY_TIM_CFG16_T_FSDISCON(regval)           (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< USB PHY TIM CFG16: T_FSDISCON Bit Value */

 /* ===== USB PHY_TIM_CFG17 Register definition ===== */
#define USB_PHY_TIM_CFG17_T_IPD_MASK                   BITS(0,7)                                   /*!< USB PHY TIM CFG17: T_IPD Bit Mask */
#define USB_PHY_TIM_CFG17_T_IPD_OFS                    0U                                          /*!< USB PHY TIM CFG17: T_IPD Bit Offset */
#define USB_PHY_TIM_CFG17_T_IPD(regval)                (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG17: T_IPD Bit Value */
#define USB_PHY_TIM_CFG17_T_IPD_LS_MASK                BITS(8,15)                                   /*!< USB PHY TIM CFG17: T_IPD_LS Bit Mask */
#define USB_PHY_TIM_CFG17_T_IPD_LS_OFS                 8U                                          /*!< USB PHY TIM CFG17: T_IPD_LS Bit Offset */
#define USB_PHY_TIM_CFG17_T_IPD_LS(regval)             (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< USB PHY TIM CFG17: T_IPD_LS Bit Value */
#define USB_PHY_TIM_CFG17_T_MIN_BUSY_MASK              BITS(16,23)                                   /*!< USB PHY TIM CFG17: T_MIN_BUSY Bit Mask */
#define USB_PHY_TIM_CFG17_T_MIN_BUSY_OFS               16U                                          /*!< USB PHY TIM CFG17: T_MIN_BUSY Bit Offset */
#define USB_PHY_TIM_CFG17_T_MIN_BUSY(regval)           (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< USB PHY TIM CFG17: T_MIN_BUSY Bit Value */
#define USB_PHY_TIM_CFG17_T_MIN_BUSY_LS_MASK           BITS(24,31)                                   /*!< USB PHY TIM CFG17: T_MIN_BUSY_LS Bit Mask */
#define USB_PHY_TIM_CFG17_T_MIN_BUSY_LS_OFS            24U                                          /*!< USB PHY TIM CFG17: T_MIN_BUSY_LS Bit Offset */
#define USB_PHY_TIM_CFG17_T_MIN_BUSY_LS(regval)        (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< USB PHY TIM CFG17: T_MIN_BUSY_LS Bit Value */

 /* ===== USB PHY_TIM_CFG18 Register definition ===== */
#define USB_PHY_TIM_CFG18_WID_TM_CFG_MASK              BITS(0,7)                                   /*!< USB PHY TIM CFG18: WID_TM_CFG Bit Mask */
#define USB_PHY_TIM_CFG18_WID_TM_CFG_OFS               0U                                          /*!< USB PHY TIM CFG18: WID_TM_CFG Bit Offset */
#define USB_PHY_TIM_CFG18_WID_TM_CFG(regval)           (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG18: WID_TM_CFG Bit Value */
#define USB_PHY_TIM_CFG18_WCON_TM_CFG_MASK             BITS(8,15)                                   /*!< USB PHY TIM CFG18: WCON_TM_CFG Bit Mask */
#define USB_PHY_TIM_CFG18_WCON_TM_CFG_OFS              8U                                          /*!< USB PHY TIM CFG18: WCON_TM_CFG Bit Offset */
#define USB_PHY_TIM_CFG18_WCON_TM_CFG(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< USB PHY TIM CFG18: WCON_TM_CFG Bit Value */
#define USB_PHY_TIM_CFG18_RSVD_16_31                   BITS(16,31)

 /* ===== USB PHY_TIM_CFG19 Register definition ===== */
#define USB_PHY_TIM_CFG19_T_ACONS_MASK                 BITS(0,15)                                   /*!< USB PHY TIM CFG19: T_ACONS Bit Mask */
#define USB_PHY_TIM_CFG19_T_ACONS_OFS                  0U                                          /*!< USB PHY TIM CFG19: T_ACONS Bit Offset */
#define USB_PHY_TIM_CFG19_T_ACONS(regval)              (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG19: T_ACONS Bit Value */
#define USB_PHY_TIM_CFG19_T_WTFS_MASK                  BITS(16,31)                                   /*!< USB PHY TIM CFG19: T_WTFS Bit Mask */
#define USB_PHY_TIM_CFG19_T_WTFS_OFS                   16U                                          /*!< USB PHY TIM CFG19: T_WTFS Bit Offset */
#define USB_PHY_TIM_CFG19_T_WTFS(regval)               (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< USB PHY TIM CFG19: T_WTFS Bit Value */

 /* ===== USB PHY_TIM_CFG20 Register definition ===== */
#define USB_PHY_TIM_CFG20_T_FSRTN_MASK                 BITS(0,15)                                   /*!< USB PHY TIM CFG20: T_FSRTN Bit Mask */
#define USB_PHY_TIM_CFG20_T_FSRTN_OFS                  0U                                          /*!< USB PHY TIM CFG20: T_FSRTN Bit Offset */
#define USB_PHY_TIM_CFG20_T_FSRTN(regval)              (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG20: T_FSRTN Bit Value */
#define USB_PHY_TIM_CFG20_T_WTRSTHS_MASK               BITS(16,31)                                   /*!< USB PHY TIM CFG20: T_WTRSTHS Bit Mask */
#define USB_PHY_TIM_CFG20_T_WTRSTHS_OFS                16U                                          /*!< USB PHY TIM CFG20: T_WTRSTHS Bit Offset */
#define USB_PHY_TIM_CFG20_T_WTRSTHS(regval)            (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< USB PHY TIM CFG20: T_WTRSTHS Bit Value */

 /* ===== USB PHY_TIM_CFG21 Register definition ===== */
#define USB_PHY_TIM_CFG21_T_HCHRDET_MASK               BITS(0,15)                                   /*!< USB PHY TIM CFG21: T_HCHRDET Bit Mask */
#define USB_PHY_TIM_CFG21_T_HCHRDET_OFS                0U                                          /*!< USB PHY TIM CFG21: T_HCHRDET Bit Offset */
#define USB_PHY_TIM_CFG21_T_HCHRDET(regval)            (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG21: T_HCHRDET Bit Value */
#define USB_PHY_TIM_CFG21_T_HCHRP_MASK                 BITS(16,31)                                   /*!< USB PHY TIM CFG21: T_HCHRP Bit Mask */
#define USB_PHY_TIM_CFG21_T_HCHRP_OFS                  16U                                          /*!< USB PHY TIM CFG21: T_HCHRP Bit Offset */
#define USB_PHY_TIM_CFG21_T_HCHRP(regval)              (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< USB PHY TIM CFG21: T_HCHRP Bit Value */

 /* ===== USB PHY_TIM_CFG22 Register definition ===== */
#define USB_PHY_TIM_CFG22_T_HEOC_MASK                  BITS(0,15)                                   /*!< USB PHY TIM CFG22: T_HEOC Bit Mask */
#define USB_PHY_TIM_CFG22_T_HEOC_OFS                   0U                                          /*!< USB PHY TIM CFG22: T_HEOC Bit Offset */
#define USB_PHY_TIM_CFG22_T_HEOC(regval)               (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG22: T_HEOC Bit Value */
#define USB_PHY_TIM_CFG22_T_HFSEOR_MASK                BITS(16,31)                                   /*!< USB PHY TIM CFG22: T_HFSEOR Bit Mask */
#define USB_PHY_TIM_CFG22_T_HFSEOR_OFS                 16U                                          /*!< USB PHY TIM CFG22: T_HFSEOR Bit Offset */
#define USB_PHY_TIM_CFG22_T_HFSEOR(regval)             (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< USB PHY TIM CFG22: T_HFSEOR Bit Value */

 /* ===== USB PHY_TIM_CFG23 Register definition ===== */
#define USB_PHY_TIM_CFG23_T_HHSRTN_MASK                BITS(0,15)                                   /*!< USB PHY TIM CFG23: T_HHSRTN Bit Mask */
#define USB_PHY_TIM_CFG23_T_HHSRTN_OFS                 0U                                          /*!< USB PHY TIM CFG23: T_HHSRTN Bit Offset */
#define USB_PHY_TIM_CFG23_T_HHSRTN(regval)             (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< USB PHY TIM CFG23: T_HHSRTN Bit Value */
#define USB_PHY_TIM_CFG23_T_SRPDET_MASK                BITS(16,31)                                   /*!< USB PHY TIM CFG23: T_SRPDET Bit Mask */
#define USB_PHY_TIM_CFG23_T_SRPDET_OFS                 16U                                          /*!< USB PHY TIM CFG23: T_SRPDET Bit Offset */
#define USB_PHY_TIM_CFG23_T_SRPDET(regval)             (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< USB PHY TIM CFG23: T_SRPDET Bit Value */

 /* ===== USB PHY_CTRL Register definition ===== */
#define USB_PHY_CTRL_SESSION                      BIT(0)                                      /*!< To start a session of transfer,  when in host mode when CPU set it to 1 will start a session, and end a session when set it to 0, and then enter into IDLE state,  When in peripheral mode, this bit will be set by controller when a session of transfer is detected, and controller will clear it after the session over. */
#define USB_PHY_CTRL_SESSION_OFS                  0U                                          /*!< USB PHY CTRL: SESSION Bit Offset */
#define USB_PHY_CTRL_SESSION_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB PHY CTRL: SESSION Bit Value */
#define USB_PHY_CTRL_RESET                        BIT(1)                                      /*!< When in host mode, CPU will set it to 1 to send reset to controller, and clear it to 0, after reset time out.  When in peripheral mode, once detect reset the controller will set this bit to 1 and clear it when reset done enter into idle. Upon set to 1, it must keep more than 10ms */
#define USB_PHY_CTRL_RESET_OFS                    1U                                          /*!< USB PHY CTRL: RESET Bit Offset */
#define USB_PHY_CTRL_RESET_VAL(regval)                (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB PHY CTRL: RESET Bit Value */
#define USB_PHY_CTRL_HS_ENAB                      BIT(2)                                      /*!< This bit to set the PHY has the ability to support high speed transfer. If set this bit to 1, after doing high speed handshake detection, it will run in high speed mode, if not it will run in full speed mode. */
#define USB_PHY_CTRL_HS_ENAB_OFS                  2U                                          /*!< USB PHY CTRL: HS_ENAB Bit Offset */
#define USB_PHY_CTRL_HS_ENAB_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB PHY CTRL: HS_ENAB Bit Value */
#define USB_PHY_CTRL_SUSP_ENAB                    BIT(3)                                      /*!< This bit is to set the PHY enter into suspend mode and stop working. When the controller idle to suspend, If it set to 1 then the PHY will stop working by power down its clock, if set it to 0 the PHY will still keep its clock on. */
#define USB_PHY_CTRL_SUSP_ENAB_OFS                3U                                          /*!< USB PHY CTRL: SUSP_ENAB Bit Offset */
#define USB_PHY_CTRL_SUSP_ENAB_VAL(regval)            (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB PHY CTRL: SUSP_ENAB Bit Value */
#define USB_PHY_CTRL_SOFT_CON                     BIT(4)                                      /*!< This bit will soft disconnect the transfer. If set to 1, the transfer will normal going, if set to 0, the transfer that has been build will end, and controller reset to IDLE. */
#define USB_PHY_CTRL_SOFT_CON_OFS                 4U                                          /*!< USB PHY CTRL: SOFT_CON Bit Offset */
#define USB_PHY_CTRL_SOFT_CON_VAL(regval)             (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB PHY CTRL: SOFT_CON Bit Value */
#define USB_PHY_CTRL_SUSPEND                      BIT(5)                                      /*!< In host mode this bit is used to send suspend command to the peripheral when set it to 1 and the controller in IDLE state;  In peripheral mode CPU can only read the state, controller will set it to 1 when it gets an resume interrupt or the CPU send remote resume, the controller will clear it to 0; */
#define USB_PHY_CTRL_SUSPEND_OFS                  5U                                          /*!< USB PHY CTRL: SUSPEND Bit Offset */
#define USB_PHY_CTRL_SUSPEND_VAL(regval)              (BIT(5) & ((uint32_t)(regval) << 5))        /*!< USB PHY CTRL: SUSPEND Bit Value */
#define USB_PHY_CTRL_RESUME                       BIT(6)                                      /*!< This bit can be used by host or peripheral. When in host mode if the peripheral connected is in suspend state, CPU set this bit to 1, then the host will send resume command to reactive the peripheral.  When in peripheral the slave can remote resume the host by set this bit to 1; upon set to 1, it must keep more than 10ms, and max 15ms then clear.  When in host mode and detect a resume interrupt from peripheral the controller will set this bit to 1, then CPU clear it to 0; */
#define USB_PHY_CTRL_RESUME_OFS                   6U                                          /*!< USB PHY CTRL: RESUME Bit Offset */
#define USB_PHY_CTRL_RESUME_VAL(regval)               (BIT(6) & ((uint32_t)(regval) << 6))        /*!< USB PHY CTRL: RESUME Bit Value */
#define USB_PHY_CTRL_PHY_TYPE                     BIT(7)                                      /*!< PHY type select: - 1'b1: USB1_1:Select inner USB 1.1 PHY - 1'b0: USB2_0:Select outside USB 2.0 PHY */
#define USB_PHY_CTRL_PHY_TYPE_OFS                 7U                                          /*!< USB PHY CTRL: PHY_TYPE Bit Offset */
#define USB_PHY_CTRL_PHY_TYPE_VAL(regval)             (BIT(7) & ((uint32_t)(regval) << 7))        /*!< USB PHY CTRL: PHY_TYPE Bit Value */
#define USB_PHY_CTRL_PHY_TYPE_USB1_1                   BIT(7)                                                   /*!< USB1_1 */
#define USB_PHY_CTRL_PHY_TYPE_USB2_0                   0x0UL                                            /*!< USB2_0 */

/**
  * \brief Check the USB phy_ctrl phy_type bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid phy_type bit.
  * \retval 1 This is a valid phy_type bit.
  */
#define IS_USB_PHY_CTRL_PHY_TYPE(regval)               (\
                                         ((regval) == USB_PHY_CTRL_PHY_TYPE_USB1_1              ) || \
                                         ((regval) == USB_PHY_CTRL_PHY_TYPE_USB2_0              )  \
                                                 )

#define USB_PHY_CTRL_FS_PHY_SPEED                 BIT(8)                                      /*!< PHY speed select for USB 1.1 mode: - 1'b1: USB1_1_LS:For inner USB 1.1 PHY work on LS speed - 1'b0: USB1_1_FS:For inner USB 1.1 PHY work on FS speed */
#define USB_PHY_CTRL_FS_PHY_SPEED_OFS             8U                                          /*!< USB PHY CTRL: FS_PHY_SPEED Bit Offset */
#define USB_PHY_CTRL_FS_PHY_SPEED_VAL(regval)         (BIT(8) & ((uint32_t)(regval) << 8))        /*!< USB PHY CTRL: FS_PHY_SPEED Bit Value */
#define USB_PHY_CTRL_FS_PHY_SPEED_USB1_1_LS             BIT(8)                                                   /*!< USB1_1_LS */
#define USB_PHY_CTRL_FS_PHY_SPEED_USB1_1_FS             0x0UL                                            /*!< USB1_1_FS */

/**
  * \brief Check the USB phy_ctrl fs_phy_speed bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid fs_phy_speed bit.
  * \retval 1 This is a valid fs_phy_speed bit.
  */
#define IS_USB_PHY_CTRL_FS_PHY_SPEED(regval)           (\
                                     ((regval) == USB_PHY_CTRL_FS_PHY_SPEED_USB1_1_LS           ) || \
                                     ((regval) == USB_PHY_CTRL_FS_PHY_SPEED_USB1_1_FS           )  \
                                                 )

#define USB_PHY_CTRL_FS_PHY_MODE                  BIT(9)                                      /*!< PHY mode select for USB 1.1 mode: - 1'b1: TX_SE0:For inner USB 1.1 PHY work on has TX_SE0 pin - 1'b0: No_TX_SE0:For inner USB 1.1 PHY work on has no TX_SE0 pin */
#define USB_PHY_CTRL_FS_PHY_MODE_OFS              9U                                          /*!< USB PHY CTRL: FS_PHY_MODE Bit Offset */
#define USB_PHY_CTRL_FS_PHY_MODE_VAL(regval)          (BIT(9) & ((uint32_t)(regval) << 9))        /*!< USB PHY CTRL: FS_PHY_MODE Bit Value */
#define USB_PHY_CTRL_FS_PHY_MODE_TX_SE0                BIT(9)                                                   /*!< TX_SE0 */
#define USB_PHY_CTRL_FS_PHY_MODE_NO_TX_SE0             0x0UL                                            /*!< NO_TX_SE0 */

/**
  * \brief Check the USB phy_ctrl fs_phy_mode bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid fs_phy_mode bit.
  * \retval 1 This is a valid fs_phy_mode bit.
  */
#define IS_USB_PHY_CTRL_FS_PHY_MODE(regval)            (\
                                      ((regval) == USB_PHY_CTRL_FS_PHY_MODE_TX_SE0              ) || \
                                      ((regval) == USB_PHY_CTRL_FS_PHY_MODE_NO_TX_SE0           )  \
                                                 )

#define USB_PHY_CTRL_FS_SUSPEND_REVERSE           BIT(10)                                      /*!< FS phy mode reverse the suspend pin when set 1 */
#define USB_PHY_CTRL_FS_SUSPEND_REVERSE_OFS       10U                                          /*!< USB PHY CTRL: FS_SUSPEND_REVERSE Bit Offset */
#define USB_PHY_CTRL_FS_SUSPEND_REVERSE_VAL(regval)   (BIT(10) & ((uint32_t)(regval) << 10))        /*!< USB PHY CTRL: FS_SUSPEND_REVERSE Bit Value */
#define USB_PHY_CTRL_CP_XCTRL                     BIT(11)                                      /*!< FS otg chargepump enable */
#define USB_PHY_CTRL_CP_XCTRL_OFS                 11U                                          /*!< USB PHY CTRL: CP_XCTRL Bit Offset */
#define USB_PHY_CTRL_CP_XCTRL_VAL(regval)             (BIT(11) & ((uint32_t)(regval) << 11))        /*!< USB PHY CTRL: CP_XCTRL Bit Value */
#define USB_PHY_CTRL_RSVD_12_31                   BITS(12,31)

 /* ===== USB OTG_CTRL Register definition ===== */
#define USB_OTG_CTRL_OTG_EN                       BIT(0)                                      /*!< This bit is used to enable the OTG function in controller.  If set to 1, we will use the OTG function, if not we will disable the OTG function. Especially that when we select inner USB 1.1 PHY we must disable the OTG function, the OTG function we can do by outside case. */
#define USB_OTG_CTRL_OTG_EN_OFS                   0U                                          /*!< USB OTG CTRL: OTG_EN Bit Offset */
#define USB_OTG_CTRL_OTG_EN_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB OTG CTRL: OTG_EN Bit Value */
#define USB_OTG_CTRL_SET_ID                       BIT(1)                                      /*!< When the OTG function is disabled, set this bit to let the PHY work on host or peripheral mode. When set to 1'b0, the PHY will work on host mode, and set to 1'b1, the PHY will work on peripheral mode. */
#define USB_OTG_CTRL_SET_ID_OFS                   1U                                          /*!< USB OTG CTRL: SET_ID Bit Offset */
#define USB_OTG_CTRL_SET_ID_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB OTG CTRL: SET_ID Bit Value */
#define USB_OTG_CTRL_HOST_REQ                     BIT(2)                                      /*!< This bit is used by B device in OTG function. When the B device wants to switch to host mode, set this bit to 1'b1; */
#define USB_OTG_CTRL_HOST_REQ_OFS                 2U                                          /*!< USB OTG CTRL: HOST_REQ Bit Offset */
#define USB_OTG_CTRL_HOST_REQ_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB OTG CTRL: HOST_REQ Bit Value */
#define USB_OTG_CTRL_RSVD_3_3                     BIT(3)                                      /*!< Reserved */
#define USB_OTG_CTRL_A_DEV                        BIT(4)                                      /*!< This bit is used to respond the ID of the device in OTG . It will be work only when otg_en is enable. When it is 1 means that the device is a A device, otherwise the device is a B device. */
#define USB_OTG_CTRL_VBUS                         BITS(5,6)
#define USB_OTG_CTRL_VBUS_FIRST                        ((uint32_t)(3) << 5)                                              /*!< FIRST */
#define USB_OTG_CTRL_VBUS_SECOND                       ((uint32_t)(2) << 5)                                              /*!< SECOND */
#define USB_OTG_CTRL_VBUS_THIRDVOLTAGE_OF_VBUS_IS             ((uint32_t)(1) << 5)                                              /*!< THIRDVOLTAGE_OF_VBUS_IS */
#define USB_OTG_CTRL_VBUS_LAST                         ((uint32_t)(0) << 5)                                              /*!< LAST */

/**
  * \brief Check the USB otg_ctrl vbus bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid vbus bits.
  * \retval 1 This is a valid vbus bits.
  */
#define IS_USB_OTG_CTRL_VBUS(regval)                   (\
                                             ((regval) == USB_OTG_CTRL_VBUS_FIRST               ) || \
                                             ((regval) == USB_OTG_CTRL_VBUS_SECOND              ) || \
                                             ((regval) == USB_OTG_CTRL_VBUS_THIRDVOLTAGE_OF_VBUS_IS) || \
                                             ((regval) == USB_OTG_CTRL_VBUS_LAST                )  \
                                                 )

#define USB_OTG_CTRL_RSVD_7_31                    BITS(7,31)

 /* ===== USB PHY_STATUS Register definition ===== */
#define USB_PHY_STATUS_FS_DEV                       BIT(0)                                      /*!< Status that a full speed device connected */
#define USB_PHY_STATUS_LS_DEV                       BIT(1)                                      /*!< Status that a low speed device connected */
#define USB_PHY_STATUS_HS_MODE                      BIT(2)                                      /*!< Status that now is in high speed mode */
#define USB_PHY_STATUS_POWER_DOWN_STATE             BIT(3)                                      /*!< Status that now in power down mode */
#define USB_PHY_STATUS_RSVD_4_31                    BITS(4,31)

 /* ===== USB PHY_CFG Register definition ===== */
#define USB_PHY_CFG_FS_PHY_SEL                   BIT(0)                                      /*!< N/A */
#define USB_PHY_CFG_FS_PHY_SEL_OFS               0U                                          /*!< USB PHY CFG: FS_PHY_SEL Bit Offset */
#define USB_PHY_CFG_FS_PHY_SEL_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB PHY CFG: FS_PHY_SEL Bit Value */
#define USB_PHY_CFG_DLL_POS_MASK                 BITS(1,3)                                   /*!< USB PHY CFG: DLL_POS Bit Mask */
#define USB_PHY_CFG_DLL_POS_OFS                  1U                                          /*!< USB PHY CFG: DLL_POS Bit Offset */
#define USB_PHY_CFG_DLL_POS(regval)              (BITS(1,3) & ((uint32_t)(regval) << 1))        /*!< USB PHY CFG: DLL_POS Bit Value */
#define USB_PHY_CFG_DLL_TAP_SEL                  BIT(4)                                      /*!< N/A */
#define USB_PHY_CFG_DLL_TAP_SEL_OFS              4U                                          /*!< USB PHY CFG: DLL_TAP_SEL Bit Offset */
#define USB_PHY_CFG_DLL_TAP_SEL_VAL(regval)          (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB PHY CFG: DLL_TAP_SEL Bit Value */
#define USB_PHY_CFG_FS_RX_HOLD_TX                BIT(5)                                      /*!< N/A */
#define USB_PHY_CFG_FS_RX_HOLD_TX_OFS            5U                                          /*!< USB PHY CFG: FS_RX_HOLD_TX Bit Offset */
#define USB_PHY_CFG_FS_RX_HOLD_TX_VAL(regval)        (BIT(5) & ((uint32_t)(regval) << 5))        /*!< USB PHY CFG: FS_RX_HOLD_TX Bit Value */
#define USB_PHY_CFG_LS_SOF                       BIT(6)                                      /*!< N/A */
#define USB_PHY_CFG_LS_SOF_OFS                   6U                                          /*!< USB PHY CFG: LS_SOF Bit Offset */
#define USB_PHY_CFG_LS_SOF_VAL(regval)               (BIT(6) & ((uint32_t)(regval) << 6))        /*!< USB PHY CFG: LS_SOF Bit Value */
#define USB_PHY_CFG_RSVD_7_7                     BIT(7)                                      /*!< Reserved */
#define USB_PHY_CFG_ERR_CLR                      BIT(8)                                      /*!< N/A */
#define USB_PHY_CFG_ERR_CLR_OFS                  8U                                          /*!< USB PHY CFG: ERR_CLR Bit Offset */
#define USB_PHY_CFG_ERR_CLR_VAL(regval)              (BIT(8) & ((uint32_t)(regval) << 8))        /*!< USB PHY CFG: ERR_CLR Bit Value */
#define USB_PHY_CFG_ERR_STA                      BITS(9,11)
#define USB_PHY_CFG_RX_STATE                     BITS(12,13)
#define USB_PHY_CFG_RSVD_14_15                   BITS(14,15)
#define USB_PHY_CFG_HYSCTL_VP_MASK               BITS(16,17)                                   /*!< USB PHY CFG: HYSCTL_VP Bit Mask */
#define USB_PHY_CFG_HYSCTL_VP_OFS                16U                                          /*!< USB PHY CFG: HYSCTL_VP Bit Offset */
#define USB_PHY_CFG_HYSCTL_VP(regval)            (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< USB PHY CFG: HYSCTL_VP Bit Value */
#define USB_PHY_CFG_HYSCTL_VM_MASK               BITS(18,19)                                   /*!< USB PHY CFG: HYSCTL_VM Bit Mask */
#define USB_PHY_CFG_HYSCTL_VM_OFS                18U                                          /*!< USB PHY CFG: HYSCTL_VM Bit Offset */
#define USB_PHY_CFG_HYSCTL_VM(regval)            (BITS(18,19) & ((uint32_t)(regval) << 18))        /*!< USB PHY CFG: HYSCTL_VM Bit Value */
#define USB_PHY_CFG_RSVD_20_31                   BITS(20,31)

 /* ===== USB TEST_PACKET_INTVAL Register definition ===== */
#define USB_TEST_PACKET_INTVAL_TEST_PACKET_INTVAL_MASK      BITS(0,14)                                   /*!< USB TEST PACKET INTVAL: TEST_PACKET_INTVAL Bit Mask */
#define USB_TEST_PACKET_INTVAL_TEST_PACKET_INTVAL_OFS       0U                                          /*!< USB TEST PACKET INTVAL: TEST_PACKET_INTVAL Bit Offset */
#define USB_TEST_PACKET_INTVAL_TEST_PACKET_INTVAL(regval)   (BITS(0,14) & ((uint32_t)(regval) << 0))        /*!< USB TEST PACKET INTVAL: TEST_PACKET_INTVAL Bit Value */
#define USB_TEST_PACKET_INTVAL_RSVD_15_31                   BITS(15,31)

 /* ===== USB HS_EOF_CFG Register definition ===== */
#define USB_HS_EOF_CFG_HS_EOF1_MASK                 BITS(0,15)                                   /*!< USB HS EOF CFG: HS_EOF1 Bit Mask */
#define USB_HS_EOF_CFG_HS_EOF1_OFS                  0U                                          /*!< USB HS EOF CFG: HS_EOF1 Bit Offset */
#define USB_HS_EOF_CFG_HS_EOF1(regval)              (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< USB HS EOF CFG: HS_EOF1 Bit Value */
#define USB_HS_EOF_CFG_RSVD_16_31                   BITS(16,31)

 /* ===== USB FS_EOF_CFG Register definition ===== */
#define USB_FS_EOF_CFG_FS_EOF1_MASK                 BITS(0,15)                                   /*!< USB FS EOF CFG: FS_EOF1 Bit Mask */
#define USB_FS_EOF_CFG_FS_EOF1_OFS                  0U                                          /*!< USB FS EOF CFG: FS_EOF1 Bit Offset */
#define USB_FS_EOF_CFG_FS_EOF1(regval)              (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< USB FS EOF CFG: FS_EOF1 Bit Value */
#define USB_FS_EOF_CFG_RSVD_16_31                   BITS(16,31)

 /* ===== USB LS_EOF_CFG Register definition ===== */
#define USB_LS_EOF_CFG_LS_EOF1_MASK                 BITS(0,15)                                   /*!< USB LS EOF CFG: LS_EOF1 Bit Mask */
#define USB_LS_EOF_CFG_LS_EOF1_OFS                  0U                                          /*!< USB LS EOF CFG: LS_EOF1 Bit Offset */
#define USB_LS_EOF_CFG_LS_EOF1(regval)              (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< USB LS EOF CFG: LS_EOF1 Bit Value */
#define USB_LS_EOF_CFG_RSVD_16_31                   BITS(16,31)

 /* ===== USB XCLK_XRST_CFG Register definition ===== */
#define USB_XCLK_XRST_CFG_CFG_PAD_XRSTN                BIT(0)                                      /*!< Configured reset of xrstn_pad_o_oval.  xrstn_pad_o_oval = rst_n & cfg_pad_xrstn  CPU could set this bit to release reset to xrstn_pad_o_oval which would send to ULPI PHY. */
#define USB_XCLK_XRST_CFG_CFG_PAD_XRSTN_OFS            0U                                          /*!< USB XCLK XRST CFG: CFG_PAD_XRSTN Bit Offset */
#define USB_XCLK_XRST_CFG_CFG_PAD_XRSTN_VAL(regval)        (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB XCLK XRST CFG: CFG_PAD_XRSTN Bit Value */
#define USB_XCLK_XRST_CFG_RSVD_1_7                     BITS(1,7)
#define USB_XCLK_XRST_CFG_XCLK_PLL_DIV_MASK            BITS(8,11)                                   /*!< USB XCLK XRST CFG: XCLK_PLL_DIV Bit Mask */
#define USB_XCLK_XRST_CFG_XCLK_PLL_DIV_OFS             8U                                          /*!< USB XCLK XRST CFG: XCLK_PLL_DIV Bit Offset */
#define USB_XCLK_XRST_CFG_XCLK_PLL_DIV(regval)         (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< USB XCLK XRST CFG: XCLK_PLL_DIV Bit Value */
#define USB_XCLK_XRST_CFG_XCLK_PLL_EN                  BIT(12)                                      /*!< XCLK PLL divide factor enable indication.  When CPU set this bit, xclk_pll_div8 could work. */
#define USB_XCLK_XRST_CFG_XCLK_PLL_EN_OFS              12U                                          /*!< USB XCLK XRST CFG: XCLK_PLL_EN Bit Offset */
#define USB_XCLK_XRST_CFG_XCLK_PLL_EN_VAL(regval)          (BIT(12) & ((uint32_t)(regval) << 12))        /*!< USB XCLK XRST CFG: XCLK_PLL_EN Bit Value */
#define USB_XCLK_XRST_CFG_RSVD_13_31                   BITS(13,31)

 /* ===== USB PHY_DEBUG Register definition ===== */
#define USB_PHY_DEBUG_ULPI_PHY_DEBUG_MASK          BITS(0,1)                                   /*!< USB PHY DEBUG: ULPI_PHY_DEBUG Bit Mask */
#define USB_PHY_DEBUG_ULPI_PHY_DEBUG_OFS           0U                                          /*!< USB PHY DEBUG: ULPI_PHY_DEBUG Bit Offset */
#define USB_PHY_DEBUG_ULPI_PHY_DEBUG(regval)       (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< USB PHY DEBUG: ULPI_PHY_DEBUG Bit Value */
#define USB_PHY_DEBUG_ULPI_PHY_ADDR_MASK           BITS(2,7)                                   /*!< USB PHY DEBUG: ULPI_PHY_ADDR Bit Mask */
#define USB_PHY_DEBUG_ULPI_PHY_ADDR_OFS            2U                                          /*!< USB PHY DEBUG: ULPI_PHY_ADDR Bit Offset */
#define USB_PHY_DEBUG_ULPI_PHY_ADDR(regval)        (BITS(2,7) & ((uint32_t)(regval) << 2))        /*!< USB PHY DEBUG: ULPI_PHY_ADDR Bit Value */
#define USB_PHY_DEBUG_ULPI_PHY_REG_WDATA_MASK      BITS(8,15)                                   /*!< USB PHY DEBUG: ULPI_PHY_REG_WDATA Bit Mask */
#define USB_PHY_DEBUG_ULPI_PHY_REG_WDATA_OFS       8U                                          /*!< USB PHY DEBUG: ULPI_PHY_REG_WDATA Bit Offset */
#define USB_PHY_DEBUG_ULPI_PHY_REG_WDATA(regval)   (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< USB PHY DEBUG: ULPI_PHY_REG_WDATA Bit Value */
#define USB_PHY_DEBUG_ULPI_PHY_REG_RDATA           BITS(16,23)
#define USB_PHY_DEBUG_ULPI_TX_DLY_MASK             BITS(24,27)                                   /*!< USB PHY DEBUG: ULPI_TX_DLY Bit Mask */
#define USB_PHY_DEBUG_ULPI_TX_DLY_OFS              24U                                          /*!< USB PHY DEBUG: ULPI_TX_DLY Bit Offset */
#define USB_PHY_DEBUG_ULPI_TX_DLY(regval)          (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< USB PHY DEBUG: ULPI_TX_DLY Bit Value */
#define USB_PHY_DEBUG_ULPI_OE_DLY                  BIT(28)                                      /*!< Configure ULPI OE delay. */
#define USB_PHY_DEBUG_ULPI_OE_DLY_OFS              28U                                          /*!< USB PHY DEBUG: ULPI_OE_DLY Bit Offset */
#define USB_PHY_DEBUG_ULPI_OE_DLY_VAL(regval)          (BIT(28) & ((uint32_t)(regval) << 28))        /*!< USB PHY DEBUG: ULPI_OE_DLY Bit Value */
#define USB_PHY_DEBUG_RSVD_29_31                   BITS(29,31)

 /* ===== USB MFRAME_CYCLES Register definition ===== */
#define USB_MFRAME_CYCLES_MFRAME_CYCLES_MASK           BITS(0,15)                                   /*!< USB MFRAME CYCLES: MFRAME_CYCLES Bit Mask */
#define USB_MFRAME_CYCLES_MFRAME_CYCLES_OFS            0U                                          /*!< USB MFRAME CYCLES: MFRAME_CYCLES Bit Offset */
#define USB_MFRAME_CYCLES_MFRAME_CYCLES(regval)        (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< USB MFRAME CYCLES: MFRAME_CYCLES Bit Value */
#define USB_MFRAME_CYCLES_MFRAME_DEVIATION_MASK        BITS(16,31)                                   /*!< USB MFRAME CYCLES: MFRAME_DEVIATION Bit Mask */
#define USB_MFRAME_CYCLES_MFRAME_DEVIATION_OFS         16U                                          /*!< USB MFRAME CYCLES: MFRAME_DEVIATION Bit Offset */
#define USB_MFRAME_CYCLES_MFRAME_DEVIATION(regval)     (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< USB MFRAME CYCLES: MFRAME_DEVIATION Bit Value */

 /* ===== USB EP_ST Register definition ===== */
#define USB_EP_ST_EP_IDLE_ST                   BIT(0)                                      /*!< All EPs are in the idle state.  */
#define USB_EP_ST_EP0_STAGE                    BITS(4,7)

 /* ===== USB EP0_FIFO_ENTRY Register definition ===== */
#define USB_EP0_FIFO_ENTRY_EP_FIFO_ENTRY_MASK           BITS(0,31)                                   /*!< USB EP0 FIFO ENTRY: EP_FIFO_ENTRY Bit Mask */
#define USB_EP0_FIFO_ENTRY_EP_FIFO_ENTRY_OFS            0U                                          /*!< USB EP0 FIFO ENTRY: EP_FIFO_ENTRY Bit Offset */
#define USB_EP0_FIFO_ENTRY_EP_FIFO_ENTRY(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< USB EP0 FIFO ENTRY: EP_FIFO_ENTRY Bit Value */

 /* ===== USB EP0_FIFO_SIZE_ADDR Register definition ===== */
#define USB_EP0_FIFO_SIZE_ADDR_FIFO_SIZE_MASK               BITS(0,3)                                   /*!< USB EP0 FIFO SIZE ADDR: FIFO_SIZE Bit Mask */
#define USB_EP0_FIFO_SIZE_ADDR_FIFO_SIZE_OFS                0U                                          /*!< USB EP0 FIFO SIZE ADDR: FIFO_SIZE Bit Offset */
#define USB_EP0_FIFO_SIZE_ADDR_FIFO_SIZE(regval)            (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< USB EP0 FIFO SIZE ADDR: FIFO_SIZE Bit Value */
#define USB_EP0_FIFO_SIZE_ADDR_FIFO_START_ADDR_MASK         BITS(4,14)                                   /*!< USB EP0 FIFO SIZE ADDR: FIFO_START_ADDR Bit Mask */
#define USB_EP0_FIFO_SIZE_ADDR_FIFO_START_ADDR_OFS          4U                                          /*!< USB EP0 FIFO SIZE ADDR: FIFO_START_ADDR Bit Offset */
#define USB_EP0_FIFO_SIZE_ADDR_FIFO_START_ADDR(regval)      (BITS(4,14) & ((uint32_t)(regval) << 4))        /*!< USB EP0 FIFO SIZE ADDR: FIFO_START_ADDR Bit Value */
#define USB_EP0_FIFO_SIZE_ADDR_RSVD_15_15                   BIT(15)                                      /*!< Reserved */
#define USB_EP0_FIFO_SIZE_ADDR_FIFO_START_ADDR_TX_MASK      BITS(16,26)                                   /*!< USB EP0 FIFO SIZE ADDR: FIFO_START_ADDR_TX Bit Mask */
#define USB_EP0_FIFO_SIZE_ADDR_FIFO_START_ADDR_TX_OFS       16U                                          /*!< USB EP0 FIFO SIZE ADDR: FIFO_START_ADDR_TX Bit Offset */
#define USB_EP0_FIFO_SIZE_ADDR_FIFO_START_ADDR_TX(regval)   (BITS(16,26) & ((uint32_t)(regval) << 16))        /*!< USB EP0 FIFO SIZE ADDR: FIFO_START_ADDR_TX Bit Value */
#define USB_EP0_FIFO_SIZE_ADDR_RSVD_27_30                   BITS(27,30)
#define USB_EP0_FIFO_SIZE_ADDR_FLUSH_FIFO                   BIT(31)                                      /*!< Flush FIFO for EP. It would be cleared automatically after CPU set it. */
#define USB_EP0_FIFO_SIZE_ADDR_FLUSH_FIFO_OFS               31U                                          /*!< USB EP0 FIFO SIZE ADDR: FLUSH_FIFO Bit Offset */
#define USB_EP0_FIFO_SIZE_ADDR_FLUSH_FIFO_VAL(regval)           (BIT(31) & ((uint32_t)(regval) << 31))        /*!< USB EP0 FIFO SIZE ADDR: FLUSH_FIFO Bit Value */

 /* ===== USB EP0_COM_CFG Register definition ===== */
#define USB_EP0_COM_CFG_CLR_ERR_CNT_RCV_NAK          BIT(0)                                      /*!< Clear error count after receive NAK when in HUB split transaction. */
#define USB_EP0_COM_CFG_CLR_ERR_CNT_RCV_NAK_OFS      0U                                          /*!< USB EP0 COM CFG: CLR_ERR_CNT_RCV_NAK Bit Offset */
#define USB_EP0_COM_CFG_CLR_ERR_CNT_RCV_NAK_VAL(regval)  (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP0 COM CFG: CLR_ERR_CNT_RCV_NAK Bit Value */
#define USB_EP0_COM_CFG_SEND_STALL                   BIT(1)                                      /*!< Only valid when act as a peripheral. CPU set this bit to send a STALL handshake to host. After STALL handshake has been sent, this bit would be cleared. */
#define USB_EP0_COM_CFG_SEND_STALL_OFS               1U                                          /*!< USB EP0 COM CFG: SEND_STALL Bit Offset */
#define USB_EP0_COM_CFG_SEND_STALL_VAL(regval)           (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP0 COM CFG: SEND_STALL Bit Value */
#define USB_EP0_COM_CFG_RSVD_2_2                     BIT(2)                                      /*!< Reserved */
#define USB_EP0_COM_CFG_DIS_PING                     BIT(3)                                      /*!< Only valid when act as a host. CPU set this bit to instruct controller not issue PING tokens in the transaction. */
#define USB_EP0_COM_CFG_DIS_PING_OFS                 3U                                          /*!< USB EP0 COM CFG: DIS_PING Bit Offset */
#define USB_EP0_COM_CFG_DIS_PING_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP0 COM CFG: DIS_PING Bit Value */
#define USB_EP0_COM_CFG_REQ_IN                       BIT(4)                                      /*!< Only valid when act as a host. CPU set this bit to request IN transaction. It is cleared when RxPktRdy is set. */
#define USB_EP0_COM_CFG_REQ_IN_OFS                   4U                                          /*!< USB EP0 COM CFG: REQ_IN Bit Offset */
#define USB_EP0_COM_CFG_REQ_IN_VAL(regval)               (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP0 COM CFG: REQ_IN Bit Value */
#define USB_EP0_COM_CFG_RSVD_5_5                     BIT(5)                                      /*!< Reserved */
#define USB_EP0_COM_CFG_TARGET_SPEED_MASK            BITS(6,7)                                   /*!< USB EP0 COM CFG: TARGET_SPEED Bit Mask */
#define USB_EP0_COM_CFG_TARGET_SPEED_OFS             6U                                          /*!< USB EP0 COM CFG: TARGET_SPEED Bit Offset */
#define USB_EP0_COM_CFG_TARGET_SPEED(regval)         (BITS(6,7) & ((uint32_t)(regval) << 6))        /*!< USB EP0 COM CFG: TARGET_SPEED Bit Value */
#define USB_EP0_COM_CFG_TARGET_SPEED_UNUSED               USB_EP0_COM_CFG_TARGET_SPEED(0)                                           /*!< UNUSED */
#define USB_EP0_COM_CFG_TARGET_SPEED_HIGH_SPEED             USB_EP0_COM_CFG_TARGET_SPEED(1)                                           /*!< HIGH_SPEED */
#define USB_EP0_COM_CFG_TARGET_SPEED_FULL_SPEED             USB_EP0_COM_CFG_TARGET_SPEED(2)                                           /*!< FULL_SPEED */
#define USB_EP0_COM_CFG_TARGET_SPEED_LOW_SPEED             USB_EP0_COM_CFG_TARGET_SPEED(3)                                           /*!< LOW_SPEED */

/**
  * \brief Check the USB EP0_com_cfg target_speed bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid target_speed bits.
  * \retval 1 This is a valid target_speed bits.
  */
#define IS_USB_EP0_COM_CFG_TARGET_SPEED(regval)           (\
                                     ((regval) == USB_EP0_COM_CFG_TARGET_SPEED_UNUSED              ) || \
                                     ((regval) == USB_EP0_COM_CFG_TARGET_SPEED_HIGH_SPEED          ) || \
                                     ((regval) == USB_EP0_COM_CFG_TARGET_SPEED_FULL_SPEED          ) || \
                                     ((regval) == USB_EP0_COM_CFG_TARGET_SPEED_LOW_SPEED           )  \
                                                 )

#define USB_EP0_COM_CFG_NAK_LIMIT_MASK               BITS(8,12)                                   /*!< USB EP0 COM CFG: NAK_LIMIT Bit Mask */
#define USB_EP0_COM_CFG_NAK_LIMIT_OFS                8U                                          /*!< USB EP0 COM CFG: NAK_LIMIT Bit Offset */
#define USB_EP0_COM_CFG_NAK_LIMIT(regval)            (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< USB EP0 COM CFG: NAK_LIMIT Bit Value */
#define USB_EP0_COM_CFG_RSVD_13_29                   BITS(13,29)
#define USB_EP0_COM_CFG_RX_PKT_RDY                   BIT(30)                                      /*!< Controller set this bit after a packet has been received. CPU clear it after read the packet. */
#define USB_EP0_COM_CFG_RX_PKT_RDY_OFS               30U                                          /*!< USB EP0 COM CFG: RX_PKT_RDY Bit Offset */
#define USB_EP0_COM_CFG_RX_PKT_RDY_VAL(regval)           (BIT(30) & ((uint32_t)(regval) << 30))        /*!< USB EP0 COM CFG: RX_PKT_RDY Bit Value */
#define USB_EP0_COM_CFG_TX_PKT_RDY                   BIT(31)                                      /*!< CPU set this bit after loading packet into the FIFO. It would be cleared by controller after packet has been sent. */
#define USB_EP0_COM_CFG_TX_PKT_RDY_OFS               31U                                          /*!< USB EP0 COM CFG: TX_PKT_RDY Bit Offset */
#define USB_EP0_COM_CFG_TX_PKT_RDY_VAL(regval)           (BIT(31) & ((uint32_t)(regval) << 31))        /*!< USB EP0 COM CFG: TX_PKT_RDY Bit Value */

 /* ===== USB EP0_HUB_CFG Register definition ===== */
#define USB_EP0_HUB_CFG_TARGET_FUNC_ADDR_MASK        BITS(0,6)                                   /*!< USB EP0 HUB CFG: TARGET_FUNC_ADDR Bit Mask */
#define USB_EP0_HUB_CFG_TARGET_FUNC_ADDR_OFS         0U                                          /*!< USB EP0 HUB CFG: TARGET_FUNC_ADDR Bit Offset */
#define USB_EP0_HUB_CFG_TARGET_FUNC_ADDR(regval)     (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< USB EP0 HUB CFG: TARGET_FUNC_ADDR Bit Value */
#define USB_EP0_HUB_CFG_RSVD_7_7                     BIT(7)                                      /*!< Reserved */
#define USB_EP0_HUB_CFG_HUB_PORT_MASK                BITS(8,14)                                   /*!< USB EP0 HUB CFG: HUB_PORT Bit Mask */
#define USB_EP0_HUB_CFG_HUB_PORT_OFS                 8U                                          /*!< USB EP0 HUB CFG: HUB_PORT Bit Offset */
#define USB_EP0_HUB_CFG_HUB_PORT(regval)             (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< USB EP0 HUB CFG: HUB_PORT Bit Value */
#define USB_EP0_HUB_CFG_RSVD_15_15                   BIT(15)                                      /*!< Reserved */
#define USB_EP0_HUB_CFG_HUB_ADDR_MASK                BITS(16,22)                                   /*!< USB EP0 HUB CFG: HUB_ADDR Bit Mask */
#define USB_EP0_HUB_CFG_HUB_ADDR_OFS                 16U                                          /*!< USB EP0 HUB CFG: HUB_ADDR Bit Offset */
#define USB_EP0_HUB_CFG_HUB_ADDR(regval)             (BITS(16,22) & ((uint32_t)(regval) << 16))        /*!< USB EP0 HUB CFG: HUB_ADDR Bit Value */
#define USB_EP0_HUB_CFG_MULTI_TRANS                  BIT(23)                                      /*!< Support multiple transaction. */
#define USB_EP0_HUB_CFG_MULTI_TRANS_OFS              23U                                          /*!< USB EP0 HUB CFG: MULTI_TRANS Bit Offset */
#define USB_EP0_HUB_CFG_MULTI_TRANS_VAL(regval)          (BIT(23) & ((uint32_t)(regval) << 23))        /*!< USB EP0 HUB CFG: MULTI_TRANS Bit Value */
#define USB_EP0_HUB_CFG_RSVD_24_31                   BITS(24,31)

 /* ===== USB EP0_CFG Register definition ===== */
#define USB_EP0_CFG_AUTO_CLEAR                   BIT(0)                                      /*!< Only valid when act as a peripheral. If CPU sets this bit, RxPktRdy would be automatically cleared when all data has been unloaded from the Rx FIFO. */
#define USB_EP0_CFG_AUTO_CLEAR_OFS               0U                                          /*!< USB EP0 CFG: AUTO_CLEAR Bit Offset */
#define USB_EP0_CFG_AUTO_CLEAR_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP0 CFG: AUTO_CLEAR Bit Value */
#define USB_EP0_CFG_DATA_END                     BIT(1)                                      /*!< Only valid when act as a peripheral and in the RX direction. CPU set this bit to indicate last data received in the data stage. */
#define USB_EP0_CFG_DATA_END_OFS                 1U                                          /*!< USB EP0 CFG: DATA_END Bit Offset */
#define USB_EP0_CFG_DATA_END_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP0 CFG: DATA_END Bit Value */
#define USB_EP0_CFG_SEND_NAK_NODATA              BIT(2)                                      /*!< Only valid when act as a peripheral. If CPU sets this bit, Controller send NAK in status stage when receive IN token if TxPktRdy not set. By default, the value is 0b, Controller send DATA1 in status stage when receive IN token whether TxPktRdy set or not. */
#define USB_EP0_CFG_SEND_NAK_NODATA_OFS          2U                                          /*!< USB EP0 CFG: SEND_NAK_NODATA Bit Offset */
#define USB_EP0_CFG_SEND_NAK_NODATA_VAL(regval)      (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB EP0 CFG: SEND_NAK_NODATA Bit Value */
#define USB_EP0_CFG_ST_STAGE                     BIT(3)                                      /*!< Only valid when act as a peripheral. If CPU sets this bit, Controller enter Status Stage when receive IN token.  By default, the value is 0b, CPU set this bit when receive SETUP token and found it’s device-to-host direction but transfer size is 0 byte. This bit should be set before set TxPktRdy. */
#define USB_EP0_CFG_ST_STAGE_OFS                 3U                                          /*!< USB EP0 CFG: ST_STAGE Bit Offset */
#define USB_EP0_CFG_ST_STAGE_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP0 CFG: ST_STAGE Bit Value */
#define USB_EP0_CFG_RSVD_4_7                     BITS(4,7)
#define USB_EP0_CFG_SETUP_PKT                    BIT(8)                                      /*!< Only valid when act as a host. CPU set this bit when request SETUP transaction. */
#define USB_EP0_CFG_SETUP_PKT_OFS                8U                                          /*!< USB EP0 CFG: SETUP_PKT Bit Offset */
#define USB_EP0_CFG_SETUP_PKT_VAL(regval)            (BIT(8) & ((uint32_t)(regval) << 8))        /*!< USB EP0 CFG: SETUP_PKT Bit Value */
#define USB_EP0_CFG_STATUS_PKT                   BIT(9)                                      /*!< Only valid when act as a host. The CPU sets this bit at the same time as the TxPktRdy or ReqIn bit is set, to perform a status stage transaction. */
#define USB_EP0_CFG_STATUS_PKT_OFS               9U                                          /*!< USB EP0 CFG: STATUS_PKT Bit Offset */
#define USB_EP0_CFG_STATUS_PKT_VAL(regval)           (BIT(9) & ((uint32_t)(regval) << 9))        /*!< USB EP0 CFG: STATUS_PKT Bit Value */
#define USB_EP0_CFG_RSVD_10_15                   BITS(10,15)
#define USB_EP0_CFG_MAX_PAYLOAD_MASK             BITS(16,23)                                   /*!< USB EP0 CFG: MAX_PAYLOAD Bit Mask */
#define USB_EP0_CFG_MAX_PAYLOAD_OFS              16U                                          /*!< USB EP0 CFG: MAX_PAYLOAD Bit Offset */
#define USB_EP0_CFG_MAX_PAYLOAD(regval)          (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< USB EP0 CFG: MAX_PAYLOAD Bit Value */
#define USB_EP0_CFG_RSVD_24_31                   BITS(24,31)

 /* ===== USB EP0_RX_BYTES Register definition ===== */
#define USB_EP0_RX_BYTES_RX_BYTES                     BITS(0,14)
#define USB_EP0_RX_BYTES_RSVD_15_31                   BITS(15,31)

 /* ===== USB EP0_TX_BYTES Register definition ===== */
#define USB_EP0_TX_BYTES_TX_BYTES                     BITS(0,14)
#define USB_EP0_TX_BYTES_RSVD_15_31                   BITS(15,31)

 /* ===== USB EP0_DETAIL_INT_ST Register definition ===== */
#define USB_EP0_DETAIL_INT_ST_SENT_STALL                   BIT(0)                                      /*!< Only valid when act as a peripheral. Controller has sent STALL handshake to host. This bit would be cleared after CPU read it. */
#define USB_EP0_DETAIL_INT_ST_SENT_STALL_OFS               0U                                          /*!< USB EP0 DETAIL INT ST: SENT_STALL Bit Offset */
#define USB_EP0_DETAIL_INT_ST_SENT_STALL_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP0 DETAIL INT ST: SENT_STALL Bit Value */
#define USB_EP0_DETAIL_INT_ST_RCV_STALL                    BIT(1)                                      /*!< Only valid when act as a host. Controller has received STALL handshake. This bit would be cleared after CPU clear it. */
#define USB_EP0_DETAIL_INT_ST_RCV_STALL_OFS                1U                                          /*!< USB EP0 DETAIL INT ST: RCV_STALL Bit Offset */
#define USB_EP0_DETAIL_INT_ST_RCV_STALL_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP0 DETAIL INT ST: RCV_STALL Bit Value */
#define USB_EP0_DETAIL_INT_ST_NO_RSP_ERR                   BIT(2)                                      /*!< Only valid when act as a host. This bit will be set when three attempts have been made to perform a transaction with no response from the peripheral. It would be cleared automatically after CPU read it. */
#define USB_EP0_DETAIL_INT_ST_NO_RSP_ERR_OFS               2U                                          /*!< USB EP0 DETAIL INT ST: NO_RSP_ERR Bit Offset */
#define USB_EP0_DETAIL_INT_ST_NO_RSP_ERR_VAL(regval)           (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB EP0 DETAIL INT ST: NO_RSP_ERR Bit Value */
#define USB_EP0_DETAIL_INT_ST_NAK_TIMEOUT                  BIT(3)                                      /*!< Only valid when act as a host. Controller set this bit when receive NAK for longer than the time configured in NAKLimit. It would be cleared automatically after CPU read it. */
#define USB_EP0_DETAIL_INT_ST_NAK_TIMEOUT_OFS              3U                                          /*!< USB EP0 DETAIL INT ST: NAK_TIMEOUT Bit Offset */
#define USB_EP0_DETAIL_INT_ST_NAK_TIMEOUT_VAL(regval)          (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP0 DETAIL INT ST: NAK_TIMEOUT Bit Value */
#define USB_EP0_DETAIL_INT_ST_RSVD_4_4                     BIT(4)                                      /*!< Reserved */
#define USB_EP0_DETAIL_INT_ST_SPLIT_EP_HALTED              BIT(5)                                      /*!< Only valid when act as a host in split transaction.  Peripheral endpoint halted. */
#define USB_EP0_DETAIL_INT_ST_SPLIT_EP_HALTED_OFS          5U                                          /*!< USB EP0 DETAIL INT ST: SPLIT_EP_HALTED Bit Offset */
#define USB_EP0_DETAIL_INT_ST_SPLIT_EP_HALTED_VAL(regval)      (BIT(5) & ((uint32_t)(regval) << 5))        /*!< USB EP0 DETAIL INT ST: SPLIT_EP_HALTED Bit Value */
#define USB_EP0_DETAIL_INT_ST_RSVD_6_19                    BITS(6,19)
#define USB_EP0_DETAIL_INT_ST_SET_RX_PKTRDY                BIT(20)                                      /*!< Controller set this bit after a packet has been received. CPU clear it after read the packet. */
#define USB_EP0_DETAIL_INT_ST_SET_RX_PKTRDY_OFS            20U                                          /*!< USB EP0 DETAIL INT ST: SET_RX_PKTRDY Bit Offset */
#define USB_EP0_DETAIL_INT_ST_SET_RX_PKTRDY_VAL(regval)        (BIT(20) & ((uint32_t)(regval) << 20))        /*!< USB EP0 DETAIL INT ST: SET_RX_PKTRDY Bit Value */
#define USB_EP0_DETAIL_INT_ST_RXFIFO_UNDERFLOW             BIT(21)                                      /*!< RX FIFO is underflow. */
#define USB_EP0_DETAIL_INT_ST_RXFIFO_UNDERFLOW_OFS         21U                                          /*!< USB EP0 DETAIL INT ST: RXFIFO_UNDERFLOW Bit Offset */
#define USB_EP0_DETAIL_INT_ST_RXFIFO_UNDERFLOW_VAL(regval)     (BIT(21) & ((uint32_t)(regval) << 21))        /*!< USB EP0 DETAIL INT ST: RXFIFO_UNDERFLOW Bit Value */
#define USB_EP0_DETAIL_INT_ST_RSVD_22_25                   BITS(22,25)
#define USB_EP0_DETAIL_INT_ST_DATA_NOT_RDY                 BIT(26)                                      /*!< Only valid when act as peripheral and in TX direction. Controller set this bit if a IN token received but TxPktRdy not set. CPU could write zero to clear it. */
#define USB_EP0_DETAIL_INT_ST_DATA_NOT_RDY_OFS             26U                                          /*!< USB EP0 DETAIL INT ST: DATA_NOT_RDY Bit Offset */
#define USB_EP0_DETAIL_INT_ST_DATA_NOT_RDY_VAL(regval)         (BIT(26) & ((uint32_t)(regval) << 26))        /*!< USB EP0 DETAIL INT ST: DATA_NOT_RDY Bit Value */
#define USB_EP0_DETAIL_INT_ST_TXFIFO_OVRFLOW               BIT(27)                                      /*!< TX FIFO is overflow because CPU write more data than the FIFO could get. */
#define USB_EP0_DETAIL_INT_ST_TXFIFO_OVRFLOW_OFS           27U                                          /*!< USB EP0 DETAIL INT ST: TXFIFO_OVRFLOW Bit Offset */
#define USB_EP0_DETAIL_INT_ST_TXFIFO_OVRFLOW_VAL(regval)       (BIT(27) & ((uint32_t)(regval) << 27))        /*!< USB EP0 DETAIL INT ST: TXFIFO_OVRFLOW Bit Value */
#define USB_EP0_DETAIL_INT_ST_CLR_TX_PKTRDY                BIT(28)                                      /*!< Controller would set it after unload all packets from FIFO. */
#define USB_EP0_DETAIL_INT_ST_CLR_TX_PKTRDY_OFS            28U                                          /*!< USB EP0 DETAIL INT ST: CLR_TX_PKTRDY Bit Offset */
#define USB_EP0_DETAIL_INT_ST_CLR_TX_PKTRDY_VAL(regval)        (BIT(28) & ((uint32_t)(regval) << 28))        /*!< USB EP0 DETAIL INT ST: CLR_TX_PKTRDY Bit Value */
#define USB_EP0_DETAIL_INT_ST_CTRL_TRAN_ERR                BIT(29)                                      /*!< Only valid when act as a peripheral. There are some errors in the enumeration process. */
#define USB_EP0_DETAIL_INT_ST_CTRL_TRAN_ERR_OFS            29U                                          /*!< USB EP0 DETAIL INT ST: CTRL_TRAN_ERR Bit Offset */
#define USB_EP0_DETAIL_INT_ST_CTRL_TRAN_ERR_VAL(regval)        (BIT(29) & ((uint32_t)(regval) << 29))        /*!< USB EP0 DETAIL INT ST: CTRL_TRAN_ERR Bit Value */
#define USB_EP0_DETAIL_INT_ST_CTRL_STATUS_END              BIT(30)                                      /*!< Only valid for EP0 when act as a peripheral. Status stage end. */
#define USB_EP0_DETAIL_INT_ST_CTRL_STATUS_END_OFS          30U                                          /*!< USB EP0 DETAIL INT ST: CTRL_STATUS_END Bit Offset */
#define USB_EP0_DETAIL_INT_ST_CTRL_STATUS_END_VAL(regval)      (BIT(30) & ((uint32_t)(regval) << 30))        /*!< USB EP0 DETAIL INT ST: CTRL_STATUS_END Bit Value */
#define USB_EP0_DETAIL_INT_ST_RSVD_31_31                   BIT(31)                                      /*!< Reserved */

 /* ===== USB EP0_DETAIL_INT_EN Register definition ===== */
#define USB_EP0_DETAIL_INT_EN_SENT_STALL                   BIT(0)                                      /*!< Stall token has been sent interrupt enable. */
#define USB_EP0_DETAIL_INT_EN_SENT_STALL_OFS               0U                                          /*!< USB EP0 DETAIL INT EN: SENT_STALL Bit Offset */
#define USB_EP0_DETAIL_INT_EN_SENT_STALL_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP0 DETAIL INT EN: SENT_STALL Bit Value */
#define USB_EP0_DETAIL_INT_EN_RCV_STALL                    BIT(1)                                      /*!< Receive STALL interrupt enable. */
#define USB_EP0_DETAIL_INT_EN_RCV_STALL_OFS                1U                                          /*!< USB EP0 DETAIL INT EN: RCV_STALL Bit Offset */
#define USB_EP0_DETAIL_INT_EN_RCV_STALL_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP0 DETAIL INT EN: RCV_STALL Bit Value */
#define USB_EP0_DETAIL_INT_EN_NO_RSP_ERR                   BIT(2)                                      /*!< No response error interrupt enable. */
#define USB_EP0_DETAIL_INT_EN_NO_RSP_ERR_OFS               2U                                          /*!< USB EP0 DETAIL INT EN: NO_RSP_ERR Bit Offset */
#define USB_EP0_DETAIL_INT_EN_NO_RSP_ERR_VAL(regval)           (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB EP0 DETAIL INT EN: NO_RSP_ERR Bit Value */
#define USB_EP0_DETAIL_INT_EN_NAK_TIMEOUT                  BIT(3)                                      /*!< Receive NAK timeout interrupt enable. */
#define USB_EP0_DETAIL_INT_EN_NAK_TIMEOUT_OFS              3U                                          /*!< USB EP0 DETAIL INT EN: NAK_TIMEOUT Bit Offset */
#define USB_EP0_DETAIL_INT_EN_NAK_TIMEOUT_VAL(regval)          (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP0 DETAIL INT EN: NAK_TIMEOUT Bit Value */
#define USB_EP0_DETAIL_INT_EN_RSVD_4_4                     BIT(4)                                      /*!< Reserved */
#define USB_EP0_DETAIL_INT_EN_SPLIT_EP_HALTED              BIT(5)                                      /*!< Endpoint halted interrupt enable. */
#define USB_EP0_DETAIL_INT_EN_SPLIT_EP_HALTED_OFS          5U                                          /*!< USB EP0 DETAIL INT EN: SPLIT_EP_HALTED Bit Offset */
#define USB_EP0_DETAIL_INT_EN_SPLIT_EP_HALTED_VAL(regval)      (BIT(5) & ((uint32_t)(regval) << 5))        /*!< USB EP0 DETAIL INT EN: SPLIT_EP_HALTED Bit Value */
#define USB_EP0_DETAIL_INT_EN_RSVD_6_19                    BITS(6,19)
#define USB_EP0_DETAIL_INT_EN_SET_RX_PKTRDY                BIT(20)                                      /*!< Set RxPktRdy interrupt enable. */
#define USB_EP0_DETAIL_INT_EN_SET_RX_PKTRDY_OFS            20U                                          /*!< USB EP0 DETAIL INT EN: SET_RX_PKTRDY Bit Offset */
#define USB_EP0_DETAIL_INT_EN_SET_RX_PKTRDY_VAL(regval)        (BIT(20) & ((uint32_t)(regval) << 20))        /*!< USB EP0 DETAIL INT EN: SET_RX_PKTRDY Bit Value */
#define USB_EP0_DETAIL_INT_EN_RXFIFO_UNDERFLOW             BIT(21)                                      /*!< RX FIFO underflow interrupt enable. */
#define USB_EP0_DETAIL_INT_EN_RXFIFO_UNDERFLOW_OFS         21U                                          /*!< USB EP0 DETAIL INT EN: RXFIFO_UNDERFLOW Bit Offset */
#define USB_EP0_DETAIL_INT_EN_RXFIFO_UNDERFLOW_VAL(regval)     (BIT(21) & ((uint32_t)(regval) << 21))        /*!< USB EP0 DETAIL INT EN: RXFIFO_UNDERFLOW Bit Value */
#define USB_EP0_DETAIL_INT_EN_RSVD_22_25                   BITS(22,25)
#define USB_EP0_DETAIL_INT_EN_DATA_NOT_RDY                 BIT(26)                                      /*!< Data not ready when receive IN token interrupt enable. */
#define USB_EP0_DETAIL_INT_EN_DATA_NOT_RDY_OFS             26U                                          /*!< USB EP0 DETAIL INT EN: DATA_NOT_RDY Bit Offset */
#define USB_EP0_DETAIL_INT_EN_DATA_NOT_RDY_VAL(regval)         (BIT(26) & ((uint32_t)(regval) << 26))        /*!< USB EP0 DETAIL INT EN: DATA_NOT_RDY Bit Value */
#define USB_EP0_DETAIL_INT_EN_TXFIFO_OVRFLOW               BIT(27)                                      /*!< TX FIFO overflow interrupt enable. */
#define USB_EP0_DETAIL_INT_EN_TXFIFO_OVRFLOW_OFS           27U                                          /*!< USB EP0 DETAIL INT EN: TXFIFO_OVRFLOW Bit Offset */
#define USB_EP0_DETAIL_INT_EN_TXFIFO_OVRFLOW_VAL(regval)       (BIT(27) & ((uint32_t)(regval) << 27))        /*!< USB EP0 DETAIL INT EN: TXFIFO_OVRFLOW Bit Value */
#define USB_EP0_DETAIL_INT_EN_CLR_TX_PKTRDY                BIT(28)                                      /*!< Clear TxPktRdy interrupt enable. */
#define USB_EP0_DETAIL_INT_EN_CLR_TX_PKTRDY_OFS            28U                                          /*!< USB EP0 DETAIL INT EN: CLR_TX_PKTRDY Bit Offset */
#define USB_EP0_DETAIL_INT_EN_CLR_TX_PKTRDY_VAL(regval)        (BIT(28) & ((uint32_t)(regval) << 28))        /*!< USB EP0 DETAIL INT EN: CLR_TX_PKTRDY Bit Value */
#define USB_EP0_DETAIL_INT_EN_CTRL_TRAN_ERR                BIT(29)                                      /*!< Transaction error interrupt enable. */
#define USB_EP0_DETAIL_INT_EN_CTRL_TRAN_ERR_OFS            29U                                          /*!< USB EP0 DETAIL INT EN: CTRL_TRAN_ERR Bit Offset */
#define USB_EP0_DETAIL_INT_EN_CTRL_TRAN_ERR_VAL(regval)        (BIT(29) & ((uint32_t)(regval) << 29))        /*!< USB EP0 DETAIL INT EN: CTRL_TRAN_ERR Bit Value */
#define USB_EP0_DETAIL_INT_EN_STATUS_END                   BIT(30)                                      /*!< Status stage end interrupt enable. */
#define USB_EP0_DETAIL_INT_EN_STATUS_END_OFS               30U                                          /*!< USB EP0 DETAIL INT EN: STATUS_END Bit Offset */
#define USB_EP0_DETAIL_INT_EN_STATUS_END_VAL(regval)           (BIT(30) & ((uint32_t)(regval) << 30))        /*!< USB EP0 DETAIL INT EN: STATUS_END Bit Value */
#define USB_EP0_DETAIL_INT_EN_RSVD_31_31                   BIT(31)                                      /*!< Reserved */

 /* ===== USB EP1_FIFO_ENTRY Register definition ===== */
#define USB_EP1_FIFO_ENTRY_EP_FIFO_ENTRY_MASK           BITS(0,31)                                   /*!< USB EP1 FIFO ENTRY: EP_FIFO_ENTRY Bit Mask */
#define USB_EP1_FIFO_ENTRY_EP_FIFO_ENTRY_OFS            0U                                          /*!< USB EP1 FIFO ENTRY: EP_FIFO_ENTRY Bit Offset */
#define USB_EP1_FIFO_ENTRY_EP_FIFO_ENTRY(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< USB EP1 FIFO ENTRY: EP_FIFO_ENTRY Bit Value */

 /* ===== USB EP1_FIFO_SIZE_ADDR Register definition ===== */
#define USB_EP1_FIFO_SIZE_ADDR_FIFO_SIZE_MASK               BITS(0,3)                                   /*!< USB EP1 FIFO SIZE ADDR: FIFO_SIZE Bit Mask */
#define USB_EP1_FIFO_SIZE_ADDR_FIFO_SIZE_OFS                0U                                          /*!< USB EP1 FIFO SIZE ADDR: FIFO_SIZE Bit Offset */
#define USB_EP1_FIFO_SIZE_ADDR_FIFO_SIZE(regval)            (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< USB EP1 FIFO SIZE ADDR: FIFO_SIZE Bit Value */
#define USB_EP1_FIFO_SIZE_ADDR_FIFO_START_ADDR_MASK         BITS(4,14)                                   /*!< USB EP1 FIFO SIZE ADDR: FIFO_START_ADDR Bit Mask */
#define USB_EP1_FIFO_SIZE_ADDR_FIFO_START_ADDR_OFS          4U                                          /*!< USB EP1 FIFO SIZE ADDR: FIFO_START_ADDR Bit Offset */
#define USB_EP1_FIFO_SIZE_ADDR_FIFO_START_ADDR(regval)      (BITS(4,14) & ((uint32_t)(regval) << 4))        /*!< USB EP1 FIFO SIZE ADDR: FIFO_START_ADDR Bit Value */
#define USB_EP1_FIFO_SIZE_ADDR_RSVD_15_30                   BITS(15,30)
#define USB_EP1_FIFO_SIZE_ADDR_FLUSH_FIFO                   BIT(31)                                      /*!< Flush FIFO for EP. It would be cleared automatically after CPU set it. */
#define USB_EP1_FIFO_SIZE_ADDR_FLUSH_FIFO_OFS               31U                                          /*!< USB EP1 FIFO SIZE ADDR: FLUSH_FIFO Bit Offset */
#define USB_EP1_FIFO_SIZE_ADDR_FLUSH_FIFO_VAL(regval)           (BIT(31) & ((uint32_t)(regval) << 31))        /*!< USB EP1 FIFO SIZE ADDR: FLUSH_FIFO Bit Value */

 /* ===== USB EP1_COM_CFG Register definition ===== */
#define USB_EP1_COM_CFG_CLR_ERR_CNT_RCV_NAK          BIT(0)                                      /*!< Clear error count after receive NAK when in HUB split transaction. */
#define USB_EP1_COM_CFG_CLR_ERR_CNT_RCV_NAK_OFS      0U                                          /*!< USB EP1 COM CFG: CLR_ERR_CNT_RCV_NAK Bit Offset */
#define USB_EP1_COM_CFG_CLR_ERR_CNT_RCV_NAK_VAL(regval)  (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP1 COM CFG: CLR_ERR_CNT_RCV_NAK Bit Value */
#define USB_EP1_COM_CFG_SEND_STALL                   BIT(1)                                      /*!< Only valid when act as a peripheral. CPU set this bit to send a STALL handshake to host. After STALL handshake has been sent, this bit would be cleared. */
#define USB_EP1_COM_CFG_SEND_STALL_OFS               1U                                          /*!< USB EP1 COM CFG: SEND_STALL Bit Offset */
#define USB_EP1_COM_CFG_SEND_STALL_VAL(regval)           (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP1 COM CFG: SEND_STALL Bit Value */
#define USB_EP1_COM_CFG_RSVD_2_2                     BIT(2)                                      /*!< Reserved */
#define USB_EP1_COM_CFG_DIS_PING                     BIT(3)                                      /*!< Only valid when act as a host. CPU set this bit to instruct controller not issue PING tokens in the transaction. */
#define USB_EP1_COM_CFG_DIS_PING_OFS                 3U                                          /*!< USB EP1 COM CFG: DIS_PING Bit Offset */
#define USB_EP1_COM_CFG_DIS_PING_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP1 COM CFG: DIS_PING Bit Value */
#define USB_EP1_COM_CFG_REQ_IN                       BIT(4)                                      /*!< Only valid when act as a host. CPU set this bit to request IN transaction. It is cleared when RxPktRdy is set. */
#define USB_EP1_COM_CFG_REQ_IN_OFS                   4U                                          /*!< USB EP1 COM CFG: REQ_IN Bit Offset */
#define USB_EP1_COM_CFG_REQ_IN_VAL(regval)               (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP1 COM CFG: REQ_IN Bit Value */
#define USB_EP1_COM_CFG_RSVD_5_5                     BIT(5)                                      /*!< Reserved */
#define USB_EP1_COM_CFG_TARGET_SPEED_MASK            BITS(6,7)                                   /*!< USB EP1 COM CFG: TARGET_SPEED Bit Mask */
#define USB_EP1_COM_CFG_TARGET_SPEED_OFS             6U                                          /*!< USB EP1 COM CFG: TARGET_SPEED Bit Offset */
#define USB_EP1_COM_CFG_TARGET_SPEED(regval)         (BITS(6,7) & ((uint32_t)(regval) << 6))        /*!< USB EP1 COM CFG: TARGET_SPEED Bit Value */
#define USB_EP1_COM_CFG_TARGET_SPEED_UNUSED               USB_EP1_COM_CFG_TARGET_SPEED(0)                                           /*!< UNUSED */
#define USB_EP1_COM_CFG_TARGET_SPEED_HIGH_SPEED             USB_EP1_COM_CFG_TARGET_SPEED(1)                                           /*!< HIGH_SPEED */
#define USB_EP1_COM_CFG_TARGET_SPEED_FULL_SPEED             USB_EP1_COM_CFG_TARGET_SPEED(2)                                           /*!< FULL_SPEED */
#define USB_EP1_COM_CFG_TARGET_SPEED_LOW_SPEED             USB_EP1_COM_CFG_TARGET_SPEED(3)                                           /*!< LOW_SPEED */

/**
  * \brief Check the USB ep1_com_cfg target_speed bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid target_speed bits.
  * \retval 1 This is a valid target_speed bits.
  */
#define IS_USB_EP1_COM_CFG_TARGET_SPEED(regval)           (\
                                     ((regval) == USB_EP1_COM_CFG_TARGET_SPEED_UNUSED              ) || \
                                     ((regval) == USB_EP1_COM_CFG_TARGET_SPEED_HIGH_SPEED          ) || \
                                     ((regval) == USB_EP1_COM_CFG_TARGET_SPEED_FULL_SPEED          ) || \
                                     ((regval) == USB_EP1_COM_CFG_TARGET_SPEED_LOW_SPEED           )  \
                                                 )

#define USB_EP1_COM_CFG_NAK_LIMIT_MASK               BITS(8,12)                                   /*!< USB EP1 COM CFG: NAK_LIMIT Bit Mask */
#define USB_EP1_COM_CFG_NAK_LIMIT_OFS                8U                                          /*!< USB EP1 COM CFG: NAK_LIMIT Bit Offset */
#define USB_EP1_COM_CFG_NAK_LIMIT(regval)            (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< USB EP1 COM CFG: NAK_LIMIT Bit Value */
#define USB_EP1_COM_CFG_RSVD_13_29                   BITS(13,29)
#define USB_EP1_COM_CFG_RX_PKT_RDY                   BIT(30)                                      /*!< Controller set this bit after a packet has been received. CPU clear it after read the packet. */
#define USB_EP1_COM_CFG_RX_PKT_RDY_OFS               30U                                          /*!< USB EP1 COM CFG: RX_PKT_RDY Bit Offset */
#define USB_EP1_COM_CFG_RX_PKT_RDY_VAL(regval)           (BIT(30) & ((uint32_t)(regval) << 30))        /*!< USB EP1 COM CFG: RX_PKT_RDY Bit Value */
#define USB_EP1_COM_CFG_TX_PKT_RDY                   BIT(31)                                      /*!< CPU set this bit after loading packet into the FIFO. It would be cleared by controller after packet has been sent. */
#define USB_EP1_COM_CFG_TX_PKT_RDY_OFS               31U                                          /*!< USB EP1 COM CFG: TX_PKT_RDY Bit Offset */
#define USB_EP1_COM_CFG_TX_PKT_RDY_VAL(regval)           (BIT(31) & ((uint32_t)(regval) << 31))        /*!< USB EP1 COM CFG: TX_PKT_RDY Bit Value */

 /* ===== USB EP1_HUB_CFG Register definition ===== */
#define USB_EP1_HUB_CFG_TARGET_FUNC_ADDR_MASK        BITS(0,6)                                   /*!< USB EP1 HUB CFG: TARGET_FUNC_ADDR Bit Mask */
#define USB_EP1_HUB_CFG_TARGET_FUNC_ADDR_OFS         0U                                          /*!< USB EP1 HUB CFG: TARGET_FUNC_ADDR Bit Offset */
#define USB_EP1_HUB_CFG_TARGET_FUNC_ADDR(regval)     (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< USB EP1 HUB CFG: TARGET_FUNC_ADDR Bit Value */
#define USB_EP1_HUB_CFG_RSVD_7_7                     BIT(7)                                      /*!< Reserved */
#define USB_EP1_HUB_CFG_HUB_PORT_MASK                BITS(8,14)                                   /*!< USB EP1 HUB CFG: HUB_PORT Bit Mask */
#define USB_EP1_HUB_CFG_HUB_PORT_OFS                 8U                                          /*!< USB EP1 HUB CFG: HUB_PORT Bit Offset */
#define USB_EP1_HUB_CFG_HUB_PORT(regval)             (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< USB EP1 HUB CFG: HUB_PORT Bit Value */
#define USB_EP1_HUB_CFG_RSVD_15_15                   BIT(15)                                      /*!< Reserved */
#define USB_EP1_HUB_CFG_HUB_ADDR_MASK                BITS(16,22)                                   /*!< USB EP1 HUB CFG: HUB_ADDR Bit Mask */
#define USB_EP1_HUB_CFG_HUB_ADDR_OFS                 16U                                          /*!< USB EP1 HUB CFG: HUB_ADDR Bit Offset */
#define USB_EP1_HUB_CFG_HUB_ADDR(regval)             (BITS(16,22) & ((uint32_t)(regval) << 16))        /*!< USB EP1 HUB CFG: HUB_ADDR Bit Value */
#define USB_EP1_HUB_CFG_MULTI_TRANS                  BIT(23)                                      /*!< Support multiple transaction. */
#define USB_EP1_HUB_CFG_MULTI_TRANS_OFS              23U                                          /*!< USB EP1 HUB CFG: MULTI_TRANS Bit Offset */
#define USB_EP1_HUB_CFG_MULTI_TRANS_VAL(regval)          (BIT(23) & ((uint32_t)(regval) << 23))        /*!< USB EP1 HUB CFG: MULTI_TRANS Bit Value */
#define USB_EP1_HUB_CFG_RSVD_24_31                   BITS(24,31)

 /* ===== USB EP1_CFG Register definition ===== */
#define USB_EP1_CFG_RSVD_0_0                     BIT(0)                                      /*!< Reserved */
#define USB_EP1_CFG_DIS_NYET                     BIT(1)                                      /*!< Only valid when act as peripheral and in RX direction. Disable send NYET handshake to host. Only valid in full-speed or low-speed mode, or Interrupt endpoints in high-speed mode. */
#define USB_EP1_CFG_DIS_NYET_OFS                 1U                                          /*!< USB EP1 CFG: DIS_NYET Bit Offset */
#define USB_EP1_CFG_DIS_NYET_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP1 CFG: DIS_NYET Bit Value */
#define USB_EP1_CFG_TRANS_AT_Y7                  BIT(2)                                      /*!< Only valid when act as host and in TX direction when perform hub split periodical transaction. Begin the hub split Isochronous or Interrupt transaction at the 7th micro frame. */
#define USB_EP1_CFG_TRANS_AT_Y7_OFS              2U                                          /*!< USB EP1 CFG: TRANS_AT_Y7 Bit Offset */
#define USB_EP1_CFG_TRANS_AT_Y7_VAL(regval)          (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB EP1 CFG: TRANS_AT_Y7 Bit Value */
#define USB_EP1_CFG_CARETTNUM                    BIT(3)                                      /*!< Only valid when act as host and in TX direction when perform hub split periodical transaction. In each micro frame, only add a new EP for transaction with the same TTNum. */
#define USB_EP1_CFG_CARETTNUM_OFS                3U                                          /*!< USB EP1 CFG: CARETTNUM Bit Offset */
#define USB_EP1_CFG_CARETTNUM_VAL(regval)            (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP1 CFG: CARETTNUM Bit Value */
#define USB_EP1_CFG_SEND_GET_ALLPKTS             BIT(4)                                      /*!< Send all packets in the EP FIFO after TxPktRdy has been set when act as TX. Or get packets with the number of TXRX_MAX_NUM and then set RxPktRdy interrupt when act as RX.  Only valid in Isochronous or Interrupt transaction. */
#define USB_EP1_CFG_SEND_GET_ALLPKTS_OFS         4U                                          /*!< USB EP1 CFG: SEND_GET_ALLPKTS Bit Offset */
#define USB_EP1_CFG_SEND_GET_ALLPKTS_VAL(regval)     (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP1 CFG: SEND_GET_ALLPKTS Bit Value */
#define USB_EP1_CFG_RSVD_5_7                     BITS(5,7)
#define USB_EP1_CFG_AUTO_REQ                     BIT(8)                                      /*!< Only valid when act as host and in RX direction. If the CPU sets this bit, the ReqIn bit will be automatically set when the RxPktRdy bit is cleared. Note: This bit is automatically cleared when a short packet is received */
#define USB_EP1_CFG_AUTO_REQ_OFS                 8U                                          /*!< USB EP1 CFG: AUTO_REQ Bit Offset */
#define USB_EP1_CFG_AUTO_REQ_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< USB EP1 CFG: AUTO_REQ Bit Value */
#define USB_EP1_CFG_RSVD_9_18                    BITS(9,18)
#define USB_EP1_CFG_AUTO_CLEAR                   BIT(19)                                      /*!< Only valid when work in RX direction and Bulk mode If CPU sets this bit, RxPktRdy would be automatically cleared when data of the maximum packet size is unloaded from the Rx FIFO. If a packet of less than the maximum packet size is unloaded, then RxPktRdy need to be cleared manually. Note: Should not be set for either high-bandwidth Isochronous or Interrupt endpoints. */
#define USB_EP1_CFG_AUTO_CLEAR_OFS               19U                                          /*!< USB EP1 CFG: AUTO_CLEAR Bit Offset */
#define USB_EP1_CFG_AUTO_CLEAR_VAL(regval)           (BIT(19) & ((uint32_t)(regval) << 19))        /*!< USB EP1 CFG: AUTO_CLEAR Bit Value */
#define USB_EP1_CFG_RX_FIFO_FULL                 BIT(20)                                      /*!< Only valid when work in RX direction. Controller set this bit when RX FIFO not available to receive one packet. */
#define USB_EP1_CFG_TX_FIFO_FULL                 BIT(21)                                      /*!< Only valid when work in TX direction. Controller set this bit when TX FIFO not available to receive one packet. */
#define USB_EP1_CFG_RSVD_22_23                   BITS(22,23)
#define USB_EP1_CFG_FORCE_DATA_TOG               BIT(24)                                      /*!< Only valid when work in TX direction. CPU set this bit to force endpoint data toggle to switch, regardless whether ACK received or not. This bit would be set usually in Isochronous mode. */
#define USB_EP1_CFG_FORCE_DATA_TOG_OFS           24U                                          /*!< USB EP1 CFG: FORCE_DATA_TOG Bit Offset */
#define USB_EP1_CFG_FORCE_DATA_TOG_VAL(regval)       (BIT(24) & ((uint32_t)(regval) << 24))        /*!< USB EP1 CFG: FORCE_DATA_TOG Bit Value */
#define USB_EP1_CFG_ONE_PKT_AVAIL                BIT(25)                                      /*!< Only valid when act as peripheral. At least one maximum sized packet in TX FIFO. */
#define USB_EP1_CFG_AUTO_SET                     BIT(26)                                      /*!< Only valid when work in TX direction. If CPU sets this bit, TxPktRdy would be automatically set when data of the maximum packet size is loaded into the TX FIFO. If a packet of less than the maximum packet size is loaded, then TxPktRdy need to be set manually. Note: Should not be set for either high-bandwidth Isochronous or Interrupt endpoints. */
#define USB_EP1_CFG_AUTO_SET_OFS                 26U                                          /*!< USB EP1 CFG: AUTO_SET Bit Offset */
#define USB_EP1_CFG_AUTO_SET_VAL(regval)             (BIT(26) & ((uint32_t)(regval) << 26))        /*!< USB EP1 CFG: AUTO_SET Bit Value */
#define USB_EP1_CFG_ISO_MODE                     BIT(27)                                      /*!< Only valid when act as peripheral. CPU set this endpoint in Isochronous Mode. */
#define USB_EP1_CFG_ISO_MODE_OFS                 27U                                          /*!< USB EP1 CFG: ISO_MODE Bit Offset */
#define USB_EP1_CFG_ISO_MODE_VAL(regval)             (BIT(27) & ((uint32_t)(regval) << 27))        /*!< USB EP1 CFG: ISO_MODE Bit Value */
#define USB_EP1_CFG_CLR_DATA_TOG                 BIT(28)                                      /*!< CPU set this bit to reset endpoint data toggle to 0. Controller would clear it after reset data toggle. */
#define USB_EP1_CFG_CLR_DATA_TOG_OFS             28U                                          /*!< USB EP1 CFG: CLR_DATA_TOG Bit Offset */
#define USB_EP1_CFG_CLR_DATA_TOG_VAL(regval)         (BIT(28) & ((uint32_t)(regval) << 28))        /*!< USB EP1 CFG: CLR_DATA_TOG Bit Value */
#define USB_EP1_CFG_RSVD_29_30                   BITS(29,30)
#define USB_EP1_CFG_ACT_RX                       BIT(31)                                      /*!< Direction of this endpoint: - 1'b0: TX - 1'b1: RX */
#define USB_EP1_CFG_ACT_RX_OFS                   31U                                          /*!< USB EP1 CFG: ACT_RX Bit Offset */
#define USB_EP1_CFG_ACT_RX_VAL(regval)               (BIT(31) & ((uint32_t)(regval) << 31))        /*!< USB EP1 CFG: ACT_RX Bit Value */
#define USB_EP1_CFG_ACT_RX_TX                         0x0UL                                             /*!< TX */
#define USB_EP1_CFG_ACT_RX_RX                         BIT(31)                                                  /*!< RX */

/**
  * \brief Check the USB ep1_cfg act_rx bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid act_rx bit.
  * \retval 1 This is a valid act_rx bit.
  */
#define IS_USB_EP1_CFG_ACT_RX(regval)                 (\
                                           ((regval) == USB_EP1_CFG_ACT_RX_TX                  ) || \
                                           ((regval) == USB_EP1_CFG_ACT_RX_RX                  )  \
                                                 )

 /* ===== USB EP1_REQ_PKT_CNT Register definition ===== */
#define USB_EP1_REQ_PKT_CNT_REQ_PKT_COUNT_MASK           BITS(0,15)                                   /*!< USB EP1 REQ PKT CNT: REQ_PKT_COUNT Bit Mask */
#define USB_EP1_REQ_PKT_CNT_REQ_PKT_COUNT_OFS            0U                                          /*!< USB EP1 REQ PKT CNT: REQ_PKT_COUNT Bit Offset */
#define USB_EP1_REQ_PKT_CNT_REQ_PKT_COUNT(regval)        (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< USB EP1 REQ PKT CNT: REQ_PKT_COUNT Bit Value */
#define USB_EP1_REQ_PKT_CNT_RSVD_16_31                   BITS(16,31)

 /* ===== USB EP1_EPX_TRAN Register definition ===== */
#define USB_EP1_EPX_TRAN_TXRX_MAX_PLD_MASK            BITS(0,10)                                   /*!< USB EP1 EPX TRAN: TXRX_MAX_PLD Bit Mask */
#define USB_EP1_EPX_TRAN_TXRX_MAX_PLD_OFS             0U                                          /*!< USB EP1 EPX TRAN: TXRX_MAX_PLD Bit Offset */
#define USB_EP1_EPX_TRAN_TXRX_MAX_PLD(regval)         (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< USB EP1 EPX TRAN: TXRX_MAX_PLD Bit Value */
#define USB_EP1_EPX_TRAN_RSVD_11_11                   BIT(11)                                      /*!< Reserved */
#define USB_EP1_EPX_TRAN_TXRX_MAX_NUM_MASK            BITS(12,13)                                   /*!< USB EP1 EPX TRAN: TXRX_MAX_NUM Bit Mask */
#define USB_EP1_EPX_TRAN_TXRX_MAX_NUM_OFS             12U                                          /*!< USB EP1 EPX TRAN: TXRX_MAX_NUM Bit Offset */
#define USB_EP1_EPX_TRAN_TXRX_MAX_NUM(regval)         (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< USB EP1 EPX TRAN: TXRX_MAX_NUM Bit Value */
#define USB_EP1_EPX_TRAN_RSVD_14_15                   BITS(14,15)
#define USB_EP1_EPX_TRAN_TXRX_PRTCL_MASK              BITS(16,17)                                   /*!< USB EP1 EPX TRAN: TXRX_PRTCL Bit Mask */
#define USB_EP1_EPX_TRAN_TXRX_PRTCL_OFS               16U                                          /*!< USB EP1 EPX TRAN: TXRX_PRTCL Bit Offset */
#define USB_EP1_EPX_TRAN_TXRX_PRTCL(regval)           (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< USB EP1 EPX TRAN: TXRX_PRTCL Bit Value */
#define USB_EP1_EPX_TRAN_TXRX_PRTCL_UNUSED                 USB_EP1_EPX_TRAN_TXRX_PRTCL(0)                                          /*!< UNUSED */
#define USB_EP1_EPX_TRAN_TXRX_PRTCL_ISOCHRONOUS             USB_EP1_EPX_TRAN_TXRX_PRTCL(1)                                          /*!< ISOCHRONOUS */
#define USB_EP1_EPX_TRAN_TXRX_PRTCL_BULK                   USB_EP1_EPX_TRAN_TXRX_PRTCL(2)                                          /*!< BULK */
#define USB_EP1_EPX_TRAN_TXRX_PRTCL_INTERRUPT              USB_EP1_EPX_TRAN_TXRX_PRTCL(3)                                          /*!< INTERRUPT */

/**
  * \brief Check the USB ep1_epx_tran txrx_prtcl bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid txrx_prtcl bits.
  * \retval 1 This is a valid txrx_prtcl bits.
  */
#define IS_USB_EP1_EPX_TRAN_TXRX_PRTCL(regval)             (\
                                       ((regval) == USB_EP1_EPX_TRAN_TXRX_PRTCL_UNUSED              ) || \
                                       ((regval) == USB_EP1_EPX_TRAN_TXRX_PRTCL_ISOCHRONOUS         ) || \
                                       ((regval) == USB_EP1_EPX_TRAN_TXRX_PRTCL_BULK                ) || \
                                       ((regval) == USB_EP1_EPX_TRAN_TXRX_PRTCL_INTERRUPT           )  \
                                                 )

#define USB_EP1_EPX_TRAN_RSVD_18_19                   BITS(18,19)
#define USB_EP1_EPX_TRAN_TXRX_EP_MASK                 BITS(20,23)                                   /*!< USB EP1 EPX TRAN: TXRX_EP Bit Mask */
#define USB_EP1_EPX_TRAN_TXRX_EP_OFS                  20U                                          /*!< USB EP1 EPX TRAN: TXRX_EP Bit Offset */
#define USB_EP1_EPX_TRAN_TXRX_EP(regval)              (BITS(20,23) & ((uint32_t)(regval) << 20))        /*!< USB EP1 EPX TRAN: TXRX_EP Bit Value */
#define USB_EP1_EPX_TRAN_TXRX_INTVAL_MASK             BITS(24,31)                                   /*!< USB EP1 EPX TRAN: TXRX_INTVAL Bit Mask */
#define USB_EP1_EPX_TRAN_TXRX_INTVAL_OFS              24U                                          /*!< USB EP1 EPX TRAN: TXRX_INTVAL Bit Offset */
#define USB_EP1_EPX_TRAN_TXRX_INTVAL(regval)          (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< USB EP1 EPX TRAN: TXRX_INTVAL Bit Value */

 /* ===== USB EP1_RX_BYTES Register definition ===== */
#define USB_EP1_RX_BYTES_RX_BYTES                     BITS(0,14)
#define USB_EP1_RX_BYTES_RSVD_15_31                   BITS(15,31)

 /* ===== USB EP1_TX_BYTES Register definition ===== */
#define USB_EP1_TX_BYTES_TX_BYTES                     BITS(0,14)
#define USB_EP1_TX_BYTES_RSVD_15_31                   BITS(15,31)

 /* ===== USB EP1_DETAIL_INT_ST Register definition ===== */
#define USB_EP1_DETAIL_INT_ST_SENT_STALL                   BIT(0)                                      /*!< Only valid when act as a peripheral. Controller has sent STALL handshake to host. This bit would be cleared after CPU read it. */
#define USB_EP1_DETAIL_INT_ST_SENT_STALL_OFS               0U                                          /*!< USB EP1 DETAIL INT ST: SENT_STALL Bit Offset */
#define USB_EP1_DETAIL_INT_ST_SENT_STALL_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP1 DETAIL INT ST: SENT_STALL Bit Value */
#define USB_EP1_DETAIL_INT_ST_RCV_STALL                    BIT(1)                                      /*!< Only valid when act as a host. Controller has received STALL handshake. This bit would be cleared after CPU clear it. */
#define USB_EP1_DETAIL_INT_ST_RCV_STALL_OFS                1U                                          /*!< USB EP1 DETAIL INT ST: RCV_STALL Bit Offset */
#define USB_EP1_DETAIL_INT_ST_RCV_STALL_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP1 DETAIL INT ST: RCV_STALL Bit Value */
#define USB_EP1_DETAIL_INT_ST_NO_RSP_ERR                   BIT(2)                                      /*!< Only valid when act as a host. This bit will be set when three attempts have been made to perform a transaction with no response from the peripheral. It would be cleared automatically after CPU read it. */
#define USB_EP1_DETAIL_INT_ST_NO_RSP_ERR_OFS               2U                                          /*!< USB EP1 DETAIL INT ST: NO_RSP_ERR Bit Offset */
#define USB_EP1_DETAIL_INT_ST_NO_RSP_ERR_VAL(regval)           (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB EP1 DETAIL INT ST: NO_RSP_ERR Bit Value */
#define USB_EP1_DETAIL_INT_ST_NAK_TIMEOUT                  BIT(3)                                      /*!< Only valid when act as a host. Controller set this bit when receive NAK for longer than the time configured in NAKLimit. It would be cleared automatically after CPU read it. */
#define USB_EP1_DETAIL_INT_ST_NAK_TIMEOUT_OFS              3U                                          /*!< USB EP1 DETAIL INT ST: NAK_TIMEOUT Bit Offset */
#define USB_EP1_DETAIL_INT_ST_NAK_TIMEOUT_VAL(regval)          (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP1 DETAIL INT ST: NAK_TIMEOUT Bit Value */
#define USB_EP1_DETAIL_INT_ST_INT_RCV_NAK                  BIT(4)                                      /*!< Only valid when act as a host in interrupt mode. Receive NAK from peripheral. Not issue further transactions for that endpoint until the next microframe. */
#define USB_EP1_DETAIL_INT_ST_INT_RCV_NAK_OFS              4U                                          /*!< USB EP1 DETAIL INT ST: INT_RCV_NAK Bit Offset */
#define USB_EP1_DETAIL_INT_ST_INT_RCV_NAK_VAL(regval)          (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP1 DETAIL INT ST: INT_RCV_NAK Bit Value */
#define USB_EP1_DETAIL_INT_ST_SPLIT_EP_HALTED              BIT(5)                                      /*!< Only valid when act as a host in split transaction.  Peripheral endpoint halted. */
#define USB_EP1_DETAIL_INT_ST_SPLIT_EP_HALTED_OFS          5U                                          /*!< USB EP1 DETAIL INT ST: SPLIT_EP_HALTED Bit Offset */
#define USB_EP1_DETAIL_INT_ST_SPLIT_EP_HALTED_VAL(regval)      (BIT(5) & ((uint32_t)(regval) << 5))        /*!< USB EP1 DETAIL INT ST: SPLIT_EP_HALTED Bit Value */
#define USB_EP1_DETAIL_INT_ST_RSVD_6_12                    BITS(6,12)
#define USB_EP1_DETAIL_INT_ST_ISO_OVERLEN_ERR              BIT(13)                                      /*!< Only valid when in RX direction. Controller set this bit when received packet length is more than configured TxRxMaxPayload. */
#define USB_EP1_DETAIL_INT_ST_ISO_OVERLEN_ERR_OFS          13U                                          /*!< USB EP1 DETAIL INT ST: ISO_OVERLEN_ERR Bit Offset */
#define USB_EP1_DETAIL_INT_ST_ISO_OVERLEN_ERR_VAL(regval)      (BIT(13) & ((uint32_t)(regval) << 13))        /*!< USB EP1 DETAIL INT ST: ISO_OVERLEN_ERR Bit Value */
#define USB_EP1_DETAIL_INT_ST_ISO_TIMEOUT                  BIT(14)                                      /*!< Only valid when in RX direction. Controller set this bit when waiting data timeout. */
#define USB_EP1_DETAIL_INT_ST_ISO_TIMEOUT_OFS              14U                                          /*!< USB EP1 DETAIL INT ST: ISO_TIMEOUT Bit Offset */
#define USB_EP1_DETAIL_INT_ST_ISO_TIMEOUT_VAL(regval)          (BIT(14) & ((uint32_t)(regval) << 14))        /*!< USB EP1 DETAIL INT ST: ISO_TIMEOUT Bit Value */
#define USB_EP1_DETAIL_INT_ST_ISO_LEN_ERR                  BIT(15)                                      /*!< Only valid when in RX direction. Controller set this bit when receive short packet. */
#define USB_EP1_DETAIL_INT_ST_ISO_LEN_ERR_OFS              15U                                          /*!< USB EP1 DETAIL INT ST: ISO_LEN_ERR Bit Offset */
#define USB_EP1_DETAIL_INT_ST_ISO_LEN_ERR_VAL(regval)          (BIT(15) & ((uint32_t)(regval) << 15))        /*!< USB EP1 DETAIL INT ST: ISO_LEN_ERR Bit Value */
#define USB_EP1_DETAIL_INT_ST_ISO_OVRFLOW                  BIT(16)                                      /*!< Only valid when act as peripheral and in RX direction. Controller set this bit when RX FIFO cannot receive a OUT packet. CPU could write zero to clear it. */
#define USB_EP1_DETAIL_INT_ST_ISO_OVRFLOW_OFS              16U                                          /*!< USB EP1 DETAIL INT ST: ISO_OVRFLOW Bit Offset */
#define USB_EP1_DETAIL_INT_ST_ISO_OVRFLOW_VAL(regval)          (BIT(16) & ((uint32_t)(regval) << 16))        /*!< USB EP1 DETAIL INT ST: ISO_OVRFLOW Bit Value */
#define USB_EP1_DETAIL_INT_ST_ISO_PID_ERR                  BIT(17)                                      /*!< Only valid when work in RX direction and ISO mode. Controller set this bit to indicate PID Error received. CPU could write zero to clear it. */
#define USB_EP1_DETAIL_INT_ST_ISO_PID_ERR_OFS              17U                                          /*!< USB EP1 DETAIL INT ST: ISO_PID_ERR Bit Offset */
#define USB_EP1_DETAIL_INT_ST_ISO_PID_ERR_VAL(regval)          (BIT(17) & ((uint32_t)(regval) << 17))        /*!< USB EP1 DETAIL INT ST: ISO_PID_ERR Bit Value */
#define USB_EP1_DETAIL_INT_ST_ISO_DATA_ERR                 BIT(18)                                      /*!< Only valid when work in RX direction and ISO mode. Controller set this bit when packet has a CRC error or bit-stuff error. CPU could write zero to clear it. */
#define USB_EP1_DETAIL_INT_ST_ISO_DATA_ERR_OFS             18U                                          /*!< USB EP1 DETAIL INT ST: ISO_DATA_ERR Bit Offset */
#define USB_EP1_DETAIL_INT_ST_ISO_DATA_ERR_VAL(regval)         (BIT(18) & ((uint32_t)(regval) << 18))        /*!< USB EP1 DETAIL INT ST: ISO_DATA_ERR Bit Value */
#define USB_EP1_DETAIL_INT_ST_ISO_INSUFF_RX                BIT(19)                                      /*!< Only valid when work in RX direction and ISO mode. Controller set this bit to indicate insufficient OUT token received from host. CPU could write zero to clear it. */
#define USB_EP1_DETAIL_INT_ST_ISO_INSUFF_RX_OFS            19U                                          /*!< USB EP1 DETAIL INT ST: ISO_INSUFF_RX Bit Offset */
#define USB_EP1_DETAIL_INT_ST_ISO_INSUFF_RX_VAL(regval)        (BIT(19) & ((uint32_t)(regval) << 19))        /*!< USB EP1 DETAIL INT ST: ISO_INSUFF_RX Bit Value */
#define USB_EP1_DETAIL_INT_ST_SET_RX_PKTRDY                BIT(20)                                      /*!< Controller set this bit after a packet has been received. CPU clear it after read the packet. */
#define USB_EP1_DETAIL_INT_ST_SET_RX_PKTRDY_OFS            20U                                          /*!< USB EP1 DETAIL INT ST: SET_RX_PKTRDY Bit Offset */
#define USB_EP1_DETAIL_INT_ST_SET_RX_PKTRDY_VAL(regval)        (BIT(20) & ((uint32_t)(regval) << 20))        /*!< USB EP1 DETAIL INT ST: SET_RX_PKTRDY Bit Value */
#define USB_EP1_DETAIL_INT_ST_RXFIFO_UNDERFLOW             BIT(21)                                      /*!< RX FIFO is underflow. */
#define USB_EP1_DETAIL_INT_ST_RXFIFO_UNDERFLOW_OFS         21U                                          /*!< USB EP1 DETAIL INT ST: RXFIFO_UNDERFLOW Bit Offset */
#define USB_EP1_DETAIL_INT_ST_RXFIFO_UNDERFLOW_VAL(regval)     (BIT(21) & ((uint32_t)(regval) << 21))        /*!< USB EP1 DETAIL INT ST: RXFIFO_UNDERFLOW Bit Value */
#define USB_EP1_DETAIL_INT_ST_RSVD_22_22                   BIT(22)                                      /*!< Reserved */
#define USB_EP1_DETAIL_INT_ST_ISO_LESS_DATA                BIT(23)                                      /*!< Only valid when act as peripheral and in TX direction. Controller set this bit to indicate TX data in FIFO is less than TxRxMaxNum in Isochronous Mode. */
#define USB_EP1_DETAIL_INT_ST_ISO_LESS_DATA_OFS            23U                                          /*!< USB EP1 DETAIL INT ST: ISO_LESS_DATA Bit Offset */
#define USB_EP1_DETAIL_INT_ST_ISO_LESS_DATA_VAL(regval)        (BIT(23) & ((uint32_t)(regval) << 23))        /*!< USB EP1 DETAIL INT ST: ISO_LESS_DATA Bit Value */
#define USB_EP1_DETAIL_INT_ST_ISO_INSUFF_TX                BIT(24)                                      /*!< Only valid when act as peripheral and in TX direction. Controller set this bit to indicate insufficient IN token received from host in Isochronous Mode. CPU could write zero to clear it. */
#define USB_EP1_DETAIL_INT_ST_ISO_INSUFF_TX_OFS            24U                                          /*!< USB EP1 DETAIL INT ST: ISO_INSUFF_TX Bit Offset */
#define USB_EP1_DETAIL_INT_ST_ISO_INSUFF_TX_VAL(regval)        (BIT(24) & ((uint32_t)(regval) << 24))        /*!< USB EP1 DETAIL INT ST: ISO_INSUFF_TX Bit Value */
#define USB_EP1_DETAIL_INT_ST_INCOMP_TX                    BIT(25)                                      /*!< Only valid when act as host and in TX direction. Controller set this bit to indicate no response received from peripheral when transmit in interrupt mode. CPU could write zero to clear it. */
#define USB_EP1_DETAIL_INT_ST_INCOMP_TX_OFS                25U                                          /*!< USB EP1 DETAIL INT ST: INCOMP_TX Bit Offset */
#define USB_EP1_DETAIL_INT_ST_INCOMP_TX_VAL(regval)            (BIT(25) & ((uint32_t)(regval) << 25))        /*!< USB EP1 DETAIL INT ST: INCOMP_TX Bit Value */
#define USB_EP1_DETAIL_INT_ST_DATA_NOT_RDY                 BIT(26)                                      /*!< Only valid when act as peripheral and in TX direction. Controller set this bit if a IN token received but TxPktRdy not set. CPU could write zero to clear it. */
#define USB_EP1_DETAIL_INT_ST_DATA_NOT_RDY_OFS             26U                                          /*!< USB EP1 DETAIL INT ST: DATA_NOT_RDY Bit Offset */
#define USB_EP1_DETAIL_INT_ST_DATA_NOT_RDY_VAL(regval)         (BIT(26) & ((uint32_t)(regval) << 26))        /*!< USB EP1 DETAIL INT ST: DATA_NOT_RDY Bit Value */
#define USB_EP1_DETAIL_INT_ST_TXFIFO_OVRFLOW               BIT(27)                                      /*!< TX FIFO is overflow because CPU write more data than the FIFO could get. */
#define USB_EP1_DETAIL_INT_ST_TXFIFO_OVRFLOW_OFS           27U                                          /*!< USB EP1 DETAIL INT ST: TXFIFO_OVRFLOW Bit Offset */
#define USB_EP1_DETAIL_INT_ST_TXFIFO_OVRFLOW_VAL(regval)       (BIT(27) & ((uint32_t)(regval) << 27))        /*!< USB EP1 DETAIL INT ST: TXFIFO_OVRFLOW Bit Value */
#define USB_EP1_DETAIL_INT_ST_CLR_TX_PKTRDY                BIT(28)                                      /*!< Controller would set it after unload all packets from FIFO. */
#define USB_EP1_DETAIL_INT_ST_CLR_TX_PKTRDY_OFS            28U                                          /*!< USB EP1 DETAIL INT ST: CLR_TX_PKTRDY Bit Offset */
#define USB_EP1_DETAIL_INT_ST_CLR_TX_PKTRDY_VAL(regval)        (BIT(28) & ((uint32_t)(regval) << 28))        /*!< USB EP1 DETAIL INT ST: CLR_TX_PKTRDY Bit Value */
#define USB_EP1_DETAIL_INT_ST_RSVC_29_31                   BITS(29,31)

 /* ===== USB EP1_DETAIL_INT_EN Register definition ===== */
#define USB_EP1_DETAIL_INT_EN_SENT_STALL                   BIT(0)                                      /*!< Stall token has been sent interrupt enable. */
#define USB_EP1_DETAIL_INT_EN_SENT_STALL_OFS               0U                                          /*!< USB EP1 DETAIL INT EN: SENT_STALL Bit Offset */
#define USB_EP1_DETAIL_INT_EN_SENT_STALL_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP1 DETAIL INT EN: SENT_STALL Bit Value */
#define USB_EP1_DETAIL_INT_EN_RCV_STALL                    BIT(1)                                      /*!< Receive STALL interrupt enable. */
#define USB_EP1_DETAIL_INT_EN_RCV_STALL_OFS                1U                                          /*!< USB EP1 DETAIL INT EN: RCV_STALL Bit Offset */
#define USB_EP1_DETAIL_INT_EN_RCV_STALL_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP1 DETAIL INT EN: RCV_STALL Bit Value */
#define USB_EP1_DETAIL_INT_EN_NO_RSP_ERR                   BIT(2)                                      /*!< No response error interrupt enable. */
#define USB_EP1_DETAIL_INT_EN_NO_RSP_ERR_OFS               2U                                          /*!< USB EP1 DETAIL INT EN: NO_RSP_ERR Bit Offset */
#define USB_EP1_DETAIL_INT_EN_NO_RSP_ERR_VAL(regval)           (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB EP1 DETAIL INT EN: NO_RSP_ERR Bit Value */
#define USB_EP1_DETAIL_INT_EN_NAK_TIMEOUT                  BIT(3)                                      /*!< Receive NAK timeout interrupt enable. */
#define USB_EP1_DETAIL_INT_EN_NAK_TIMEOUT_OFS              3U                                          /*!< USB EP1 DETAIL INT EN: NAK_TIMEOUT Bit Offset */
#define USB_EP1_DETAIL_INT_EN_NAK_TIMEOUT_VAL(regval)          (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP1 DETAIL INT EN: NAK_TIMEOUT Bit Value */
#define USB_EP1_DETAIL_INT_EN_INT_RCV_NAK                  BIT(4)                                      /*!< Receive NAK from peripheral interrupt enable. */
#define USB_EP1_DETAIL_INT_EN_INT_RCV_NAK_OFS              4U                                          /*!< USB EP1 DETAIL INT EN: INT_RCV_NAK Bit Offset */
#define USB_EP1_DETAIL_INT_EN_INT_RCV_NAK_VAL(regval)          (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP1 DETAIL INT EN: INT_RCV_NAK Bit Value */
#define USB_EP1_DETAIL_INT_EN_SPLIT_EP_HALTED              BIT(5)                                      /*!< Endpoint halted interrupt enable. */
#define USB_EP1_DETAIL_INT_EN_SPLIT_EP_HALTED_OFS          5U                                          /*!< USB EP1 DETAIL INT EN: SPLIT_EP_HALTED Bit Offset */
#define USB_EP1_DETAIL_INT_EN_SPLIT_EP_HALTED_VAL(regval)      (BIT(5) & ((uint32_t)(regval) << 5))        /*!< USB EP1 DETAIL INT EN: SPLIT_EP_HALTED Bit Value */
#define USB_EP1_DETAIL_INT_EN_RSVD_6_12                    BITS(6,12)
#define USB_EP1_DETAIL_INT_EN_ISO_OVERLEN_ERR              BIT(13)                                      /*!< Over-length error found in receive packet interrupt enable. */
#define USB_EP1_DETAIL_INT_EN_ISO_OVERLEN_ERR_OFS          13U                                          /*!< USB EP1 DETAIL INT EN: ISO_OVERLEN_ERR Bit Offset */
#define USB_EP1_DETAIL_INT_EN_ISO_OVERLEN_ERR_VAL(regval)      (BIT(13) & ((uint32_t)(regval) << 13))        /*!< USB EP1 DETAIL INT EN: ISO_OVERLEN_ERR Bit Value */
#define USB_EP1_DETAIL_INT_EN_ISO_TIMEOUT                  BIT(14)                                      /*!< Timeout error found in receive packet interrupt enable. */
#define USB_EP1_DETAIL_INT_EN_ISO_TIMEOUT_OFS              14U                                          /*!< USB EP1 DETAIL INT EN: ISO_TIMEOUT Bit Offset */
#define USB_EP1_DETAIL_INT_EN_ISO_TIMEOUT_VAL(regval)          (BIT(14) & ((uint32_t)(regval) << 14))        /*!< USB EP1 DETAIL INT EN: ISO_TIMEOUT Bit Value */
#define USB_EP1_DETAIL_INT_EN_ISO_LEN_ERR                  BIT(15)                                      /*!< Short packet error found in receive packet interrupt enable. */
#define USB_EP1_DETAIL_INT_EN_ISO_LEN_ERR_OFS              15U                                          /*!< USB EP1 DETAIL INT EN: ISO_LEN_ERR Bit Offset */
#define USB_EP1_DETAIL_INT_EN_ISO_LEN_ERR_VAL(regval)          (BIT(15) & ((uint32_t)(regval) << 15))        /*!< USB EP1 DETAIL INT EN: ISO_LEN_ERR Bit Value */
#define USB_EP1_DETAIL_INT_EN_ISO_OVRFLOW                  BIT(16)                                      /*!< More transaction request occurred interrupt enable. */
#define USB_EP1_DETAIL_INT_EN_ISO_OVRFLOW_OFS              16U                                          /*!< USB EP1 DETAIL INT EN: ISO_OVRFLOW Bit Offset */
#define USB_EP1_DETAIL_INT_EN_ISO_OVRFLOW_VAL(regval)          (BIT(16) & ((uint32_t)(regval) << 16))        /*!< USB EP1 DETAIL INT EN: ISO_OVRFLOW Bit Value */
#define USB_EP1_DETAIL_INT_EN_ISO_PID_ERR                  BIT(17)                                      /*!< PID error found in receive packet interrupt enable. */
#define USB_EP1_DETAIL_INT_EN_ISO_PID_ERR_OFS              17U                                          /*!< USB EP1 DETAIL INT EN: ISO_PID_ERR Bit Offset */
#define USB_EP1_DETAIL_INT_EN_ISO_PID_ERR_VAL(regval)          (BIT(17) & ((uint32_t)(regval) << 17))        /*!< USB EP1 DETAIL INT EN: ISO_PID_ERR Bit Value */
#define USB_EP1_DETAIL_INT_EN_ISO_DATA_ERR                 BIT(18)                                      /*!< CRC error found in receive packet interrupt enable. */
#define USB_EP1_DETAIL_INT_EN_ISO_DATA_ERR_OFS             18U                                          /*!< USB EP1 DETAIL INT EN: ISO_DATA_ERR Bit Offset */
#define USB_EP1_DETAIL_INT_EN_ISO_DATA_ERR_VAL(regval)         (BIT(18) & ((uint32_t)(regval) << 18))        /*!< USB EP1 DETAIL INT EN: ISO_DATA_ERR Bit Value */
#define USB_EP1_DETAIL_INT_EN_ISO_INSUFF_RX                BIT(19)                                      /*!< Insufficient OUT token received from host interrupt enable. */
#define USB_EP1_DETAIL_INT_EN_ISO_INSUFF_RX_OFS            19U                                          /*!< USB EP1 DETAIL INT EN: ISO_INSUFF_RX Bit Offset */
#define USB_EP1_DETAIL_INT_EN_ISO_INSUFF_RX_VAL(regval)        (BIT(19) & ((uint32_t)(regval) << 19))        /*!< USB EP1 DETAIL INT EN: ISO_INSUFF_RX Bit Value */
#define USB_EP1_DETAIL_INT_EN_SET_RX_PKTRDY                BIT(20)                                      /*!< Set RxPktRdy interrupt enable. */
#define USB_EP1_DETAIL_INT_EN_SET_RX_PKTRDY_OFS            20U                                          /*!< USB EP1 DETAIL INT EN: SET_RX_PKTRDY Bit Offset */
#define USB_EP1_DETAIL_INT_EN_SET_RX_PKTRDY_VAL(regval)        (BIT(20) & ((uint32_t)(regval) << 20))        /*!< USB EP1 DETAIL INT EN: SET_RX_PKTRDY Bit Value */
#define USB_EP1_DETAIL_INT_EN_RXFIFO_UNDERFLOW             BIT(21)                                      /*!< RX FIFO underflow interrupt enable. */
#define USB_EP1_DETAIL_INT_EN_RXFIFO_UNDERFLOW_OFS         21U                                          /*!< USB EP1 DETAIL INT EN: RXFIFO_UNDERFLOW Bit Offset */
#define USB_EP1_DETAIL_INT_EN_RXFIFO_UNDERFLOW_VAL(regval)     (BIT(21) & ((uint32_t)(regval) << 21))        /*!< USB EP1 DETAIL INT EN: RXFIFO_UNDERFLOW Bit Value */
#define USB_EP1_DETAIL_INT_EN_RSVD_22_22                   BIT(22)                                      /*!< Reserved */
#define USB_EP1_DETAIL_INT_EN_ISO_LESS_DATA                BIT(23)                                      /*!< TX data in FIFO is less than TXRX_MAX_NUM interrupt enable. */
#define USB_EP1_DETAIL_INT_EN_ISO_LESS_DATA_OFS            23U                                          /*!< USB EP1 DETAIL INT EN: ISO_LESS_DATA Bit Offset */
#define USB_EP1_DETAIL_INT_EN_ISO_LESS_DATA_VAL(regval)        (BIT(23) & ((uint32_t)(regval) << 23))        /*!< USB EP1 DETAIL INT EN: ISO_LESS_DATA Bit Value */
#define USB_EP1_DETAIL_INT_EN_ISO_INSUFF_TX                BIT(24)                                      /*!< Insufficient IN token received from host interrupt enable. */
#define USB_EP1_DETAIL_INT_EN_ISO_INSUFF_TX_OFS            24U                                          /*!< USB EP1 DETAIL INT EN: ISO_INSUFF_TX Bit Offset */
#define USB_EP1_DETAIL_INT_EN_ISO_INSUFF_TX_VAL(regval)        (BIT(24) & ((uint32_t)(regval) << 24))        /*!< USB EP1 DETAIL INT EN: ISO_INSUFF_TX Bit Value */
#define USB_EP1_DETAIL_INT_EN_INCOMP_TX                    BIT(25)                                      /*!< No response received interrupt enable. */
#define USB_EP1_DETAIL_INT_EN_INCOMP_TX_OFS                25U                                          /*!< USB EP1 DETAIL INT EN: INCOMP_TX Bit Offset */
#define USB_EP1_DETAIL_INT_EN_INCOMP_TX_VAL(regval)            (BIT(25) & ((uint32_t)(regval) << 25))        /*!< USB EP1 DETAIL INT EN: INCOMP_TX Bit Value */
#define USB_EP1_DETAIL_INT_EN_DATA_NOT_RDY                 BIT(26)                                      /*!< Data not ready when receive IN token interrupt enable. */
#define USB_EP1_DETAIL_INT_EN_DATA_NOT_RDY_OFS             26U                                          /*!< USB EP1 DETAIL INT EN: DATA_NOT_RDY Bit Offset */
#define USB_EP1_DETAIL_INT_EN_DATA_NOT_RDY_VAL(regval)         (BIT(26) & ((uint32_t)(regval) << 26))        /*!< USB EP1 DETAIL INT EN: DATA_NOT_RDY Bit Value */
#define USB_EP1_DETAIL_INT_EN_TXFIFO_OVRFLOW               BIT(27)                                      /*!< TX FIFO overflow interrupt enable. */
#define USB_EP1_DETAIL_INT_EN_TXFIFO_OVRFLOW_OFS           27U                                          /*!< USB EP1 DETAIL INT EN: TXFIFO_OVRFLOW Bit Offset */
#define USB_EP1_DETAIL_INT_EN_TXFIFO_OVRFLOW_VAL(regval)       (BIT(27) & ((uint32_t)(regval) << 27))        /*!< USB EP1 DETAIL INT EN: TXFIFO_OVRFLOW Bit Value */
#define USB_EP1_DETAIL_INT_EN_CLR_TX_PKTRDY                BIT(28)                                      /*!< Clear TxPktRdy interrupt enable. */
#define USB_EP1_DETAIL_INT_EN_CLR_TX_PKTRDY_OFS            28U                                          /*!< USB EP1 DETAIL INT EN: CLR_TX_PKTRDY Bit Offset */
#define USB_EP1_DETAIL_INT_EN_CLR_TX_PKTRDY_VAL(regval)        (BIT(28) & ((uint32_t)(regval) << 28))        /*!< USB EP1 DETAIL INT EN: CLR_TX_PKTRDY Bit Value */
#define USB_EP1_DETAIL_INT_EN_RSVD_29_31                   BITS(29,31)

 /* ===== USB EP2_FIFO_ENTRY Register definition ===== */
#define USB_EP2_FIFO_ENTRY_EP_FIFO_ENTRY_MASK           BITS(0,31)                                   /*!< USB EP2 FIFO ENTRY: EP_FIFO_ENTRY Bit Mask */
#define USB_EP2_FIFO_ENTRY_EP_FIFO_ENTRY_OFS            0U                                          /*!< USB EP2 FIFO ENTRY: EP_FIFO_ENTRY Bit Offset */
#define USB_EP2_FIFO_ENTRY_EP_FIFO_ENTRY(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< USB EP2 FIFO ENTRY: EP_FIFO_ENTRY Bit Value */

 /* ===== USB EP2_FIFO_SIZE_ADDR Register definition ===== */
#define USB_EP2_FIFO_SIZE_ADDR_FIFO_SIZE_MASK               BITS(0,3)                                   /*!< USB EP2 FIFO SIZE ADDR: FIFO_SIZE Bit Mask */
#define USB_EP2_FIFO_SIZE_ADDR_FIFO_SIZE_OFS                0U                                          /*!< USB EP2 FIFO SIZE ADDR: FIFO_SIZE Bit Offset */
#define USB_EP2_FIFO_SIZE_ADDR_FIFO_SIZE(regval)            (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< USB EP2 FIFO SIZE ADDR: FIFO_SIZE Bit Value */
#define USB_EP2_FIFO_SIZE_ADDR_FIFO_START_ADDR_MASK         BITS(4,14)                                   /*!< USB EP2 FIFO SIZE ADDR: FIFO_START_ADDR Bit Mask */
#define USB_EP2_FIFO_SIZE_ADDR_FIFO_START_ADDR_OFS          4U                                          /*!< USB EP2 FIFO SIZE ADDR: FIFO_START_ADDR Bit Offset */
#define USB_EP2_FIFO_SIZE_ADDR_FIFO_START_ADDR(regval)      (BITS(4,14) & ((uint32_t)(regval) << 4))        /*!< USB EP2 FIFO SIZE ADDR: FIFO_START_ADDR Bit Value */
#define USB_EP2_FIFO_SIZE_ADDR_RSVD_15_30                   BITS(15,30)
#define USB_EP2_FIFO_SIZE_ADDR_FLUSH_FIFO                   BIT(31)                                      /*!< Flush FIFO for EP. It would be cleared automatically after CPU set it. */
#define USB_EP2_FIFO_SIZE_ADDR_FLUSH_FIFO_OFS               31U                                          /*!< USB EP2 FIFO SIZE ADDR: FLUSH_FIFO Bit Offset */
#define USB_EP2_FIFO_SIZE_ADDR_FLUSH_FIFO_VAL(regval)           (BIT(31) & ((uint32_t)(regval) << 31))        /*!< USB EP2 FIFO SIZE ADDR: FLUSH_FIFO Bit Value */

 /* ===== USB EP2_COM_CFG Register definition ===== */
#define USB_EP2_COM_CFG_CLR_ERR_CNT_RCV_NAK          BIT(0)                                      /*!< Clear error count after receive NAK when in HUB split transaction. */
#define USB_EP2_COM_CFG_CLR_ERR_CNT_RCV_NAK_OFS      0U                                          /*!< USB EP2 COM CFG: CLR_ERR_CNT_RCV_NAK Bit Offset */
#define USB_EP2_COM_CFG_CLR_ERR_CNT_RCV_NAK_VAL(regval)  (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP2 COM CFG: CLR_ERR_CNT_RCV_NAK Bit Value */
#define USB_EP2_COM_CFG_SEND_STALL                   BIT(1)                                      /*!< Only valid when act as a peripheral. CPU set this bit to send a STALL handshake to host. After STALL handshake has been sent, this bit would be cleared. */
#define USB_EP2_COM_CFG_SEND_STALL_OFS               1U                                          /*!< USB EP2 COM CFG: SEND_STALL Bit Offset */
#define USB_EP2_COM_CFG_SEND_STALL_VAL(regval)           (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP2 COM CFG: SEND_STALL Bit Value */
#define USB_EP2_COM_CFG_RSVD_2_2                     BIT(2)                                      /*!< Reserved */
#define USB_EP2_COM_CFG_DIS_PING                     BIT(3)                                      /*!< Only valid when act as a host. CPU set this bit to instruct controller not issue PING tokens in the transaction. */
#define USB_EP2_COM_CFG_DIS_PING_OFS                 3U                                          /*!< USB EP2 COM CFG: DIS_PING Bit Offset */
#define USB_EP2_COM_CFG_DIS_PING_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP2 COM CFG: DIS_PING Bit Value */
#define USB_EP2_COM_CFG_REQ_IN                       BIT(4)                                      /*!< Only valid when act as a host. CPU set this bit to request IN transaction. It is cleared when RxPktRdy is set. */
#define USB_EP2_COM_CFG_REQ_IN_OFS                   4U                                          /*!< USB EP2 COM CFG: REQ_IN Bit Offset */
#define USB_EP2_COM_CFG_REQ_IN_VAL(regval)               (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP2 COM CFG: REQ_IN Bit Value */
#define USB_EP2_COM_CFG_RSVD_5_5                     BIT(5)                                      /*!< Reserved */
#define USB_EP2_COM_CFG_TARGET_SPEED_MASK            BITS(6,7)                                   /*!< USB EP2 COM CFG: TARGET_SPEED Bit Mask */
#define USB_EP2_COM_CFG_TARGET_SPEED_OFS             6U                                          /*!< USB EP2 COM CFG: TARGET_SPEED Bit Offset */
#define USB_EP2_COM_CFG_TARGET_SPEED(regval)         (BITS(6,7) & ((uint32_t)(regval) << 6))        /*!< USB EP2 COM CFG: TARGET_SPEED Bit Value */
#define USB_EP2_COM_CFG_TARGET_SPEED_UNUSED               USB_EP2_COM_CFG_TARGET_SPEED(0)                                           /*!< UNUSED */
#define USB_EP2_COM_CFG_TARGET_SPEED_HIGH_SPEED             USB_EP2_COM_CFG_TARGET_SPEED(1)                                           /*!< HIGH_SPEED */
#define USB_EP2_COM_CFG_TARGET_SPEED_FULL_SPEED             USB_EP2_COM_CFG_TARGET_SPEED(2)                                           /*!< FULL_SPEED */
#define USB_EP2_COM_CFG_TARGET_SPEED_LOW_SPEED             USB_EP2_COM_CFG_TARGET_SPEED(3)                                           /*!< LOW_SPEED */

/**
  * \brief Check the USB ep2_com_cfg target_speed bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid target_speed bits.
  * \retval 1 This is a valid target_speed bits.
  */
#define IS_USB_EP2_COM_CFG_TARGET_SPEED(regval)           (\
                                     ((regval) == USB_EP2_COM_CFG_TARGET_SPEED_UNUSED              ) || \
                                     ((regval) == USB_EP2_COM_CFG_TARGET_SPEED_HIGH_SPEED          ) || \
                                     ((regval) == USB_EP2_COM_CFG_TARGET_SPEED_FULL_SPEED          ) || \
                                     ((regval) == USB_EP2_COM_CFG_TARGET_SPEED_LOW_SPEED           )  \
                                                 )

#define USB_EP2_COM_CFG_NAK_LIMIT_MASK               BITS(8,12)                                   /*!< USB EP2 COM CFG: NAK_LIMIT Bit Mask */
#define USB_EP2_COM_CFG_NAK_LIMIT_OFS                8U                                          /*!< USB EP2 COM CFG: NAK_LIMIT Bit Offset */
#define USB_EP2_COM_CFG_NAK_LIMIT(regval)            (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< USB EP2 COM CFG: NAK_LIMIT Bit Value */
#define USB_EP2_COM_CFG_RSVD_13_29                   BITS(13,29)
#define USB_EP2_COM_CFG_RX_PKT_RDY                   BIT(30)                                      /*!< Controller set this bit after a packet has been received. CPU clear it after read the packet. */
#define USB_EP2_COM_CFG_RX_PKT_RDY_OFS               30U                                          /*!< USB EP2 COM CFG: RX_PKT_RDY Bit Offset */
#define USB_EP2_COM_CFG_RX_PKT_RDY_VAL(regval)           (BIT(30) & ((uint32_t)(regval) << 30))        /*!< USB EP2 COM CFG: RX_PKT_RDY Bit Value */
#define USB_EP2_COM_CFG_TX_PKT_RDY                   BIT(31)                                      /*!< CPU set this bit after loading packet into the FIFO. It would be cleared by controller after packet has been sent. */
#define USB_EP2_COM_CFG_TX_PKT_RDY_OFS               31U                                          /*!< USB EP2 COM CFG: TX_PKT_RDY Bit Offset */
#define USB_EP2_COM_CFG_TX_PKT_RDY_VAL(regval)           (BIT(31) & ((uint32_t)(regval) << 31))        /*!< USB EP2 COM CFG: TX_PKT_RDY Bit Value */

 /* ===== USB EP2_HUB_CFG Register definition ===== */
#define USB_EP2_HUB_CFG_TARGET_FUNC_ADDR_MASK        BITS(0,6)                                   /*!< USB EP2 HUB CFG: TARGET_FUNC_ADDR Bit Mask */
#define USB_EP2_HUB_CFG_TARGET_FUNC_ADDR_OFS         0U                                          /*!< USB EP2 HUB CFG: TARGET_FUNC_ADDR Bit Offset */
#define USB_EP2_HUB_CFG_TARGET_FUNC_ADDR(regval)     (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< USB EP2 HUB CFG: TARGET_FUNC_ADDR Bit Value */
#define USB_EP2_HUB_CFG_RSVD_7_7                     BIT(7)                                      /*!< Reserved */
#define USB_EP2_HUB_CFG_HUB_PORT_MASK                BITS(8,14)                                   /*!< USB EP2 HUB CFG: HUB_PORT Bit Mask */
#define USB_EP2_HUB_CFG_HUB_PORT_OFS                 8U                                          /*!< USB EP2 HUB CFG: HUB_PORT Bit Offset */
#define USB_EP2_HUB_CFG_HUB_PORT(regval)             (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< USB EP2 HUB CFG: HUB_PORT Bit Value */
#define USB_EP2_HUB_CFG_RSVD_15_15                   BIT(15)                                      /*!< Reserved */
#define USB_EP2_HUB_CFG_HUB_ADDR_MASK                BITS(16,22)                                   /*!< USB EP2 HUB CFG: HUB_ADDR Bit Mask */
#define USB_EP2_HUB_CFG_HUB_ADDR_OFS                 16U                                          /*!< USB EP2 HUB CFG: HUB_ADDR Bit Offset */
#define USB_EP2_HUB_CFG_HUB_ADDR(regval)             (BITS(16,22) & ((uint32_t)(regval) << 16))        /*!< USB EP2 HUB CFG: HUB_ADDR Bit Value */
#define USB_EP2_HUB_CFG_MULTI_TRANS                  BIT(23)                                      /*!< Support multiple transaction. */
#define USB_EP2_HUB_CFG_MULTI_TRANS_OFS              23U                                          /*!< USB EP2 HUB CFG: MULTI_TRANS Bit Offset */
#define USB_EP2_HUB_CFG_MULTI_TRANS_VAL(regval)          (BIT(23) & ((uint32_t)(regval) << 23))        /*!< USB EP2 HUB CFG: MULTI_TRANS Bit Value */
#define USB_EP2_HUB_CFG_RSVD_24_31                   BITS(24,31)

 /* ===== USB EP2_CFG Register definition ===== */
#define USB_EP2_CFG_RSVD_0_0                     BIT(0)                                      /*!< Reserved */
#define USB_EP2_CFG_DIS_NYET                     BIT(1)                                      /*!< Only valid when act as peripheral and in RX direction. Disable send NYET handshake to host. Only valid in full-speed or low-speed mode, or Interrupt endpoints in high-speed mode. */
#define USB_EP2_CFG_DIS_NYET_OFS                 1U                                          /*!< USB EP2 CFG: DIS_NYET Bit Offset */
#define USB_EP2_CFG_DIS_NYET_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP2 CFG: DIS_NYET Bit Value */
#define USB_EP2_CFG_TRANS_AT_Y7                  BIT(2)                                      /*!< Only valid when act as host and in TX direction when perform hub split periodical transaction. Begin the hub split Isochronous or Interrupt transaction at the 7th micro frame. */
#define USB_EP2_CFG_TRANS_AT_Y7_OFS              2U                                          /*!< USB EP2 CFG: TRANS_AT_Y7 Bit Offset */
#define USB_EP2_CFG_TRANS_AT_Y7_VAL(regval)          (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB EP2 CFG: TRANS_AT_Y7 Bit Value */
#define USB_EP2_CFG_CARETTNUM                    BIT(3)                                      /*!< Only valid when act as host and in TX direction when perform hub split periodical transaction. In each micro frame, only add a new EP for transaction with the same TTNum. */
#define USB_EP2_CFG_CARETTNUM_OFS                3U                                          /*!< USB EP2 CFG: CARETTNUM Bit Offset */
#define USB_EP2_CFG_CARETTNUM_VAL(regval)            (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP2 CFG: CARETTNUM Bit Value */
#define USB_EP2_CFG_SEND_GET_ALLPKTS             BIT(4)                                      /*!< Send all packets in the EP FIFO after TxPktRdy has been set when act as TX. Or get packets with the number of TXRX_MAX_NUM and then set RxPktRdy interrupt when act as RX.  Only valid in Isochronous or Interrupt transaction. */
#define USB_EP2_CFG_SEND_GET_ALLPKTS_OFS         4U                                          /*!< USB EP2 CFG: SEND_GET_ALLPKTS Bit Offset */
#define USB_EP2_CFG_SEND_GET_ALLPKTS_VAL(regval)     (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP2 CFG: SEND_GET_ALLPKTS Bit Value */
#define USB_EP2_CFG_RSVD_5_7                     BITS(5,7)
#define USB_EP2_CFG_AUTO_REQ                     BIT(8)                                      /*!< Only valid when act as host and in RX direction. If the CPU sets this bit, the ReqIn bit will be automatically set when the RxPktRdy bit is cleared. Note: This bit is automatically cleared when a short packet is received */
#define USB_EP2_CFG_AUTO_REQ_OFS                 8U                                          /*!< USB EP2 CFG: AUTO_REQ Bit Offset */
#define USB_EP2_CFG_AUTO_REQ_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< USB EP2 CFG: AUTO_REQ Bit Value */
#define USB_EP2_CFG_RSVD_9_18                    BITS(9,18)
#define USB_EP2_CFG_AUTO_CLEAR                   BIT(19)                                      /*!< Only valid when work in RX direction and Bulk mode If CPU sets this bit, RxPktRdy would be automatically cleared when data of the maximum packet size is unloaded from the Rx FIFO. If a packet of less than the maximum packet size is unloaded, then RxPktRdy need to be cleared manually. Note: Should not be set for either high-bandwidth Isochronous or Interrupt endpoints. */
#define USB_EP2_CFG_AUTO_CLEAR_OFS               19U                                          /*!< USB EP2 CFG: AUTO_CLEAR Bit Offset */
#define USB_EP2_CFG_AUTO_CLEAR_VAL(regval)           (BIT(19) & ((uint32_t)(regval) << 19))        /*!< USB EP2 CFG: AUTO_CLEAR Bit Value */
#define USB_EP2_CFG_RX_FIFO_FULL                 BIT(20)                                      /*!< Only valid when work in RX direction. Controller set this bit when RX FIFO not available to receive one packet. */
#define USB_EP2_CFG_TX_FIFO_FULL                 BIT(21)                                      /*!< Only valid when work in TX direction. Controller set this bit when TX FIFO not available to receive one packet. */
#define USB_EP2_CFG_RSVD_22_23                   BITS(22,23)
#define USB_EP2_CFG_FORCE_DATA_TOG               BIT(24)                                      /*!< Only valid when work in TX direction. CPU set this bit to force endpoint data toggle to switch, regardless whether ACK received or not. This bit would be set usually in Isochronous mode. */
#define USB_EP2_CFG_FORCE_DATA_TOG_OFS           24U                                          /*!< USB EP2 CFG: FORCE_DATA_TOG Bit Offset */
#define USB_EP2_CFG_FORCE_DATA_TOG_VAL(regval)       (BIT(24) & ((uint32_t)(regval) << 24))        /*!< USB EP2 CFG: FORCE_DATA_TOG Bit Value */
#define USB_EP2_CFG_ONE_PKT_AVAIL                BIT(25)                                      /*!< Only valid when act as peripheral. At least one maximum sized packet in TX FIFO. */
#define USB_EP2_CFG_AUTO_SET                     BIT(26)                                      /*!< Only valid when work in TX direction. If CPU sets this bit, TxPktRdy would be automatically set when data of the maximum packet size is loaded into the TX FIFO. If a packet of less than the maximum packet size is loaded, then TxPktRdy need to be set manually. Note: Should not be set for either high-bandwidth Isochronous or Interrupt endpoints. */
#define USB_EP2_CFG_AUTO_SET_OFS                 26U                                          /*!< USB EP2 CFG: AUTO_SET Bit Offset */
#define USB_EP2_CFG_AUTO_SET_VAL(regval)             (BIT(26) & ((uint32_t)(regval) << 26))        /*!< USB EP2 CFG: AUTO_SET Bit Value */
#define USB_EP2_CFG_ISO_MODE                     BIT(27)                                      /*!< Only valid when act as peripheral. CPU set this endpoint in Isochronous Mode. */
#define USB_EP2_CFG_ISO_MODE_OFS                 27U                                          /*!< USB EP2 CFG: ISO_MODE Bit Offset */
#define USB_EP2_CFG_ISO_MODE_VAL(regval)             (BIT(27) & ((uint32_t)(regval) << 27))        /*!< USB EP2 CFG: ISO_MODE Bit Value */
#define USB_EP2_CFG_CLR_DATA_TOG                 BIT(28)                                      /*!< CPU set this bit to reset endpoint data toggle to 0. Controller would clear it after reset data toggle. */
#define USB_EP2_CFG_CLR_DATA_TOG_OFS             28U                                          /*!< USB EP2 CFG: CLR_DATA_TOG Bit Offset */
#define USB_EP2_CFG_CLR_DATA_TOG_VAL(regval)         (BIT(28) & ((uint32_t)(regval) << 28))        /*!< USB EP2 CFG: CLR_DATA_TOG Bit Value */
#define USB_EP2_CFG_RSVD_29_30                   BITS(29,30)
#define USB_EP2_CFG_ACT_RX                       BIT(31)                                      /*!< Direction of this endpoint: - 1'b0: TX - 1'b1: RX */
#define USB_EP2_CFG_ACT_RX_OFS                   31U                                          /*!< USB EP2 CFG: ACT_RX Bit Offset */
#define USB_EP2_CFG_ACT_RX_VAL(regval)               (BIT(31) & ((uint32_t)(regval) << 31))        /*!< USB EP2 CFG: ACT_RX Bit Value */
#define USB_EP2_CFG_ACT_RX_TX                         0x0UL                                             /*!< TX */
#define USB_EP2_CFG_ACT_RX_RX                         BIT(31)                                                  /*!< RX */

/**
  * \brief Check the USB ep2_cfg act_rx bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid act_rx bit.
  * \retval 1 This is a valid act_rx bit.
  */
#define IS_USB_EP2_CFG_ACT_RX(regval)                 (\
                                           ((regval) == USB_EP2_CFG_ACT_RX_TX                  ) || \
                                           ((regval) == USB_EP2_CFG_ACT_RX_RX                  )  \
                                                 )

 /* ===== USB EP2_REQ_PKT_CNT Register definition ===== */
#define USB_EP2_REQ_PKT_CNT_REQ_PKT_COUNT_MASK           BITS(0,15)                                   /*!< USB EP2 REQ PKT CNT: REQ_PKT_COUNT Bit Mask */
#define USB_EP2_REQ_PKT_CNT_REQ_PKT_COUNT_OFS            0U                                          /*!< USB EP2 REQ PKT CNT: REQ_PKT_COUNT Bit Offset */
#define USB_EP2_REQ_PKT_CNT_REQ_PKT_COUNT(regval)        (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< USB EP2 REQ PKT CNT: REQ_PKT_COUNT Bit Value */
#define USB_EP2_REQ_PKT_CNT_RSVD_16_31                   BITS(16,31)

 /* ===== USB EP2_EPX_TRAN Register definition ===== */
#define USB_EP2_EPX_TRAN_TXRX_MAX_PLD_MASK            BITS(0,10)                                   /*!< USB EP2 EPX TRAN: TXRX_MAX_PLD Bit Mask */
#define USB_EP2_EPX_TRAN_TXRX_MAX_PLD_OFS             0U                                          /*!< USB EP2 EPX TRAN: TXRX_MAX_PLD Bit Offset */
#define USB_EP2_EPX_TRAN_TXRX_MAX_PLD(regval)         (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< USB EP2 EPX TRAN: TXRX_MAX_PLD Bit Value */
#define USB_EP2_EPX_TRAN_RSVD_11_11                   BIT(11)                                      /*!< Reserved */
#define USB_EP2_EPX_TRAN_TXRX_MAX_NUM_MASK            BITS(12,13)                                   /*!< USB EP2 EPX TRAN: TXRX_MAX_NUM Bit Mask */
#define USB_EP2_EPX_TRAN_TXRX_MAX_NUM_OFS             12U                                          /*!< USB EP2 EPX TRAN: TXRX_MAX_NUM Bit Offset */
#define USB_EP2_EPX_TRAN_TXRX_MAX_NUM(regval)         (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< USB EP2 EPX TRAN: TXRX_MAX_NUM Bit Value */
#define USB_EP2_EPX_TRAN_RSVD_14_15                   BITS(14,15)
#define USB_EP2_EPX_TRAN_TXRX_PRTCL_MASK              BITS(16,17)                                   /*!< USB EP2 EPX TRAN: TXRX_PRTCL Bit Mask */
#define USB_EP2_EPX_TRAN_TXRX_PRTCL_OFS               16U                                          /*!< USB EP2 EPX TRAN: TXRX_PRTCL Bit Offset */
#define USB_EP2_EPX_TRAN_TXRX_PRTCL(regval)           (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< USB EP2 EPX TRAN: TXRX_PRTCL Bit Value */
#define USB_EP2_EPX_TRAN_TXRX_PRTCL_UNUSED                 USB_EP2_EPX_TRAN_TXRX_PRTCL(0)                                          /*!< UNUSED */
#define USB_EP2_EPX_TRAN_TXRX_PRTCL_ISOCHRONOUS             USB_EP2_EPX_TRAN_TXRX_PRTCL(1)                                          /*!< ISOCHRONOUS */
#define USB_EP2_EPX_TRAN_TXRX_PRTCL_BULK                   USB_EP2_EPX_TRAN_TXRX_PRTCL(2)                                          /*!< BULK */
#define USB_EP2_EPX_TRAN_TXRX_PRTCL_INTERRUPT              USB_EP2_EPX_TRAN_TXRX_PRTCL(3)                                          /*!< INTERRUPT */

/**
  * \brief Check the USB ep2_epx_tran txrx_prtcl bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid txrx_prtcl bits.
  * \retval 1 This is a valid txrx_prtcl bits.
  */
#define IS_USB_EP2_EPX_TRAN_TXRX_PRTCL(regval)             (\
                                       ((regval) == USB_EP2_EPX_TRAN_TXRX_PRTCL_UNUSED              ) || \
                                       ((regval) == USB_EP2_EPX_TRAN_TXRX_PRTCL_ISOCHRONOUS         ) || \
                                       ((regval) == USB_EP2_EPX_TRAN_TXRX_PRTCL_BULK                ) || \
                                       ((regval) == USB_EP2_EPX_TRAN_TXRX_PRTCL_INTERRUPT           )  \
                                                 )

#define USB_EP2_EPX_TRAN_RSVD_18_19                   BITS(18,19)
#define USB_EP2_EPX_TRAN_TXRX_EP_MASK                 BITS(20,23)                                   /*!< USB EP2 EPX TRAN: TXRX_EP Bit Mask */
#define USB_EP2_EPX_TRAN_TXRX_EP_OFS                  20U                                          /*!< USB EP2 EPX TRAN: TXRX_EP Bit Offset */
#define USB_EP2_EPX_TRAN_TXRX_EP(regval)              (BITS(20,23) & ((uint32_t)(regval) << 20))        /*!< USB EP2 EPX TRAN: TXRX_EP Bit Value */
#define USB_EP2_EPX_TRAN_TXRX_INTVAL_MASK             BITS(24,31)                                   /*!< USB EP2 EPX TRAN: TXRX_INTVAL Bit Mask */
#define USB_EP2_EPX_TRAN_TXRX_INTVAL_OFS              24U                                          /*!< USB EP2 EPX TRAN: TXRX_INTVAL Bit Offset */
#define USB_EP2_EPX_TRAN_TXRX_INTVAL(regval)          (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< USB EP2 EPX TRAN: TXRX_INTVAL Bit Value */

 /* ===== USB EP2_RX_BYTES Register definition ===== */
#define USB_EP2_RX_BYTES_RX_BYTES                     BITS(0,14)
#define USB_EP2_RX_BYTES_RSVD_15_31                   BITS(15,31)

 /* ===== USB EP2_TX_BYTES Register definition ===== */
#define USB_EP2_TX_BYTES_TX_BYTES                     BITS(0,14)
#define USB_EP2_TX_BYTES_RSVD_15_31                   BITS(15,31)

 /* ===== USB EP2_DETAIL_INT_ST Register definition ===== */
#define USB_EP2_DETAIL_INT_ST_SENT_STALL                   BIT(0)                                      /*!< Only valid when act as a peripheral. Controller has sent STALL handshake to host. This bit would be cleared after CPU read it. */
#define USB_EP2_DETAIL_INT_ST_SENT_STALL_OFS               0U                                          /*!< USB EP2 DETAIL INT ST: SENT_STALL Bit Offset */
#define USB_EP2_DETAIL_INT_ST_SENT_STALL_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP2 DETAIL INT ST: SENT_STALL Bit Value */
#define USB_EP2_DETAIL_INT_ST_RCV_STALL                    BIT(1)                                      /*!< Only valid when act as a host. Controller has received STALL handshake. This bit would be cleared after CPU clear it. */
#define USB_EP2_DETAIL_INT_ST_RCV_STALL_OFS                1U                                          /*!< USB EP2 DETAIL INT ST: RCV_STALL Bit Offset */
#define USB_EP2_DETAIL_INT_ST_RCV_STALL_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP2 DETAIL INT ST: RCV_STALL Bit Value */
#define USB_EP2_DETAIL_INT_ST_NO_RSP_ERR                   BIT(2)                                      /*!< Only valid when act as a host. This bit will be set when three attempts have been made to perform a transaction with no response from the peripheral. It would be cleared automatically after CPU read it. */
#define USB_EP2_DETAIL_INT_ST_NO_RSP_ERR_OFS               2U                                          /*!< USB EP2 DETAIL INT ST: NO_RSP_ERR Bit Offset */
#define USB_EP2_DETAIL_INT_ST_NO_RSP_ERR_VAL(regval)           (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB EP2 DETAIL INT ST: NO_RSP_ERR Bit Value */
#define USB_EP2_DETAIL_INT_ST_NAK_TIMEOUT                  BIT(3)                                      /*!< Only valid when act as a host. Controller set this bit when receive NAK for longer than the time configured in NAKLimit. It would be cleared automatically after CPU read it. */
#define USB_EP2_DETAIL_INT_ST_NAK_TIMEOUT_OFS              3U                                          /*!< USB EP2 DETAIL INT ST: NAK_TIMEOUT Bit Offset */
#define USB_EP2_DETAIL_INT_ST_NAK_TIMEOUT_VAL(regval)          (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP2 DETAIL INT ST: NAK_TIMEOUT Bit Value */
#define USB_EP2_DETAIL_INT_ST_INT_RCV_NAK                  BIT(4)                                      /*!< Only valid when act as a host in interrupt mode. Receive NAK from peripheral. Not issue further transactions for that endpoint until the next microframe. */
#define USB_EP2_DETAIL_INT_ST_INT_RCV_NAK_OFS              4U                                          /*!< USB EP2 DETAIL INT ST: INT_RCV_NAK Bit Offset */
#define USB_EP2_DETAIL_INT_ST_INT_RCV_NAK_VAL(regval)          (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP2 DETAIL INT ST: INT_RCV_NAK Bit Value */
#define USB_EP2_DETAIL_INT_ST_SPLIT_EP_HALTED              BIT(5)                                      /*!< Only valid when act as a host in split transaction.  Peripheral endpoint halted. */
#define USB_EP2_DETAIL_INT_ST_SPLIT_EP_HALTED_OFS          5U                                          /*!< USB EP2 DETAIL INT ST: SPLIT_EP_HALTED Bit Offset */
#define USB_EP2_DETAIL_INT_ST_SPLIT_EP_HALTED_VAL(regval)      (BIT(5) & ((uint32_t)(regval) << 5))        /*!< USB EP2 DETAIL INT ST: SPLIT_EP_HALTED Bit Value */
#define USB_EP2_DETAIL_INT_ST_RSVD_6_12                    BITS(6,12)
#define USB_EP2_DETAIL_INT_ST_ISO_OVERLEN_ERR              BIT(13)                                      /*!< Only valid when in RX direction. Controller set this bit when received packet length is more than configured TxRxMaxPayload. */
#define USB_EP2_DETAIL_INT_ST_ISO_OVERLEN_ERR_OFS          13U                                          /*!< USB EP2 DETAIL INT ST: ISO_OVERLEN_ERR Bit Offset */
#define USB_EP2_DETAIL_INT_ST_ISO_OVERLEN_ERR_VAL(regval)      (BIT(13) & ((uint32_t)(regval) << 13))        /*!< USB EP2 DETAIL INT ST: ISO_OVERLEN_ERR Bit Value */
#define USB_EP2_DETAIL_INT_ST_ISO_TIMEOUT                  BIT(14)                                      /*!< Only valid when in RX direction. Controller set this bit when waiting data timeout. */
#define USB_EP2_DETAIL_INT_ST_ISO_TIMEOUT_OFS              14U                                          /*!< USB EP2 DETAIL INT ST: ISO_TIMEOUT Bit Offset */
#define USB_EP2_DETAIL_INT_ST_ISO_TIMEOUT_VAL(regval)          (BIT(14) & ((uint32_t)(regval) << 14))        /*!< USB EP2 DETAIL INT ST: ISO_TIMEOUT Bit Value */
#define USB_EP2_DETAIL_INT_ST_ISO_LEN_ERR                  BIT(15)                                      /*!< Only valid when in RX direction. Controller set this bit when receive short packet. */
#define USB_EP2_DETAIL_INT_ST_ISO_LEN_ERR_OFS              15U                                          /*!< USB EP2 DETAIL INT ST: ISO_LEN_ERR Bit Offset */
#define USB_EP2_DETAIL_INT_ST_ISO_LEN_ERR_VAL(regval)          (BIT(15) & ((uint32_t)(regval) << 15))        /*!< USB EP2 DETAIL INT ST: ISO_LEN_ERR Bit Value */
#define USB_EP2_DETAIL_INT_ST_ISO_OVRFLOW                  BIT(16)                                      /*!< Only valid when act as peripheral and in RX direction. Controller set this bit when RX FIFO cannot receive a OUT packet. CPU could write zero to clear it. */
#define USB_EP2_DETAIL_INT_ST_ISO_OVRFLOW_OFS              16U                                          /*!< USB EP2 DETAIL INT ST: ISO_OVRFLOW Bit Offset */
#define USB_EP2_DETAIL_INT_ST_ISO_OVRFLOW_VAL(regval)          (BIT(16) & ((uint32_t)(regval) << 16))        /*!< USB EP2 DETAIL INT ST: ISO_OVRFLOW Bit Value */
#define USB_EP2_DETAIL_INT_ST_ISO_PID_ERR                  BIT(17)                                      /*!< Only valid when work in RX direction and ISO mode. Controller set this bit to indicate PID Error received. CPU could write zero to clear it. */
#define USB_EP2_DETAIL_INT_ST_ISO_PID_ERR_OFS              17U                                          /*!< USB EP2 DETAIL INT ST: ISO_PID_ERR Bit Offset */
#define USB_EP2_DETAIL_INT_ST_ISO_PID_ERR_VAL(regval)          (BIT(17) & ((uint32_t)(regval) << 17))        /*!< USB EP2 DETAIL INT ST: ISO_PID_ERR Bit Value */
#define USB_EP2_DETAIL_INT_ST_ISO_DATA_ERR                 BIT(18)                                      /*!< Only valid when work in RX direction and ISO mode. Controller set this bit when packet has a CRC error or bit-stuff error. CPU could write zero to clear it. */
#define USB_EP2_DETAIL_INT_ST_ISO_DATA_ERR_OFS             18U                                          /*!< USB EP2 DETAIL INT ST: ISO_DATA_ERR Bit Offset */
#define USB_EP2_DETAIL_INT_ST_ISO_DATA_ERR_VAL(regval)         (BIT(18) & ((uint32_t)(regval) << 18))        /*!< USB EP2 DETAIL INT ST: ISO_DATA_ERR Bit Value */
#define USB_EP2_DETAIL_INT_ST_ISO_INSUFF_RX                BIT(19)                                      /*!< Only valid when work in RX direction and ISO mode. Controller set this bit to indicate insufficient OUT token received from host. CPU could write zero to clear it. */
#define USB_EP2_DETAIL_INT_ST_ISO_INSUFF_RX_OFS            19U                                          /*!< USB EP2 DETAIL INT ST: ISO_INSUFF_RX Bit Offset */
#define USB_EP2_DETAIL_INT_ST_ISO_INSUFF_RX_VAL(regval)        (BIT(19) & ((uint32_t)(regval) << 19))        /*!< USB EP2 DETAIL INT ST: ISO_INSUFF_RX Bit Value */
#define USB_EP2_DETAIL_INT_ST_SET_RX_PKTRDY                BIT(20)                                      /*!< Controller set this bit after a packet has been received. CPU clear it after read the packet. */
#define USB_EP2_DETAIL_INT_ST_SET_RX_PKTRDY_OFS            20U                                          /*!< USB EP2 DETAIL INT ST: SET_RX_PKTRDY Bit Offset */
#define USB_EP2_DETAIL_INT_ST_SET_RX_PKTRDY_VAL(regval)        (BIT(20) & ((uint32_t)(regval) << 20))        /*!< USB EP2 DETAIL INT ST: SET_RX_PKTRDY Bit Value */
#define USB_EP2_DETAIL_INT_ST_RXFIFO_UNDERFLOW             BIT(21)                                      /*!< RX FIFO is underflow. */
#define USB_EP2_DETAIL_INT_ST_RXFIFO_UNDERFLOW_OFS         21U                                          /*!< USB EP2 DETAIL INT ST: RXFIFO_UNDERFLOW Bit Offset */
#define USB_EP2_DETAIL_INT_ST_RXFIFO_UNDERFLOW_VAL(regval)     (BIT(21) & ((uint32_t)(regval) << 21))        /*!< USB EP2 DETAIL INT ST: RXFIFO_UNDERFLOW Bit Value */
#define USB_EP2_DETAIL_INT_ST_RSVD_22_22                   BIT(22)                                      /*!< Reserved */
#define USB_EP2_DETAIL_INT_ST_ISO_LESS_DATA                BIT(23)                                      /*!< Only valid when act as peripheral and in TX direction. Controller set this bit to indicate TX data in FIFO is less than TxRxMaxNum in Isochronous Mode. */
#define USB_EP2_DETAIL_INT_ST_ISO_LESS_DATA_OFS            23U                                          /*!< USB EP2 DETAIL INT ST: ISO_LESS_DATA Bit Offset */
#define USB_EP2_DETAIL_INT_ST_ISO_LESS_DATA_VAL(regval)        (BIT(23) & ((uint32_t)(regval) << 23))        /*!< USB EP2 DETAIL INT ST: ISO_LESS_DATA Bit Value */
#define USB_EP2_DETAIL_INT_ST_ISO_INSUFF_TX                BIT(24)                                      /*!< Only valid when act as peripheral and in TX direction. Controller set this bit to indicate insufficient IN token received from host in Isochronous Mode. CPU could write zero to clear it. */
#define USB_EP2_DETAIL_INT_ST_ISO_INSUFF_TX_OFS            24U                                          /*!< USB EP2 DETAIL INT ST: ISO_INSUFF_TX Bit Offset */
#define USB_EP2_DETAIL_INT_ST_ISO_INSUFF_TX_VAL(regval)        (BIT(24) & ((uint32_t)(regval) << 24))        /*!< USB EP2 DETAIL INT ST: ISO_INSUFF_TX Bit Value */
#define USB_EP2_DETAIL_INT_ST_INCOMP_TX                    BIT(25)                                      /*!< Only valid when act as host and in TX direction. Controller set this bit to indicate no response received from peripheral when transmit in interrupt mode. CPU could write zero to clear it. */
#define USB_EP2_DETAIL_INT_ST_INCOMP_TX_OFS                25U                                          /*!< USB EP2 DETAIL INT ST: INCOMP_TX Bit Offset */
#define USB_EP2_DETAIL_INT_ST_INCOMP_TX_VAL(regval)            (BIT(25) & ((uint32_t)(regval) << 25))        /*!< USB EP2 DETAIL INT ST: INCOMP_TX Bit Value */
#define USB_EP2_DETAIL_INT_ST_DATA_NOT_RDY                 BIT(26)                                      /*!< Only valid when act as peripheral and in TX direction. Controller set this bit if a IN token received but TxPktRdy not set. CPU could write zero to clear it. */
#define USB_EP2_DETAIL_INT_ST_DATA_NOT_RDY_OFS             26U                                          /*!< USB EP2 DETAIL INT ST: DATA_NOT_RDY Bit Offset */
#define USB_EP2_DETAIL_INT_ST_DATA_NOT_RDY_VAL(regval)         (BIT(26) & ((uint32_t)(regval) << 26))        /*!< USB EP2 DETAIL INT ST: DATA_NOT_RDY Bit Value */
#define USB_EP2_DETAIL_INT_ST_TXFIFO_OVRFLOW               BIT(27)                                      /*!< TX FIFO is overflow because CPU write more data than the FIFO could get. */
#define USB_EP2_DETAIL_INT_ST_TXFIFO_OVRFLOW_OFS           27U                                          /*!< USB EP2 DETAIL INT ST: TXFIFO_OVRFLOW Bit Offset */
#define USB_EP2_DETAIL_INT_ST_TXFIFO_OVRFLOW_VAL(regval)       (BIT(27) & ((uint32_t)(regval) << 27))        /*!< USB EP2 DETAIL INT ST: TXFIFO_OVRFLOW Bit Value */
#define USB_EP2_DETAIL_INT_ST_CLR_TX_PKTRDY                BIT(28)                                      /*!< Controller would set it after unload all packets from FIFO. */
#define USB_EP2_DETAIL_INT_ST_CLR_TX_PKTRDY_OFS            28U                                          /*!< USB EP2 DETAIL INT ST: CLR_TX_PKTRDY Bit Offset */
#define USB_EP2_DETAIL_INT_ST_CLR_TX_PKTRDY_VAL(regval)        (BIT(28) & ((uint32_t)(regval) << 28))        /*!< USB EP2 DETAIL INT ST: CLR_TX_PKTRDY Bit Value */
#define USB_EP2_DETAIL_INT_ST_RSVC_29_31                   BITS(29,31)

 /* ===== USB EP2_DETAIL_INT_EN Register definition ===== */
#define USB_EP2_DETAIL_INT_EN_SENT_STALL                   BIT(0)                                      /*!< Stall token has been sent interrupt enable. */
#define USB_EP2_DETAIL_INT_EN_SENT_STALL_OFS               0U                                          /*!< USB EP2 DETAIL INT EN: SENT_STALL Bit Offset */
#define USB_EP2_DETAIL_INT_EN_SENT_STALL_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP2 DETAIL INT EN: SENT_STALL Bit Value */
#define USB_EP2_DETAIL_INT_EN_RCV_STALL                    BIT(1)                                      /*!< Receive STALL interrupt enable. */
#define USB_EP2_DETAIL_INT_EN_RCV_STALL_OFS                1U                                          /*!< USB EP2 DETAIL INT EN: RCV_STALL Bit Offset */
#define USB_EP2_DETAIL_INT_EN_RCV_STALL_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP2 DETAIL INT EN: RCV_STALL Bit Value */
#define USB_EP2_DETAIL_INT_EN_NO_RSP_ERR                   BIT(2)                                      /*!< No response error interrupt enable. */
#define USB_EP2_DETAIL_INT_EN_NO_RSP_ERR_OFS               2U                                          /*!< USB EP2 DETAIL INT EN: NO_RSP_ERR Bit Offset */
#define USB_EP2_DETAIL_INT_EN_NO_RSP_ERR_VAL(regval)           (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB EP2 DETAIL INT EN: NO_RSP_ERR Bit Value */
#define USB_EP2_DETAIL_INT_EN_NAK_TIMEOUT                  BIT(3)                                      /*!< Receive NAK timeout interrupt enable. */
#define USB_EP2_DETAIL_INT_EN_NAK_TIMEOUT_OFS              3U                                          /*!< USB EP2 DETAIL INT EN: NAK_TIMEOUT Bit Offset */
#define USB_EP2_DETAIL_INT_EN_NAK_TIMEOUT_VAL(regval)          (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP2 DETAIL INT EN: NAK_TIMEOUT Bit Value */
#define USB_EP2_DETAIL_INT_EN_INT_RCV_NAK                  BIT(4)                                      /*!< Receive NAK from peripheral interrupt enable. */
#define USB_EP2_DETAIL_INT_EN_INT_RCV_NAK_OFS              4U                                          /*!< USB EP2 DETAIL INT EN: INT_RCV_NAK Bit Offset */
#define USB_EP2_DETAIL_INT_EN_INT_RCV_NAK_VAL(regval)          (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP2 DETAIL INT EN: INT_RCV_NAK Bit Value */
#define USB_EP2_DETAIL_INT_EN_SPLIT_EP_HALTED              BIT(5)                                      /*!< Endpoint halted interrupt enable. */
#define USB_EP2_DETAIL_INT_EN_SPLIT_EP_HALTED_OFS          5U                                          /*!< USB EP2 DETAIL INT EN: SPLIT_EP_HALTED Bit Offset */
#define USB_EP2_DETAIL_INT_EN_SPLIT_EP_HALTED_VAL(regval)      (BIT(5) & ((uint32_t)(regval) << 5))        /*!< USB EP2 DETAIL INT EN: SPLIT_EP_HALTED Bit Value */
#define USB_EP2_DETAIL_INT_EN_RSVD_6_12                    BITS(6,12)
#define USB_EP2_DETAIL_INT_EN_ISO_OVERLEN_ERR              BIT(13)                                      /*!< Over-length error found in receive packet interrupt enable. */
#define USB_EP2_DETAIL_INT_EN_ISO_OVERLEN_ERR_OFS          13U                                          /*!< USB EP2 DETAIL INT EN: ISO_OVERLEN_ERR Bit Offset */
#define USB_EP2_DETAIL_INT_EN_ISO_OVERLEN_ERR_VAL(regval)      (BIT(13) & ((uint32_t)(regval) << 13))        /*!< USB EP2 DETAIL INT EN: ISO_OVERLEN_ERR Bit Value */
#define USB_EP2_DETAIL_INT_EN_ISO_TIMEOUT                  BIT(14)                                      /*!< Timeout error found in receive packet interrupt enable. */
#define USB_EP2_DETAIL_INT_EN_ISO_TIMEOUT_OFS              14U                                          /*!< USB EP2 DETAIL INT EN: ISO_TIMEOUT Bit Offset */
#define USB_EP2_DETAIL_INT_EN_ISO_TIMEOUT_VAL(regval)          (BIT(14) & ((uint32_t)(regval) << 14))        /*!< USB EP2 DETAIL INT EN: ISO_TIMEOUT Bit Value */
#define USB_EP2_DETAIL_INT_EN_ISO_LEN_ERR                  BIT(15)                                      /*!< Short packet error found in receive packet interrupt enable. */
#define USB_EP2_DETAIL_INT_EN_ISO_LEN_ERR_OFS              15U                                          /*!< USB EP2 DETAIL INT EN: ISO_LEN_ERR Bit Offset */
#define USB_EP2_DETAIL_INT_EN_ISO_LEN_ERR_VAL(regval)          (BIT(15) & ((uint32_t)(regval) << 15))        /*!< USB EP2 DETAIL INT EN: ISO_LEN_ERR Bit Value */
#define USB_EP2_DETAIL_INT_EN_ISO_OVRFLOW                  BIT(16)                                      /*!< More transaction request occurred interrupt enable. */
#define USB_EP2_DETAIL_INT_EN_ISO_OVRFLOW_OFS              16U                                          /*!< USB EP2 DETAIL INT EN: ISO_OVRFLOW Bit Offset */
#define USB_EP2_DETAIL_INT_EN_ISO_OVRFLOW_VAL(regval)          (BIT(16) & ((uint32_t)(regval) << 16))        /*!< USB EP2 DETAIL INT EN: ISO_OVRFLOW Bit Value */
#define USB_EP2_DETAIL_INT_EN_ISO_PID_ERR                  BIT(17)                                      /*!< PID error found in receive packet interrupt enable. */
#define USB_EP2_DETAIL_INT_EN_ISO_PID_ERR_OFS              17U                                          /*!< USB EP2 DETAIL INT EN: ISO_PID_ERR Bit Offset */
#define USB_EP2_DETAIL_INT_EN_ISO_PID_ERR_VAL(regval)          (BIT(17) & ((uint32_t)(regval) << 17))        /*!< USB EP2 DETAIL INT EN: ISO_PID_ERR Bit Value */
#define USB_EP2_DETAIL_INT_EN_ISO_DATA_ERR                 BIT(18)                                      /*!< CRC error found in receive packet interrupt enable. */
#define USB_EP2_DETAIL_INT_EN_ISO_DATA_ERR_OFS             18U                                          /*!< USB EP2 DETAIL INT EN: ISO_DATA_ERR Bit Offset */
#define USB_EP2_DETAIL_INT_EN_ISO_DATA_ERR_VAL(regval)         (BIT(18) & ((uint32_t)(regval) << 18))        /*!< USB EP2 DETAIL INT EN: ISO_DATA_ERR Bit Value */
#define USB_EP2_DETAIL_INT_EN_ISO_INSUFF_RX                BIT(19)                                      /*!< Insufficient OUT token received from host interrupt enable. */
#define USB_EP2_DETAIL_INT_EN_ISO_INSUFF_RX_OFS            19U                                          /*!< USB EP2 DETAIL INT EN: ISO_INSUFF_RX Bit Offset */
#define USB_EP2_DETAIL_INT_EN_ISO_INSUFF_RX_VAL(regval)        (BIT(19) & ((uint32_t)(regval) << 19))        /*!< USB EP2 DETAIL INT EN: ISO_INSUFF_RX Bit Value */
#define USB_EP2_DETAIL_INT_EN_SET_RX_PKTRDY                BIT(20)                                      /*!< Set RxPktRdy interrupt enable. */
#define USB_EP2_DETAIL_INT_EN_SET_RX_PKTRDY_OFS            20U                                          /*!< USB EP2 DETAIL INT EN: SET_RX_PKTRDY Bit Offset */
#define USB_EP2_DETAIL_INT_EN_SET_RX_PKTRDY_VAL(regval)        (BIT(20) & ((uint32_t)(regval) << 20))        /*!< USB EP2 DETAIL INT EN: SET_RX_PKTRDY Bit Value */
#define USB_EP2_DETAIL_INT_EN_RXFIFO_UNDERFLOW             BIT(21)                                      /*!< RX FIFO underflow interrupt enable. */
#define USB_EP2_DETAIL_INT_EN_RXFIFO_UNDERFLOW_OFS         21U                                          /*!< USB EP2 DETAIL INT EN: RXFIFO_UNDERFLOW Bit Offset */
#define USB_EP2_DETAIL_INT_EN_RXFIFO_UNDERFLOW_VAL(regval)     (BIT(21) & ((uint32_t)(regval) << 21))        /*!< USB EP2 DETAIL INT EN: RXFIFO_UNDERFLOW Bit Value */
#define USB_EP2_DETAIL_INT_EN_RSVD_22_22                   BIT(22)                                      /*!< Reserved */
#define USB_EP2_DETAIL_INT_EN_ISO_LESS_DATA                BIT(23)                                      /*!< TX data in FIFO is less than TXRX_MAX_NUM interrupt enable. */
#define USB_EP2_DETAIL_INT_EN_ISO_LESS_DATA_OFS            23U                                          /*!< USB EP2 DETAIL INT EN: ISO_LESS_DATA Bit Offset */
#define USB_EP2_DETAIL_INT_EN_ISO_LESS_DATA_VAL(regval)        (BIT(23) & ((uint32_t)(regval) << 23))        /*!< USB EP2 DETAIL INT EN: ISO_LESS_DATA Bit Value */
#define USB_EP2_DETAIL_INT_EN_ISO_INSUFF_TX                BIT(24)                                      /*!< Insufficient IN token received from host interrupt enable. */
#define USB_EP2_DETAIL_INT_EN_ISO_INSUFF_TX_OFS            24U                                          /*!< USB EP2 DETAIL INT EN: ISO_INSUFF_TX Bit Offset */
#define USB_EP2_DETAIL_INT_EN_ISO_INSUFF_TX_VAL(regval)        (BIT(24) & ((uint32_t)(regval) << 24))        /*!< USB EP2 DETAIL INT EN: ISO_INSUFF_TX Bit Value */
#define USB_EP2_DETAIL_INT_EN_INCOMP_TX                    BIT(25)                                      /*!< No response received interrupt enable. */
#define USB_EP2_DETAIL_INT_EN_INCOMP_TX_OFS                25U                                          /*!< USB EP2 DETAIL INT EN: INCOMP_TX Bit Offset */
#define USB_EP2_DETAIL_INT_EN_INCOMP_TX_VAL(regval)            (BIT(25) & ((uint32_t)(regval) << 25))        /*!< USB EP2 DETAIL INT EN: INCOMP_TX Bit Value */
#define USB_EP2_DETAIL_INT_EN_DATA_NOT_RDY                 BIT(26)                                      /*!< Data not ready when receive IN token interrupt enable. */
#define USB_EP2_DETAIL_INT_EN_DATA_NOT_RDY_OFS             26U                                          /*!< USB EP2 DETAIL INT EN: DATA_NOT_RDY Bit Offset */
#define USB_EP2_DETAIL_INT_EN_DATA_NOT_RDY_VAL(regval)         (BIT(26) & ((uint32_t)(regval) << 26))        /*!< USB EP2 DETAIL INT EN: DATA_NOT_RDY Bit Value */
#define USB_EP2_DETAIL_INT_EN_TXFIFO_OVRFLOW               BIT(27)                                      /*!< TX FIFO overflow interrupt enable. */
#define USB_EP2_DETAIL_INT_EN_TXFIFO_OVRFLOW_OFS           27U                                          /*!< USB EP2 DETAIL INT EN: TXFIFO_OVRFLOW Bit Offset */
#define USB_EP2_DETAIL_INT_EN_TXFIFO_OVRFLOW_VAL(regval)       (BIT(27) & ((uint32_t)(regval) << 27))        /*!< USB EP2 DETAIL INT EN: TXFIFO_OVRFLOW Bit Value */
#define USB_EP2_DETAIL_INT_EN_CLR_TX_PKTRDY                BIT(28)                                      /*!< Clear TxPktRdy interrupt enable. */
#define USB_EP2_DETAIL_INT_EN_CLR_TX_PKTRDY_OFS            28U                                          /*!< USB EP2 DETAIL INT EN: CLR_TX_PKTRDY Bit Offset */
#define USB_EP2_DETAIL_INT_EN_CLR_TX_PKTRDY_VAL(regval)        (BIT(28) & ((uint32_t)(regval) << 28))        /*!< USB EP2 DETAIL INT EN: CLR_TX_PKTRDY Bit Value */
#define USB_EP2_DETAIL_INT_EN_RSVD_29_31                   BITS(29,31)

 /* ===== USB EP3_FIFO_ENTRY Register definition ===== */
#define USB_EP3_FIFO_ENTRY_EP_FIFO_ENTRY_MASK           BITS(0,31)                                   /*!< USB EP3 FIFO ENTRY: EP_FIFO_ENTRY Bit Mask */
#define USB_EP3_FIFO_ENTRY_EP_FIFO_ENTRY_OFS            0U                                          /*!< USB EP3 FIFO ENTRY: EP_FIFO_ENTRY Bit Offset */
#define USB_EP3_FIFO_ENTRY_EP_FIFO_ENTRY(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< USB EP3 FIFO ENTRY: EP_FIFO_ENTRY Bit Value */

 /* ===== USB EP3_FIFO_SIZE_ADDR Register definition ===== */
#define USB_EP3_FIFO_SIZE_ADDR_FIFO_SIZE_MASK               BITS(0,3)                                   /*!< USB EP3 FIFO SIZE ADDR: FIFO_SIZE Bit Mask */
#define USB_EP3_FIFO_SIZE_ADDR_FIFO_SIZE_OFS                0U                                          /*!< USB EP3 FIFO SIZE ADDR: FIFO_SIZE Bit Offset */
#define USB_EP3_FIFO_SIZE_ADDR_FIFO_SIZE(regval)            (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< USB EP3 FIFO SIZE ADDR: FIFO_SIZE Bit Value */
#define USB_EP3_FIFO_SIZE_ADDR_FIFO_START_ADDR_MASK         BITS(4,14)                                   /*!< USB EP3 FIFO SIZE ADDR: FIFO_START_ADDR Bit Mask */
#define USB_EP3_FIFO_SIZE_ADDR_FIFO_START_ADDR_OFS          4U                                          /*!< USB EP3 FIFO SIZE ADDR: FIFO_START_ADDR Bit Offset */
#define USB_EP3_FIFO_SIZE_ADDR_FIFO_START_ADDR(regval)      (BITS(4,14) & ((uint32_t)(regval) << 4))        /*!< USB EP3 FIFO SIZE ADDR: FIFO_START_ADDR Bit Value */
#define USB_EP3_FIFO_SIZE_ADDR_RSVD_15_30                   BITS(15,30)
#define USB_EP3_FIFO_SIZE_ADDR_FLUSH_FIFO                   BIT(31)                                      /*!< Flush FIFO for EP. It would be cleared automatically after CPU set it. */
#define USB_EP3_FIFO_SIZE_ADDR_FLUSH_FIFO_OFS               31U                                          /*!< USB EP3 FIFO SIZE ADDR: FLUSH_FIFO Bit Offset */
#define USB_EP3_FIFO_SIZE_ADDR_FLUSH_FIFO_VAL(regval)           (BIT(31) & ((uint32_t)(regval) << 31))        /*!< USB EP3 FIFO SIZE ADDR: FLUSH_FIFO Bit Value */

 /* ===== USB EP3_COM_CFG Register definition ===== */
#define USB_EP3_COM_CFG_CLR_ERR_CNT_RCV_NAK          BIT(0)                                      /*!< Clear error count after receive NAK when in HUB split transaction. */
#define USB_EP3_COM_CFG_CLR_ERR_CNT_RCV_NAK_OFS      0U                                          /*!< USB EP3 COM CFG: CLR_ERR_CNT_RCV_NAK Bit Offset */
#define USB_EP3_COM_CFG_CLR_ERR_CNT_RCV_NAK_VAL(regval)  (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP3 COM CFG: CLR_ERR_CNT_RCV_NAK Bit Value */
#define USB_EP3_COM_CFG_SEND_STALL                   BIT(1)                                      /*!< Only valid when act as a peripheral. CPU set this bit to send a STALL handshake to host. After STALL handshake has been sent, this bit would be cleared. */
#define USB_EP3_COM_CFG_SEND_STALL_OFS               1U                                          /*!< USB EP3 COM CFG: SEND_STALL Bit Offset */
#define USB_EP3_COM_CFG_SEND_STALL_VAL(regval)           (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP3 COM CFG: SEND_STALL Bit Value */
#define USB_EP3_COM_CFG_RSVD_2_2                     BIT(2)                                      /*!< Reserved */
#define USB_EP3_COM_CFG_DIS_PING                     BIT(3)                                      /*!< Only valid when act as a host. CPU set this bit to instruct controller not issue PING tokens in the transaction. */
#define USB_EP3_COM_CFG_DIS_PING_OFS                 3U                                          /*!< USB EP3 COM CFG: DIS_PING Bit Offset */
#define USB_EP3_COM_CFG_DIS_PING_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP3 COM CFG: DIS_PING Bit Value */
#define USB_EP3_COM_CFG_REQ_IN                       BIT(4)                                      /*!< Only valid when act as a host. CPU set this bit to request IN transaction. It is cleared when RxPktRdy is set. */
#define USB_EP3_COM_CFG_REQ_IN_OFS                   4U                                          /*!< USB EP3 COM CFG: REQ_IN Bit Offset */
#define USB_EP3_COM_CFG_REQ_IN_VAL(regval)               (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP3 COM CFG: REQ_IN Bit Value */
#define USB_EP3_COM_CFG_RSVD_5_5                     BIT(5)                                      /*!< Reserved */
#define USB_EP3_COM_CFG_TARGET_SPEED_MASK            BITS(6,7)                                   /*!< USB EP3 COM CFG: TARGET_SPEED Bit Mask */
#define USB_EP3_COM_CFG_TARGET_SPEED_OFS             6U                                          /*!< USB EP3 COM CFG: TARGET_SPEED Bit Offset */
#define USB_EP3_COM_CFG_TARGET_SPEED(regval)         (BITS(6,7) & ((uint32_t)(regval) << 6))        /*!< USB EP3 COM CFG: TARGET_SPEED Bit Value */
#define USB_EP3_COM_CFG_TARGET_SPEED_UNUSED               USB_EP3_COM_CFG_TARGET_SPEED(0)                                           /*!< UNUSED */
#define USB_EP3_COM_CFG_TARGET_SPEED_HIGH_SPEED             USB_EP3_COM_CFG_TARGET_SPEED(1)                                           /*!< HIGH_SPEED */
#define USB_EP3_COM_CFG_TARGET_SPEED_FULL_SPEED             USB_EP3_COM_CFG_TARGET_SPEED(2)                                           /*!< FULL_SPEED */
#define USB_EP3_COM_CFG_TARGET_SPEED_LOW_SPEED             USB_EP3_COM_CFG_TARGET_SPEED(3)                                           /*!< LOW_SPEED */

/**
  * \brief Check the USB ep3_com_cfg target_speed bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid target_speed bits.
  * \retval 1 This is a valid target_speed bits.
  */
#define IS_USB_EP3_COM_CFG_TARGET_SPEED(regval)           (\
                                     ((regval) == USB_EP3_COM_CFG_TARGET_SPEED_UNUSED              ) || \
                                     ((regval) == USB_EP3_COM_CFG_TARGET_SPEED_HIGH_SPEED          ) || \
                                     ((regval) == USB_EP3_COM_CFG_TARGET_SPEED_FULL_SPEED          ) || \
                                     ((regval) == USB_EP3_COM_CFG_TARGET_SPEED_LOW_SPEED           )  \
                                                 )

#define USB_EP3_COM_CFG_NAK_LIMIT_MASK               BITS(8,12)                                   /*!< USB EP3 COM CFG: NAK_LIMIT Bit Mask */
#define USB_EP3_COM_CFG_NAK_LIMIT_OFS                8U                                          /*!< USB EP3 COM CFG: NAK_LIMIT Bit Offset */
#define USB_EP3_COM_CFG_NAK_LIMIT(regval)            (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< USB EP3 COM CFG: NAK_LIMIT Bit Value */
#define USB_EP3_COM_CFG_RSVD_13_29                   BITS(13,29)
#define USB_EP3_COM_CFG_RX_PKT_RDY                   BIT(30)                                      /*!< Controller set this bit after a packet has been received. CPU clear it after read the packet. */
#define USB_EP3_COM_CFG_RX_PKT_RDY_OFS               30U                                          /*!< USB EP3 COM CFG: RX_PKT_RDY Bit Offset */
#define USB_EP3_COM_CFG_RX_PKT_RDY_VAL(regval)           (BIT(30) & ((uint32_t)(regval) << 30))        /*!< USB EP3 COM CFG: RX_PKT_RDY Bit Value */
#define USB_EP3_COM_CFG_TX_PKT_RDY                   BIT(31)                                      /*!< CPU set this bit after loading packet into the FIFO. It would be cleared by controller after packet has been sent. */
#define USB_EP3_COM_CFG_TX_PKT_RDY_OFS               31U                                          /*!< USB EP3 COM CFG: TX_PKT_RDY Bit Offset */
#define USB_EP3_COM_CFG_TX_PKT_RDY_VAL(regval)           (BIT(31) & ((uint32_t)(regval) << 31))        /*!< USB EP3 COM CFG: TX_PKT_RDY Bit Value */

 /* ===== USB EP3_HUB_CFG Register definition ===== */
#define USB_EP3_HUB_CFG_TARGET_FUNC_ADDR_MASK        BITS(0,6)                                   /*!< USB EP3 HUB CFG: TARGET_FUNC_ADDR Bit Mask */
#define USB_EP3_HUB_CFG_TARGET_FUNC_ADDR_OFS         0U                                          /*!< USB EP3 HUB CFG: TARGET_FUNC_ADDR Bit Offset */
#define USB_EP3_HUB_CFG_TARGET_FUNC_ADDR(regval)     (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< USB EP3 HUB CFG: TARGET_FUNC_ADDR Bit Value */
#define USB_EP3_HUB_CFG_RSVD_7_7                     BIT(7)                                      /*!< Reserved */
#define USB_EP3_HUB_CFG_HUB_PORT_MASK                BITS(8,14)                                   /*!< USB EP3 HUB CFG: HUB_PORT Bit Mask */
#define USB_EP3_HUB_CFG_HUB_PORT_OFS                 8U                                          /*!< USB EP3 HUB CFG: HUB_PORT Bit Offset */
#define USB_EP3_HUB_CFG_HUB_PORT(regval)             (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< USB EP3 HUB CFG: HUB_PORT Bit Value */
#define USB_EP3_HUB_CFG_RSVD_15_15                   BIT(15)                                      /*!< Reserved */
#define USB_EP3_HUB_CFG_HUB_ADDR_MASK                BITS(16,22)                                   /*!< USB EP3 HUB CFG: HUB_ADDR Bit Mask */
#define USB_EP3_HUB_CFG_HUB_ADDR_OFS                 16U                                          /*!< USB EP3 HUB CFG: HUB_ADDR Bit Offset */
#define USB_EP3_HUB_CFG_HUB_ADDR(regval)             (BITS(16,22) & ((uint32_t)(regval) << 16))        /*!< USB EP3 HUB CFG: HUB_ADDR Bit Value */
#define USB_EP3_HUB_CFG_MULTI_TRANS                  BIT(23)                                      /*!< Support multiple transaction. */
#define USB_EP3_HUB_CFG_MULTI_TRANS_OFS              23U                                          /*!< USB EP3 HUB CFG: MULTI_TRANS Bit Offset */
#define USB_EP3_HUB_CFG_MULTI_TRANS_VAL(regval)          (BIT(23) & ((uint32_t)(regval) << 23))        /*!< USB EP3 HUB CFG: MULTI_TRANS Bit Value */
#define USB_EP3_HUB_CFG_RSVD_24_31                   BITS(24,31)

 /* ===== USB EP3_CFG Register definition ===== */
#define USB_EP3_CFG_RSVD_0_0                     BIT(0)                                      /*!< Reserved */
#define USB_EP3_CFG_DIS_NYET                     BIT(1)                                      /*!< Only valid when act as peripheral and in RX direction. Disable send NYET handshake to host. Only valid in full-speed or low-speed mode, or Interrupt endpoints in high-speed mode. */
#define USB_EP3_CFG_DIS_NYET_OFS                 1U                                          /*!< USB EP3 CFG: DIS_NYET Bit Offset */
#define USB_EP3_CFG_DIS_NYET_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP3 CFG: DIS_NYET Bit Value */
#define USB_EP3_CFG_TRANS_AT_Y7                  BIT(2)                                      /*!< Only valid when act as host and in TX direction when perform hub split periodical transaction. Begin the hub split Isochronous or Interrupt transaction at the 7th micro frame. */
#define USB_EP3_CFG_TRANS_AT_Y7_OFS              2U                                          /*!< USB EP3 CFG: TRANS_AT_Y7 Bit Offset */
#define USB_EP3_CFG_TRANS_AT_Y7_VAL(regval)          (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB EP3 CFG: TRANS_AT_Y7 Bit Value */
#define USB_EP3_CFG_CARETTNUM                    BIT(3)                                      /*!< Only valid when act as host and in TX direction when perform hub split periodical transaction. In each micro frame, only add a new EP for transaction with the same TTNum. */
#define USB_EP3_CFG_CARETTNUM_OFS                3U                                          /*!< USB EP3 CFG: CARETTNUM Bit Offset */
#define USB_EP3_CFG_CARETTNUM_VAL(regval)            (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP3 CFG: CARETTNUM Bit Value */
#define USB_EP3_CFG_SEND_GET_ALLPKTS             BIT(4)                                      /*!< Send all packets in the EP FIFO after TxPktRdy has been set when act as TX. Or get packets with the number of TXRX_MAX_NUM and then set RxPktRdy interrupt when act as RX.  Only valid in Isochronous or Interrupt transaction. */
#define USB_EP3_CFG_SEND_GET_ALLPKTS_OFS         4U                                          /*!< USB EP3 CFG: SEND_GET_ALLPKTS Bit Offset */
#define USB_EP3_CFG_SEND_GET_ALLPKTS_VAL(regval)     (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP3 CFG: SEND_GET_ALLPKTS Bit Value */
#define USB_EP3_CFG_RSVD_5_7                     BITS(5,7)
#define USB_EP3_CFG_AUTO_REQ                     BIT(8)                                      /*!< Only valid when act as host and in RX direction. If the CPU sets this bit, the ReqIn bit will be automatically set when the RxPktRdy bit is cleared. Note: This bit is automatically cleared when a short packet is received */
#define USB_EP3_CFG_AUTO_REQ_OFS                 8U                                          /*!< USB EP3 CFG: AUTO_REQ Bit Offset */
#define USB_EP3_CFG_AUTO_REQ_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< USB EP3 CFG: AUTO_REQ Bit Value */
#define USB_EP3_CFG_RSVD_9_18                    BITS(9,18)
#define USB_EP3_CFG_AUTO_CLEAR                   BIT(19)                                      /*!< Only valid when work in RX direction and Bulk mode If CPU sets this bit, RxPktRdy would be automatically cleared when data of the maximum packet size is unloaded from the Rx FIFO. If a packet of less than the maximum packet size is unloaded, then RxPktRdy need to be cleared manually. Note: Should not be set for either high-bandwidth Isochronous or Interrupt endpoints. */
#define USB_EP3_CFG_AUTO_CLEAR_OFS               19U                                          /*!< USB EP3 CFG: AUTO_CLEAR Bit Offset */
#define USB_EP3_CFG_AUTO_CLEAR_VAL(regval)           (BIT(19) & ((uint32_t)(regval) << 19))        /*!< USB EP3 CFG: AUTO_CLEAR Bit Value */
#define USB_EP3_CFG_RX_FIFO_FULL                 BIT(20)                                      /*!< Only valid when work in RX direction. Controller set this bit when RX FIFO not available to receive one packet. */
#define USB_EP3_CFG_TX_FIFO_FULL                 BIT(21)                                      /*!< Only valid when work in TX direction. Controller set this bit when TX FIFO not available to receive one packet. */
#define USB_EP3_CFG_RSVD_22_23                   BITS(22,23)
#define USB_EP3_CFG_FORCE_DATA_TOG               BIT(24)                                      /*!< Only valid when work in TX direction. CPU set this bit to force endpoint data toggle to switch, regardless whether ACK received or not. This bit would be set usually in Isochronous mode. */
#define USB_EP3_CFG_FORCE_DATA_TOG_OFS           24U                                          /*!< USB EP3 CFG: FORCE_DATA_TOG Bit Offset */
#define USB_EP3_CFG_FORCE_DATA_TOG_VAL(regval)       (BIT(24) & ((uint32_t)(regval) << 24))        /*!< USB EP3 CFG: FORCE_DATA_TOG Bit Value */
#define USB_EP3_CFG_ONE_PKT_AVAIL                BIT(25)                                      /*!< Only valid when act as peripheral. At least one maximum sized packet in TX FIFO. */
#define USB_EP3_CFG_AUTO_SET                     BIT(26)                                      /*!< Only valid when work in TX direction. If CPU sets this bit, TxPktRdy would be automatically set when data of the maximum packet size is loaded into the TX FIFO. If a packet of less than the maximum packet size is loaded, then TxPktRdy need to be set manually. Note: Should not be set for either high-bandwidth Isochronous or Interrupt endpoints. */
#define USB_EP3_CFG_AUTO_SET_OFS                 26U                                          /*!< USB EP3 CFG: AUTO_SET Bit Offset */
#define USB_EP3_CFG_AUTO_SET_VAL(regval)             (BIT(26) & ((uint32_t)(regval) << 26))        /*!< USB EP3 CFG: AUTO_SET Bit Value */
#define USB_EP3_CFG_ISO_MODE                     BIT(27)                                      /*!< Only valid when act as peripheral. CPU set this endpoint in Isochronous Mode. */
#define USB_EP3_CFG_ISO_MODE_OFS                 27U                                          /*!< USB EP3 CFG: ISO_MODE Bit Offset */
#define USB_EP3_CFG_ISO_MODE_VAL(regval)             (BIT(27) & ((uint32_t)(regval) << 27))        /*!< USB EP3 CFG: ISO_MODE Bit Value */
#define USB_EP3_CFG_CLR_DATA_TOG                 BIT(28)                                      /*!< CPU set this bit to reset endpoint data toggle to 0. Controller would clear it after reset data toggle. */
#define USB_EP3_CFG_CLR_DATA_TOG_OFS             28U                                          /*!< USB EP3 CFG: CLR_DATA_TOG Bit Offset */
#define USB_EP3_CFG_CLR_DATA_TOG_VAL(regval)         (BIT(28) & ((uint32_t)(regval) << 28))        /*!< USB EP3 CFG: CLR_DATA_TOG Bit Value */
#define USB_EP3_CFG_RSVD_29_30                   BITS(29,30)
#define USB_EP3_CFG_ACT_RX                       BIT(31)                                      /*!< Direction of this endpoint: - 1'b0: TX - 1'b1: RX */
#define USB_EP3_CFG_ACT_RX_OFS                   31U                                          /*!< USB EP3 CFG: ACT_RX Bit Offset */
#define USB_EP3_CFG_ACT_RX_VAL(regval)               (BIT(31) & ((uint32_t)(regval) << 31))        /*!< USB EP3 CFG: ACT_RX Bit Value */
#define USB_EP3_CFG_ACT_RX_TX                         0x0UL                                             /*!< TX */
#define USB_EP3_CFG_ACT_RX_RX                         BIT(31)                                                  /*!< RX */

/**
  * \brief Check the USB ep3_cfg act_rx bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid act_rx bit.
  * \retval 1 This is a valid act_rx bit.
  */
#define IS_USB_EP3_CFG_ACT_RX(regval)                 (\
                                           ((regval) == USB_EP3_CFG_ACT_RX_TX                  ) || \
                                           ((regval) == USB_EP3_CFG_ACT_RX_RX                  )  \
                                                 )

 /* ===== USB EP3_REQ_PKT_CNT Register definition ===== */
#define USB_EP3_REQ_PKT_CNT_REQ_PKT_COUNT_MASK           BITS(0,15)                                   /*!< USB EP3 REQ PKT CNT: REQ_PKT_COUNT Bit Mask */
#define USB_EP3_REQ_PKT_CNT_REQ_PKT_COUNT_OFS            0U                                          /*!< USB EP3 REQ PKT CNT: REQ_PKT_COUNT Bit Offset */
#define USB_EP3_REQ_PKT_CNT_REQ_PKT_COUNT(regval)        (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< USB EP3 REQ PKT CNT: REQ_PKT_COUNT Bit Value */
#define USB_EP3_REQ_PKT_CNT_RSVD_16_31                   BITS(16,31)

 /* ===== USB EP3_EPX_TRAN Register definition ===== */
#define USB_EP3_EPX_TRAN_TXRX_MAX_PLD_MASK            BITS(0,10)                                   /*!< USB EP3 EPX TRAN: TXRX_MAX_PLD Bit Mask */
#define USB_EP3_EPX_TRAN_TXRX_MAX_PLD_OFS             0U                                          /*!< USB EP3 EPX TRAN: TXRX_MAX_PLD Bit Offset */
#define USB_EP3_EPX_TRAN_TXRX_MAX_PLD(regval)         (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< USB EP3 EPX TRAN: TXRX_MAX_PLD Bit Value */
#define USB_EP3_EPX_TRAN_RSVD_11_11                   BIT(11)                                      /*!< Reserved */
#define USB_EP3_EPX_TRAN_TXRX_MAX_NUM_MASK            BITS(12,13)                                   /*!< USB EP3 EPX TRAN: TXRX_MAX_NUM Bit Mask */
#define USB_EP3_EPX_TRAN_TXRX_MAX_NUM_OFS             12U                                          /*!< USB EP3 EPX TRAN: TXRX_MAX_NUM Bit Offset */
#define USB_EP3_EPX_TRAN_TXRX_MAX_NUM(regval)         (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< USB EP3 EPX TRAN: TXRX_MAX_NUM Bit Value */
#define USB_EP3_EPX_TRAN_RSVD_14_15                   BITS(14,15)
#define USB_EP3_EPX_TRAN_TXRX_PRTCL_MASK              BITS(16,17)                                   /*!< USB EP3 EPX TRAN: TXRX_PRTCL Bit Mask */
#define USB_EP3_EPX_TRAN_TXRX_PRTCL_OFS               16U                                          /*!< USB EP3 EPX TRAN: TXRX_PRTCL Bit Offset */
#define USB_EP3_EPX_TRAN_TXRX_PRTCL(regval)           (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< USB EP3 EPX TRAN: TXRX_PRTCL Bit Value */
#define USB_EP3_EPX_TRAN_TXRX_PRTCL_UNUSED                 USB_EP3_EPX_TRAN_TXRX_PRTCL(0)                                          /*!< UNUSED */
#define USB_EP3_EPX_TRAN_TXRX_PRTCL_ISOCHRONOUS             USB_EP3_EPX_TRAN_TXRX_PRTCL(1)                                          /*!< ISOCHRONOUS */
#define USB_EP3_EPX_TRAN_TXRX_PRTCL_BULK                   USB_EP3_EPX_TRAN_TXRX_PRTCL(2)                                          /*!< BULK */
#define USB_EP3_EPX_TRAN_TXRX_PRTCL_INTERRUPT              USB_EP3_EPX_TRAN_TXRX_PRTCL(3)                                          /*!< INTERRUPT */

/**
  * \brief Check the USB ep3_epx_tran txrx_prtcl bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid txrx_prtcl bits.
  * \retval 1 This is a valid txrx_prtcl bits.
  */
#define IS_USB_EP3_EPX_TRAN_TXRX_PRTCL(regval)             (\
                                       ((regval) == USB_EP3_EPX_TRAN_TXRX_PRTCL_UNUSED              ) || \
                                       ((regval) == USB_EP3_EPX_TRAN_TXRX_PRTCL_ISOCHRONOUS         ) || \
                                       ((regval) == USB_EP3_EPX_TRAN_TXRX_PRTCL_BULK                ) || \
                                       ((regval) == USB_EP3_EPX_TRAN_TXRX_PRTCL_INTERRUPT           )  \
                                                 )

#define USB_EP3_EPX_TRAN_RSVD_18_19                   BITS(18,19)
#define USB_EP3_EPX_TRAN_TXRX_EP_MASK                 BITS(20,23)                                   /*!< USB EP3 EPX TRAN: TXRX_EP Bit Mask */
#define USB_EP3_EPX_TRAN_TXRX_EP_OFS                  20U                                          /*!< USB EP3 EPX TRAN: TXRX_EP Bit Offset */
#define USB_EP3_EPX_TRAN_TXRX_EP(regval)              (BITS(20,23) & ((uint32_t)(regval) << 20))        /*!< USB EP3 EPX TRAN: TXRX_EP Bit Value */
#define USB_EP3_EPX_TRAN_TXRX_INTVAL_MASK             BITS(24,31)                                   /*!< USB EP3 EPX TRAN: TXRX_INTVAL Bit Mask */
#define USB_EP3_EPX_TRAN_TXRX_INTVAL_OFS              24U                                          /*!< USB EP3 EPX TRAN: TXRX_INTVAL Bit Offset */
#define USB_EP3_EPX_TRAN_TXRX_INTVAL(regval)          (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< USB EP3 EPX TRAN: TXRX_INTVAL Bit Value */

 /* ===== USB EP3_RX_BYTES Register definition ===== */
#define USB_EP3_RX_BYTES_RX_BYTES                     BITS(0,14)
#define USB_EP3_RX_BYTES_RSVD_15_31                   BITS(15,31)

 /* ===== USB EP3_TX_BYTES Register definition ===== */
#define USB_EP3_TX_BYTES_TX_BYTES                     BITS(0,14)
#define USB_EP3_TX_BYTES_RSVD_15_31                   BITS(15,31)

 /* ===== USB EP3_DETAIL_INT_ST Register definition ===== */
#define USB_EP3_DETAIL_INT_ST_SENT_STALL                   BIT(0)                                      /*!< Only valid when act as a peripheral. Controller has sent STALL handshake to host. This bit would be cleared after CPU read it. */
#define USB_EP3_DETAIL_INT_ST_SENT_STALL_OFS               0U                                          /*!< USB EP3 DETAIL INT ST: SENT_STALL Bit Offset */
#define USB_EP3_DETAIL_INT_ST_SENT_STALL_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP3 DETAIL INT ST: SENT_STALL Bit Value */
#define USB_EP3_DETAIL_INT_ST_RCV_STALL                    BIT(1)                                      /*!< Only valid when act as a host. Controller has received STALL handshake. This bit would be cleared after CPU clear it. */
#define USB_EP3_DETAIL_INT_ST_RCV_STALL_OFS                1U                                          /*!< USB EP3 DETAIL INT ST: RCV_STALL Bit Offset */
#define USB_EP3_DETAIL_INT_ST_RCV_STALL_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP3 DETAIL INT ST: RCV_STALL Bit Value */
#define USB_EP3_DETAIL_INT_ST_NO_RSP_ERR                   BIT(2)                                      /*!< Only valid when act as a host. This bit will be set when three attempts have been made to perform a transaction with no response from the peripheral. It would be cleared automatically after CPU read it. */
#define USB_EP3_DETAIL_INT_ST_NO_RSP_ERR_OFS               2U                                          /*!< USB EP3 DETAIL INT ST: NO_RSP_ERR Bit Offset */
#define USB_EP3_DETAIL_INT_ST_NO_RSP_ERR_VAL(regval)           (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB EP3 DETAIL INT ST: NO_RSP_ERR Bit Value */
#define USB_EP3_DETAIL_INT_ST_NAK_TIMEOUT                  BIT(3)                                      /*!< Only valid when act as a host. Controller set this bit when receive NAK for longer than the time configured in NAKLimit. It would be cleared automatically after CPU read it. */
#define USB_EP3_DETAIL_INT_ST_NAK_TIMEOUT_OFS              3U                                          /*!< USB EP3 DETAIL INT ST: NAK_TIMEOUT Bit Offset */
#define USB_EP3_DETAIL_INT_ST_NAK_TIMEOUT_VAL(regval)          (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP3 DETAIL INT ST: NAK_TIMEOUT Bit Value */
#define USB_EP3_DETAIL_INT_ST_INT_RCV_NAK                  BIT(4)                                      /*!< Only valid when act as a host in interrupt mode. Receive NAK from peripheral. Not issue further transactions for that endpoint until the next microframe. */
#define USB_EP3_DETAIL_INT_ST_INT_RCV_NAK_OFS              4U                                          /*!< USB EP3 DETAIL INT ST: INT_RCV_NAK Bit Offset */
#define USB_EP3_DETAIL_INT_ST_INT_RCV_NAK_VAL(regval)          (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP3 DETAIL INT ST: INT_RCV_NAK Bit Value */
#define USB_EP3_DETAIL_INT_ST_SPLIT_EP_HALTED              BIT(5)                                      /*!< Only valid when act as a host in split transaction.  Peripheral endpoint halted. */
#define USB_EP3_DETAIL_INT_ST_SPLIT_EP_HALTED_OFS          5U                                          /*!< USB EP3 DETAIL INT ST: SPLIT_EP_HALTED Bit Offset */
#define USB_EP3_DETAIL_INT_ST_SPLIT_EP_HALTED_VAL(regval)      (BIT(5) & ((uint32_t)(regval) << 5))        /*!< USB EP3 DETAIL INT ST: SPLIT_EP_HALTED Bit Value */
#define USB_EP3_DETAIL_INT_ST_RSVD_6_12                    BITS(6,12)
#define USB_EP3_DETAIL_INT_ST_ISO_OVERLEN_ERR              BIT(13)                                      /*!< Only valid when in RX direction. Controller set this bit when received packet length is more than configured TxRxMaxPayload. */
#define USB_EP3_DETAIL_INT_ST_ISO_OVERLEN_ERR_OFS          13U                                          /*!< USB EP3 DETAIL INT ST: ISO_OVERLEN_ERR Bit Offset */
#define USB_EP3_DETAIL_INT_ST_ISO_OVERLEN_ERR_VAL(regval)      (BIT(13) & ((uint32_t)(regval) << 13))        /*!< USB EP3 DETAIL INT ST: ISO_OVERLEN_ERR Bit Value */
#define USB_EP3_DETAIL_INT_ST_ISO_TIMEOUT                  BIT(14)                                      /*!< Only valid when in RX direction. Controller set this bit when waiting data timeout. */
#define USB_EP3_DETAIL_INT_ST_ISO_TIMEOUT_OFS              14U                                          /*!< USB EP3 DETAIL INT ST: ISO_TIMEOUT Bit Offset */
#define USB_EP3_DETAIL_INT_ST_ISO_TIMEOUT_VAL(regval)          (BIT(14) & ((uint32_t)(regval) << 14))        /*!< USB EP3 DETAIL INT ST: ISO_TIMEOUT Bit Value */
#define USB_EP3_DETAIL_INT_ST_ISO_LEN_ERR                  BIT(15)                                      /*!< Only valid when in RX direction. Controller set this bit when receive short packet. */
#define USB_EP3_DETAIL_INT_ST_ISO_LEN_ERR_OFS              15U                                          /*!< USB EP3 DETAIL INT ST: ISO_LEN_ERR Bit Offset */
#define USB_EP3_DETAIL_INT_ST_ISO_LEN_ERR_VAL(regval)          (BIT(15) & ((uint32_t)(regval) << 15))        /*!< USB EP3 DETAIL INT ST: ISO_LEN_ERR Bit Value */
#define USB_EP3_DETAIL_INT_ST_ISO_OVRFLOW                  BIT(16)                                      /*!< Only valid when act as peripheral and in RX direction. Controller set this bit when RX FIFO cannot receive a OUT packet. CPU could write zero to clear it. */
#define USB_EP3_DETAIL_INT_ST_ISO_OVRFLOW_OFS              16U                                          /*!< USB EP3 DETAIL INT ST: ISO_OVRFLOW Bit Offset */
#define USB_EP3_DETAIL_INT_ST_ISO_OVRFLOW_VAL(regval)          (BIT(16) & ((uint32_t)(regval) << 16))        /*!< USB EP3 DETAIL INT ST: ISO_OVRFLOW Bit Value */
#define USB_EP3_DETAIL_INT_ST_ISO_PID_ERR                  BIT(17)                                      /*!< Only valid when work in RX direction and ISO mode. Controller set this bit to indicate PID Error received. CPU could write zero to clear it. */
#define USB_EP3_DETAIL_INT_ST_ISO_PID_ERR_OFS              17U                                          /*!< USB EP3 DETAIL INT ST: ISO_PID_ERR Bit Offset */
#define USB_EP3_DETAIL_INT_ST_ISO_PID_ERR_VAL(regval)          (BIT(17) & ((uint32_t)(regval) << 17))        /*!< USB EP3 DETAIL INT ST: ISO_PID_ERR Bit Value */
#define USB_EP3_DETAIL_INT_ST_ISO_DATA_ERR                 BIT(18)                                      /*!< Only valid when work in RX direction and ISO mode. Controller set this bit when packet has a CRC error or bit-stuff error. CPU could write zero to clear it. */
#define USB_EP3_DETAIL_INT_ST_ISO_DATA_ERR_OFS             18U                                          /*!< USB EP3 DETAIL INT ST: ISO_DATA_ERR Bit Offset */
#define USB_EP3_DETAIL_INT_ST_ISO_DATA_ERR_VAL(regval)         (BIT(18) & ((uint32_t)(regval) << 18))        /*!< USB EP3 DETAIL INT ST: ISO_DATA_ERR Bit Value */
#define USB_EP3_DETAIL_INT_ST_ISO_INSUFF_RX                BIT(19)                                      /*!< Only valid when work in RX direction and ISO mode. Controller set this bit to indicate insufficient OUT token received from host. CPU could write zero to clear it. */
#define USB_EP3_DETAIL_INT_ST_ISO_INSUFF_RX_OFS            19U                                          /*!< USB EP3 DETAIL INT ST: ISO_INSUFF_RX Bit Offset */
#define USB_EP3_DETAIL_INT_ST_ISO_INSUFF_RX_VAL(regval)        (BIT(19) & ((uint32_t)(regval) << 19))        /*!< USB EP3 DETAIL INT ST: ISO_INSUFF_RX Bit Value */
#define USB_EP3_DETAIL_INT_ST_SET_RX_PKTRDY                BIT(20)                                      /*!< Controller set this bit after a packet has been received. CPU clear it after read the packet. */
#define USB_EP3_DETAIL_INT_ST_SET_RX_PKTRDY_OFS            20U                                          /*!< USB EP3 DETAIL INT ST: SET_RX_PKTRDY Bit Offset */
#define USB_EP3_DETAIL_INT_ST_SET_RX_PKTRDY_VAL(regval)        (BIT(20) & ((uint32_t)(regval) << 20))        /*!< USB EP3 DETAIL INT ST: SET_RX_PKTRDY Bit Value */
#define USB_EP3_DETAIL_INT_ST_RXFIFO_UNDERFLOW             BIT(21)                                      /*!< RX FIFO is underflow. */
#define USB_EP3_DETAIL_INT_ST_RXFIFO_UNDERFLOW_OFS         21U                                          /*!< USB EP3 DETAIL INT ST: RXFIFO_UNDERFLOW Bit Offset */
#define USB_EP3_DETAIL_INT_ST_RXFIFO_UNDERFLOW_VAL(regval)     (BIT(21) & ((uint32_t)(regval) << 21))        /*!< USB EP3 DETAIL INT ST: RXFIFO_UNDERFLOW Bit Value */
#define USB_EP3_DETAIL_INT_ST_RSVD_22_22                   BIT(22)                                      /*!< Reserved */
#define USB_EP3_DETAIL_INT_ST_ISO_LESS_DATA                BIT(23)                                      /*!< Only valid when act as peripheral and in TX direction. Controller set this bit to indicate TX data in FIFO is less than TxRxMaxNum in Isochronous Mode. */
#define USB_EP3_DETAIL_INT_ST_ISO_LESS_DATA_OFS            23U                                          /*!< USB EP3 DETAIL INT ST: ISO_LESS_DATA Bit Offset */
#define USB_EP3_DETAIL_INT_ST_ISO_LESS_DATA_VAL(regval)        (BIT(23) & ((uint32_t)(regval) << 23))        /*!< USB EP3 DETAIL INT ST: ISO_LESS_DATA Bit Value */
#define USB_EP3_DETAIL_INT_ST_ISO_INSUFF_TX                BIT(24)                                      /*!< Only valid when act as peripheral and in TX direction. Controller set this bit to indicate insufficient IN token received from host in Isochronous Mode. CPU could write zero to clear it. */
#define USB_EP3_DETAIL_INT_ST_ISO_INSUFF_TX_OFS            24U                                          /*!< USB EP3 DETAIL INT ST: ISO_INSUFF_TX Bit Offset */
#define USB_EP3_DETAIL_INT_ST_ISO_INSUFF_TX_VAL(regval)        (BIT(24) & ((uint32_t)(regval) << 24))        /*!< USB EP3 DETAIL INT ST: ISO_INSUFF_TX Bit Value */
#define USB_EP3_DETAIL_INT_ST_INCOMP_TX                    BIT(25)                                      /*!< Only valid when act as host and in TX direction. Controller set this bit to indicate no response received from peripheral when transmit in interrupt mode. CPU could write zero to clear it. */
#define USB_EP3_DETAIL_INT_ST_INCOMP_TX_OFS                25U                                          /*!< USB EP3 DETAIL INT ST: INCOMP_TX Bit Offset */
#define USB_EP3_DETAIL_INT_ST_INCOMP_TX_VAL(regval)            (BIT(25) & ((uint32_t)(regval) << 25))        /*!< USB EP3 DETAIL INT ST: INCOMP_TX Bit Value */
#define USB_EP3_DETAIL_INT_ST_DATA_NOT_RDY                 BIT(26)                                      /*!< Only valid when act as peripheral and in TX direction. Controller set this bit if a IN token received but TxPktRdy not set. CPU could write zero to clear it. */
#define USB_EP3_DETAIL_INT_ST_DATA_NOT_RDY_OFS             26U                                          /*!< USB EP3 DETAIL INT ST: DATA_NOT_RDY Bit Offset */
#define USB_EP3_DETAIL_INT_ST_DATA_NOT_RDY_VAL(regval)         (BIT(26) & ((uint32_t)(regval) << 26))        /*!< USB EP3 DETAIL INT ST: DATA_NOT_RDY Bit Value */
#define USB_EP3_DETAIL_INT_ST_TXFIFO_OVRFLOW               BIT(27)                                      /*!< TX FIFO is overflow because CPU write more data than the FIFO could get. */
#define USB_EP3_DETAIL_INT_ST_TXFIFO_OVRFLOW_OFS           27U                                          /*!< USB EP3 DETAIL INT ST: TXFIFO_OVRFLOW Bit Offset */
#define USB_EP3_DETAIL_INT_ST_TXFIFO_OVRFLOW_VAL(regval)       (BIT(27) & ((uint32_t)(regval) << 27))        /*!< USB EP3 DETAIL INT ST: TXFIFO_OVRFLOW Bit Value */
#define USB_EP3_DETAIL_INT_ST_CLR_TX_PKTRDY                BIT(28)                                      /*!< Controller would set it after unload all packets from FIFO. */
#define USB_EP3_DETAIL_INT_ST_CLR_TX_PKTRDY_OFS            28U                                          /*!< USB EP3 DETAIL INT ST: CLR_TX_PKTRDY Bit Offset */
#define USB_EP3_DETAIL_INT_ST_CLR_TX_PKTRDY_VAL(regval)        (BIT(28) & ((uint32_t)(regval) << 28))        /*!< USB EP3 DETAIL INT ST: CLR_TX_PKTRDY Bit Value */
#define USB_EP3_DETAIL_INT_ST_RSVC_29_31                   BITS(29,31)

 /* ===== USB EP3_DETAIL_INT_EN Register definition ===== */
#define USB_EP3_DETAIL_INT_EN_SENT_STALL                   BIT(0)                                      /*!< Stall token has been sent interrupt enable. */
#define USB_EP3_DETAIL_INT_EN_SENT_STALL_OFS               0U                                          /*!< USB EP3 DETAIL INT EN: SENT_STALL Bit Offset */
#define USB_EP3_DETAIL_INT_EN_SENT_STALL_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP3 DETAIL INT EN: SENT_STALL Bit Value */
#define USB_EP3_DETAIL_INT_EN_RCV_STALL                    BIT(1)                                      /*!< Receive STALL interrupt enable. */
#define USB_EP3_DETAIL_INT_EN_RCV_STALL_OFS                1U                                          /*!< USB EP3 DETAIL INT EN: RCV_STALL Bit Offset */
#define USB_EP3_DETAIL_INT_EN_RCV_STALL_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP3 DETAIL INT EN: RCV_STALL Bit Value */
#define USB_EP3_DETAIL_INT_EN_NO_RSP_ERR                   BIT(2)                                      /*!< No response error interrupt enable. */
#define USB_EP3_DETAIL_INT_EN_NO_RSP_ERR_OFS               2U                                          /*!< USB EP3 DETAIL INT EN: NO_RSP_ERR Bit Offset */
#define USB_EP3_DETAIL_INT_EN_NO_RSP_ERR_VAL(regval)           (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB EP3 DETAIL INT EN: NO_RSP_ERR Bit Value */
#define USB_EP3_DETAIL_INT_EN_NAK_TIMEOUT                  BIT(3)                                      /*!< Receive NAK timeout interrupt enable. */
#define USB_EP3_DETAIL_INT_EN_NAK_TIMEOUT_OFS              3U                                          /*!< USB EP3 DETAIL INT EN: NAK_TIMEOUT Bit Offset */
#define USB_EP3_DETAIL_INT_EN_NAK_TIMEOUT_VAL(regval)          (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP3 DETAIL INT EN: NAK_TIMEOUT Bit Value */
#define USB_EP3_DETAIL_INT_EN_INT_RCV_NAK                  BIT(4)                                      /*!< Receive NAK from peripheral interrupt enable. */
#define USB_EP3_DETAIL_INT_EN_INT_RCV_NAK_OFS              4U                                          /*!< USB EP3 DETAIL INT EN: INT_RCV_NAK Bit Offset */
#define USB_EP3_DETAIL_INT_EN_INT_RCV_NAK_VAL(regval)          (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP3 DETAIL INT EN: INT_RCV_NAK Bit Value */
#define USB_EP3_DETAIL_INT_EN_SPLIT_EP_HALTED              BIT(5)                                      /*!< Endpoint halted interrupt enable. */
#define USB_EP3_DETAIL_INT_EN_SPLIT_EP_HALTED_OFS          5U                                          /*!< USB EP3 DETAIL INT EN: SPLIT_EP_HALTED Bit Offset */
#define USB_EP3_DETAIL_INT_EN_SPLIT_EP_HALTED_VAL(regval)      (BIT(5) & ((uint32_t)(regval) << 5))        /*!< USB EP3 DETAIL INT EN: SPLIT_EP_HALTED Bit Value */
#define USB_EP3_DETAIL_INT_EN_RSVD_6_12                    BITS(6,12)
#define USB_EP3_DETAIL_INT_EN_ISO_OVERLEN_ERR              BIT(13)                                      /*!< Over-length error found in receive packet interrupt enable. */
#define USB_EP3_DETAIL_INT_EN_ISO_OVERLEN_ERR_OFS          13U                                          /*!< USB EP3 DETAIL INT EN: ISO_OVERLEN_ERR Bit Offset */
#define USB_EP3_DETAIL_INT_EN_ISO_OVERLEN_ERR_VAL(regval)      (BIT(13) & ((uint32_t)(regval) << 13))        /*!< USB EP3 DETAIL INT EN: ISO_OVERLEN_ERR Bit Value */
#define USB_EP3_DETAIL_INT_EN_ISO_TIMEOUT                  BIT(14)                                      /*!< Timeout error found in receive packet interrupt enable. */
#define USB_EP3_DETAIL_INT_EN_ISO_TIMEOUT_OFS              14U                                          /*!< USB EP3 DETAIL INT EN: ISO_TIMEOUT Bit Offset */
#define USB_EP3_DETAIL_INT_EN_ISO_TIMEOUT_VAL(regval)          (BIT(14) & ((uint32_t)(regval) << 14))        /*!< USB EP3 DETAIL INT EN: ISO_TIMEOUT Bit Value */
#define USB_EP3_DETAIL_INT_EN_ISO_LEN_ERR                  BIT(15)                                      /*!< Short packet error found in receive packet interrupt enable. */
#define USB_EP3_DETAIL_INT_EN_ISO_LEN_ERR_OFS              15U                                          /*!< USB EP3 DETAIL INT EN: ISO_LEN_ERR Bit Offset */
#define USB_EP3_DETAIL_INT_EN_ISO_LEN_ERR_VAL(regval)          (BIT(15) & ((uint32_t)(regval) << 15))        /*!< USB EP3 DETAIL INT EN: ISO_LEN_ERR Bit Value */
#define USB_EP3_DETAIL_INT_EN_ISO_OVRFLOW                  BIT(16)                                      /*!< More transaction request occurred interrupt enable. */
#define USB_EP3_DETAIL_INT_EN_ISO_OVRFLOW_OFS              16U                                          /*!< USB EP3 DETAIL INT EN: ISO_OVRFLOW Bit Offset */
#define USB_EP3_DETAIL_INT_EN_ISO_OVRFLOW_VAL(regval)          (BIT(16) & ((uint32_t)(regval) << 16))        /*!< USB EP3 DETAIL INT EN: ISO_OVRFLOW Bit Value */
#define USB_EP3_DETAIL_INT_EN_ISO_PID_ERR                  BIT(17)                                      /*!< PID error found in receive packet interrupt enable. */
#define USB_EP3_DETAIL_INT_EN_ISO_PID_ERR_OFS              17U                                          /*!< USB EP3 DETAIL INT EN: ISO_PID_ERR Bit Offset */
#define USB_EP3_DETAIL_INT_EN_ISO_PID_ERR_VAL(regval)          (BIT(17) & ((uint32_t)(regval) << 17))        /*!< USB EP3 DETAIL INT EN: ISO_PID_ERR Bit Value */
#define USB_EP3_DETAIL_INT_EN_ISO_DATA_ERR                 BIT(18)                                      /*!< CRC error found in receive packet interrupt enable. */
#define USB_EP3_DETAIL_INT_EN_ISO_DATA_ERR_OFS             18U                                          /*!< USB EP3 DETAIL INT EN: ISO_DATA_ERR Bit Offset */
#define USB_EP3_DETAIL_INT_EN_ISO_DATA_ERR_VAL(regval)         (BIT(18) & ((uint32_t)(regval) << 18))        /*!< USB EP3 DETAIL INT EN: ISO_DATA_ERR Bit Value */
#define USB_EP3_DETAIL_INT_EN_ISO_INSUFF_RX                BIT(19)                                      /*!< Insufficient OUT token received from host interrupt enable. */
#define USB_EP3_DETAIL_INT_EN_ISO_INSUFF_RX_OFS            19U                                          /*!< USB EP3 DETAIL INT EN: ISO_INSUFF_RX Bit Offset */
#define USB_EP3_DETAIL_INT_EN_ISO_INSUFF_RX_VAL(regval)        (BIT(19) & ((uint32_t)(regval) << 19))        /*!< USB EP3 DETAIL INT EN: ISO_INSUFF_RX Bit Value */
#define USB_EP3_DETAIL_INT_EN_SET_RX_PKTRDY                BIT(20)                                      /*!< Set RxPktRdy interrupt enable. */
#define USB_EP3_DETAIL_INT_EN_SET_RX_PKTRDY_OFS            20U                                          /*!< USB EP3 DETAIL INT EN: SET_RX_PKTRDY Bit Offset */
#define USB_EP3_DETAIL_INT_EN_SET_RX_PKTRDY_VAL(regval)        (BIT(20) & ((uint32_t)(regval) << 20))        /*!< USB EP3 DETAIL INT EN: SET_RX_PKTRDY Bit Value */
#define USB_EP3_DETAIL_INT_EN_RXFIFO_UNDERFLOW             BIT(21)                                      /*!< RX FIFO underflow interrupt enable. */
#define USB_EP3_DETAIL_INT_EN_RXFIFO_UNDERFLOW_OFS         21U                                          /*!< USB EP3 DETAIL INT EN: RXFIFO_UNDERFLOW Bit Offset */
#define USB_EP3_DETAIL_INT_EN_RXFIFO_UNDERFLOW_VAL(regval)     (BIT(21) & ((uint32_t)(regval) << 21))        /*!< USB EP3 DETAIL INT EN: RXFIFO_UNDERFLOW Bit Value */
#define USB_EP3_DETAIL_INT_EN_RSVD_22_22                   BIT(22)                                      /*!< Reserved */
#define USB_EP3_DETAIL_INT_EN_ISO_LESS_DATA                BIT(23)                                      /*!< TX data in FIFO is less than TXRX_MAX_NUM interrupt enable. */
#define USB_EP3_DETAIL_INT_EN_ISO_LESS_DATA_OFS            23U                                          /*!< USB EP3 DETAIL INT EN: ISO_LESS_DATA Bit Offset */
#define USB_EP3_DETAIL_INT_EN_ISO_LESS_DATA_VAL(regval)        (BIT(23) & ((uint32_t)(regval) << 23))        /*!< USB EP3 DETAIL INT EN: ISO_LESS_DATA Bit Value */
#define USB_EP3_DETAIL_INT_EN_ISO_INSUFF_TX                BIT(24)                                      /*!< Insufficient IN token received from host interrupt enable. */
#define USB_EP3_DETAIL_INT_EN_ISO_INSUFF_TX_OFS            24U                                          /*!< USB EP3 DETAIL INT EN: ISO_INSUFF_TX Bit Offset */
#define USB_EP3_DETAIL_INT_EN_ISO_INSUFF_TX_VAL(regval)        (BIT(24) & ((uint32_t)(regval) << 24))        /*!< USB EP3 DETAIL INT EN: ISO_INSUFF_TX Bit Value */
#define USB_EP3_DETAIL_INT_EN_INCOMP_TX                    BIT(25)                                      /*!< No response received interrupt enable. */
#define USB_EP3_DETAIL_INT_EN_INCOMP_TX_OFS                25U                                          /*!< USB EP3 DETAIL INT EN: INCOMP_TX Bit Offset */
#define USB_EP3_DETAIL_INT_EN_INCOMP_TX_VAL(regval)            (BIT(25) & ((uint32_t)(regval) << 25))        /*!< USB EP3 DETAIL INT EN: INCOMP_TX Bit Value */
#define USB_EP3_DETAIL_INT_EN_DATA_NOT_RDY                 BIT(26)                                      /*!< Data not ready when receive IN token interrupt enable. */
#define USB_EP3_DETAIL_INT_EN_DATA_NOT_RDY_OFS             26U                                          /*!< USB EP3 DETAIL INT EN: DATA_NOT_RDY Bit Offset */
#define USB_EP3_DETAIL_INT_EN_DATA_NOT_RDY_VAL(regval)         (BIT(26) & ((uint32_t)(regval) << 26))        /*!< USB EP3 DETAIL INT EN: DATA_NOT_RDY Bit Value */
#define USB_EP3_DETAIL_INT_EN_TXFIFO_OVRFLOW               BIT(27)                                      /*!< TX FIFO overflow interrupt enable. */
#define USB_EP3_DETAIL_INT_EN_TXFIFO_OVRFLOW_OFS           27U                                          /*!< USB EP3 DETAIL INT EN: TXFIFO_OVRFLOW Bit Offset */
#define USB_EP3_DETAIL_INT_EN_TXFIFO_OVRFLOW_VAL(regval)       (BIT(27) & ((uint32_t)(regval) << 27))        /*!< USB EP3 DETAIL INT EN: TXFIFO_OVRFLOW Bit Value */
#define USB_EP3_DETAIL_INT_EN_CLR_TX_PKTRDY                BIT(28)                                      /*!< Clear TxPktRdy interrupt enable. */
#define USB_EP3_DETAIL_INT_EN_CLR_TX_PKTRDY_OFS            28U                                          /*!< USB EP3 DETAIL INT EN: CLR_TX_PKTRDY Bit Offset */
#define USB_EP3_DETAIL_INT_EN_CLR_TX_PKTRDY_VAL(regval)        (BIT(28) & ((uint32_t)(regval) << 28))        /*!< USB EP3 DETAIL INT EN: CLR_TX_PKTRDY Bit Value */
#define USB_EP3_DETAIL_INT_EN_RSVD_29_31                   BITS(29,31)

 /* ===== USB EP4_FIFO_ENTRY Register definition ===== */
#define USB_EP4_FIFO_ENTRY_EP_FIFO_ENTRY_MASK           BITS(0,31)                                   /*!< USB EP4 FIFO ENTRY: EP_FIFO_ENTRY Bit Mask */
#define USB_EP4_FIFO_ENTRY_EP_FIFO_ENTRY_OFS            0U                                          /*!< USB EP4 FIFO ENTRY: EP_FIFO_ENTRY Bit Offset */
#define USB_EP4_FIFO_ENTRY_EP_FIFO_ENTRY(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< USB EP4 FIFO ENTRY: EP_FIFO_ENTRY Bit Value */

 /* ===== USB EP4_FIFO_SIZE_ADDR Register definition ===== */
#define USB_EP4_FIFO_SIZE_ADDR_FIFO_SIZE_MASK               BITS(0,3)                                   /*!< USB EP4 FIFO SIZE ADDR: FIFO_SIZE Bit Mask */
#define USB_EP4_FIFO_SIZE_ADDR_FIFO_SIZE_OFS                0U                                          /*!< USB EP4 FIFO SIZE ADDR: FIFO_SIZE Bit Offset */
#define USB_EP4_FIFO_SIZE_ADDR_FIFO_SIZE(regval)            (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< USB EP4 FIFO SIZE ADDR: FIFO_SIZE Bit Value */
#define USB_EP4_FIFO_SIZE_ADDR_FIFO_START_ADDR_MASK         BITS(4,14)                                   /*!< USB EP4 FIFO SIZE ADDR: FIFO_START_ADDR Bit Mask */
#define USB_EP4_FIFO_SIZE_ADDR_FIFO_START_ADDR_OFS          4U                                          /*!< USB EP4 FIFO SIZE ADDR: FIFO_START_ADDR Bit Offset */
#define USB_EP4_FIFO_SIZE_ADDR_FIFO_START_ADDR(regval)      (BITS(4,14) & ((uint32_t)(regval) << 4))        /*!< USB EP4 FIFO SIZE ADDR: FIFO_START_ADDR Bit Value */
#define USB_EP4_FIFO_SIZE_ADDR_RSVD_15_30                   BITS(15,30)
#define USB_EP4_FIFO_SIZE_ADDR_FLUSH_FIFO                   BIT(31)                                      /*!< Flush FIFO for EP. It would be cleared automatically after CPU set it. */
#define USB_EP4_FIFO_SIZE_ADDR_FLUSH_FIFO_OFS               31U                                          /*!< USB EP4 FIFO SIZE ADDR: FLUSH_FIFO Bit Offset */
#define USB_EP4_FIFO_SIZE_ADDR_FLUSH_FIFO_VAL(regval)           (BIT(31) & ((uint32_t)(regval) << 31))        /*!< USB EP4 FIFO SIZE ADDR: FLUSH_FIFO Bit Value */

 /* ===== USB EP4_COM_CFG Register definition ===== */
#define USB_EP4_COM_CFG_CLR_ERR_CNT_RCV_NAK          BIT(0)                                      /*!< Clear error count after receive NAK when in HUB split transaction. */
#define USB_EP4_COM_CFG_CLR_ERR_CNT_RCV_NAK_OFS      0U                                          /*!< USB EP4 COM CFG: CLR_ERR_CNT_RCV_NAK Bit Offset */
#define USB_EP4_COM_CFG_CLR_ERR_CNT_RCV_NAK_VAL(regval)  (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP4 COM CFG: CLR_ERR_CNT_RCV_NAK Bit Value */
#define USB_EP4_COM_CFG_SEND_STALL                   BIT(1)                                      /*!< Only valid when act as a peripheral. CPU set this bit to send a STALL handshake to host. After STALL handshake has been sent, this bit would be cleared. */
#define USB_EP4_COM_CFG_SEND_STALL_OFS               1U                                          /*!< USB EP4 COM CFG: SEND_STALL Bit Offset */
#define USB_EP4_COM_CFG_SEND_STALL_VAL(regval)           (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP4 COM CFG: SEND_STALL Bit Value */
#define USB_EP4_COM_CFG_RSVD_2_2                     BIT(2)                                      /*!< Reserved */
#define USB_EP4_COM_CFG_DIS_PING                     BIT(3)                                      /*!< Only valid when act as a host. CPU set this bit to instruct controller not issue PING tokens in the transaction. */
#define USB_EP4_COM_CFG_DIS_PING_OFS                 3U                                          /*!< USB EP4 COM CFG: DIS_PING Bit Offset */
#define USB_EP4_COM_CFG_DIS_PING_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP4 COM CFG: DIS_PING Bit Value */
#define USB_EP4_COM_CFG_REQ_IN                       BIT(4)                                      /*!< Only valid when act as a host. CPU set this bit to request IN transaction. It is cleared when RxPktRdy is set. */
#define USB_EP4_COM_CFG_REQ_IN_OFS                   4U                                          /*!< USB EP4 COM CFG: REQ_IN Bit Offset */
#define USB_EP4_COM_CFG_REQ_IN_VAL(regval)               (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP4 COM CFG: REQ_IN Bit Value */
#define USB_EP4_COM_CFG_RSVD_5_5                     BIT(5)                                      /*!< Reserved */
#define USB_EP4_COM_CFG_TARGET_SPEED_MASK            BITS(6,7)                                   /*!< USB EP4 COM CFG: TARGET_SPEED Bit Mask */
#define USB_EP4_COM_CFG_TARGET_SPEED_OFS             6U                                          /*!< USB EP4 COM CFG: TARGET_SPEED Bit Offset */
#define USB_EP4_COM_CFG_TARGET_SPEED(regval)         (BITS(6,7) & ((uint32_t)(regval) << 6))        /*!< USB EP4 COM CFG: TARGET_SPEED Bit Value */
#define USB_EP4_COM_CFG_TARGET_SPEED_UNUSED               USB_EP4_COM_CFG_TARGET_SPEED(0)                                           /*!< UNUSED */
#define USB_EP4_COM_CFG_TARGET_SPEED_HIGH_SPEED             USB_EP4_COM_CFG_TARGET_SPEED(1)                                           /*!< HIGH_SPEED */
#define USB_EP4_COM_CFG_TARGET_SPEED_FULL_SPEED             USB_EP4_COM_CFG_TARGET_SPEED(2)                                           /*!< FULL_SPEED */
#define USB_EP4_COM_CFG_TARGET_SPEED_LOW_SPEED             USB_EP4_COM_CFG_TARGET_SPEED(3)                                           /*!< LOW_SPEED */

/**
  * \brief Check the USB ep4_com_cfg target_speed bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid target_speed bits.
  * \retval 1 This is a valid target_speed bits.
  */
#define IS_USB_EP4_COM_CFG_TARGET_SPEED(regval)           (\
                                     ((regval) == USB_EP4_COM_CFG_TARGET_SPEED_UNUSED              ) || \
                                     ((regval) == USB_EP4_COM_CFG_TARGET_SPEED_HIGH_SPEED          ) || \
                                     ((regval) == USB_EP4_COM_CFG_TARGET_SPEED_FULL_SPEED          ) || \
                                     ((regval) == USB_EP4_COM_CFG_TARGET_SPEED_LOW_SPEED           )  \
                                                 )

#define USB_EP4_COM_CFG_NAK_LIMIT_MASK               BITS(8,12)                                   /*!< USB EP4 COM CFG: NAK_LIMIT Bit Mask */
#define USB_EP4_COM_CFG_NAK_LIMIT_OFS                8U                                          /*!< USB EP4 COM CFG: NAK_LIMIT Bit Offset */
#define USB_EP4_COM_CFG_NAK_LIMIT(regval)            (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< USB EP4 COM CFG: NAK_LIMIT Bit Value */
#define USB_EP4_COM_CFG_RSVD_13_29                   BITS(13,29)
#define USB_EP4_COM_CFG_RX_PKT_RDY                   BIT(30)                                      /*!< Controller set this bit after a packet has been received. CPU clear it after read the packet. */
#define USB_EP4_COM_CFG_RX_PKT_RDY_OFS               30U                                          /*!< USB EP4 COM CFG: RX_PKT_RDY Bit Offset */
#define USB_EP4_COM_CFG_RX_PKT_RDY_VAL(regval)           (BIT(30) & ((uint32_t)(regval) << 30))        /*!< USB EP4 COM CFG: RX_PKT_RDY Bit Value */
#define USB_EP4_COM_CFG_TX_PKT_RDY                   BIT(31)                                      /*!< CPU set this bit after loading packet into the FIFO. It would be cleared by controller after packet has been sent. */
#define USB_EP4_COM_CFG_TX_PKT_RDY_OFS               31U                                          /*!< USB EP4 COM CFG: TX_PKT_RDY Bit Offset */
#define USB_EP4_COM_CFG_TX_PKT_RDY_VAL(regval)           (BIT(31) & ((uint32_t)(regval) << 31))        /*!< USB EP4 COM CFG: TX_PKT_RDY Bit Value */

 /* ===== USB EP4_HUB_CFG Register definition ===== */
#define USB_EP4_HUB_CFG_TARGET_FUNC_ADDR_MASK        BITS(0,6)                                   /*!< USB EP4 HUB CFG: TARGET_FUNC_ADDR Bit Mask */
#define USB_EP4_HUB_CFG_TARGET_FUNC_ADDR_OFS         0U                                          /*!< USB EP4 HUB CFG: TARGET_FUNC_ADDR Bit Offset */
#define USB_EP4_HUB_CFG_TARGET_FUNC_ADDR(regval)     (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< USB EP4 HUB CFG: TARGET_FUNC_ADDR Bit Value */
#define USB_EP4_HUB_CFG_RSVD_7_7                     BIT(7)                                      /*!< Reserved */
#define USB_EP4_HUB_CFG_HUB_PORT_MASK                BITS(8,14)                                   /*!< USB EP4 HUB CFG: HUB_PORT Bit Mask */
#define USB_EP4_HUB_CFG_HUB_PORT_OFS                 8U                                          /*!< USB EP4 HUB CFG: HUB_PORT Bit Offset */
#define USB_EP4_HUB_CFG_HUB_PORT(regval)             (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< USB EP4 HUB CFG: HUB_PORT Bit Value */
#define USB_EP4_HUB_CFG_RSVD_15_15                   BIT(15)                                      /*!< Reserved */
#define USB_EP4_HUB_CFG_HUB_ADDR_MASK                BITS(16,22)                                   /*!< USB EP4 HUB CFG: HUB_ADDR Bit Mask */
#define USB_EP4_HUB_CFG_HUB_ADDR_OFS                 16U                                          /*!< USB EP4 HUB CFG: HUB_ADDR Bit Offset */
#define USB_EP4_HUB_CFG_HUB_ADDR(regval)             (BITS(16,22) & ((uint32_t)(regval) << 16))        /*!< USB EP4 HUB CFG: HUB_ADDR Bit Value */
#define USB_EP4_HUB_CFG_MULTI_TRANS                  BIT(23)                                      /*!< Support multiple transaction. */
#define USB_EP4_HUB_CFG_MULTI_TRANS_OFS              23U                                          /*!< USB EP4 HUB CFG: MULTI_TRANS Bit Offset */
#define USB_EP4_HUB_CFG_MULTI_TRANS_VAL(regval)          (BIT(23) & ((uint32_t)(regval) << 23))        /*!< USB EP4 HUB CFG: MULTI_TRANS Bit Value */
#define USB_EP4_HUB_CFG_RSVD_24_31                   BITS(24,31)

 /* ===== USB EP4_CFG Register definition ===== */
#define USB_EP4_CFG_RSVD_0_0                     BIT(0)                                      /*!< Reserved */
#define USB_EP4_CFG_DIS_NYET                     BIT(1)                                      /*!< Only valid when act as peripheral and in RX direction. Disable send NYET handshake to host. Only valid in full-speed or low-speed mode, or Interrupt endpoints in high-speed mode. */
#define USB_EP4_CFG_DIS_NYET_OFS                 1U                                          /*!< USB EP4 CFG: DIS_NYET Bit Offset */
#define USB_EP4_CFG_DIS_NYET_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP4 CFG: DIS_NYET Bit Value */
#define USB_EP4_CFG_TRANS_AT_Y7                  BIT(2)                                      /*!< Only valid when act as host and in TX direction when perform hub split periodical transaction. Begin the hub split Isochronous or Interrupt transaction at the 7th micro frame. */
#define USB_EP4_CFG_TRANS_AT_Y7_OFS              2U                                          /*!< USB EP4 CFG: TRANS_AT_Y7 Bit Offset */
#define USB_EP4_CFG_TRANS_AT_Y7_VAL(regval)          (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB EP4 CFG: TRANS_AT_Y7 Bit Value */
#define USB_EP4_CFG_CARETTNUM                    BIT(3)                                      /*!< Only valid when act as host and in TX direction when perform hub split periodical transaction. In each micro frame, only add a new EP for transaction with the same TTNum. */
#define USB_EP4_CFG_CARETTNUM_OFS                3U                                          /*!< USB EP4 CFG: CARETTNUM Bit Offset */
#define USB_EP4_CFG_CARETTNUM_VAL(regval)            (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP4 CFG: CARETTNUM Bit Value */
#define USB_EP4_CFG_SEND_GET_ALLPKTS             BIT(4)                                      /*!< Send all packets in the EP FIFO after TxPktRdy has been set when act as TX. Or get packets with the number of TXRX_MAX_NUM and then set RxPktRdy interrupt when act as RX.  Only valid in Isochronous or Interrupt transaction. */
#define USB_EP4_CFG_SEND_GET_ALLPKTS_OFS         4U                                          /*!< USB EP4 CFG: SEND_GET_ALLPKTS Bit Offset */
#define USB_EP4_CFG_SEND_GET_ALLPKTS_VAL(regval)     (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP4 CFG: SEND_GET_ALLPKTS Bit Value */
#define USB_EP4_CFG_RSVD_5_7                     BITS(5,7)
#define USB_EP4_CFG_AUTO_REQ                     BIT(8)                                      /*!< Only valid when act as host and in RX direction. If the CPU sets this bit, the ReqIn bit will be automatically set when the RxPktRdy bit is cleared. Note: This bit is automatically cleared when a short packet is received */
#define USB_EP4_CFG_AUTO_REQ_OFS                 8U                                          /*!< USB EP4 CFG: AUTO_REQ Bit Offset */
#define USB_EP4_CFG_AUTO_REQ_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< USB EP4 CFG: AUTO_REQ Bit Value */
#define USB_EP4_CFG_RSVD_9_18                    BITS(9,18)
#define USB_EP4_CFG_AUTO_CLEAR                   BIT(19)                                      /*!< Only valid when work in RX direction and Bulk mode If CPU sets this bit, RxPktRdy would be automatically cleared when data of the maximum packet size is unloaded from the Rx FIFO. If a packet of less than the maximum packet size is unloaded, then RxPktRdy need to be cleared manually. Note: Should not be set for either high-bandwidth Isochronous or Interrupt endpoints. */
#define USB_EP4_CFG_AUTO_CLEAR_OFS               19U                                          /*!< USB EP4 CFG: AUTO_CLEAR Bit Offset */
#define USB_EP4_CFG_AUTO_CLEAR_VAL(regval)           (BIT(19) & ((uint32_t)(regval) << 19))        /*!< USB EP4 CFG: AUTO_CLEAR Bit Value */
#define USB_EP4_CFG_RX_FIFO_FULL                 BIT(20)                                      /*!< Only valid when work in RX direction. Controller set this bit when RX FIFO not available to receive one packet. */
#define USB_EP4_CFG_TX_FIFO_FULL                 BIT(21)                                      /*!< Only valid when work in TX direction. Controller set this bit when TX FIFO not available to receive one packet. */
#define USB_EP4_CFG_RSVD_22_23                   BITS(22,23)
#define USB_EP4_CFG_FORCE_DATA_TOG               BIT(24)                                      /*!< Only valid when work in TX direction. CPU set this bit to force endpoint data toggle to switch, regardless whether ACK received or not. This bit would be set usually in Isochronous mode. */
#define USB_EP4_CFG_FORCE_DATA_TOG_OFS           24U                                          /*!< USB EP4 CFG: FORCE_DATA_TOG Bit Offset */
#define USB_EP4_CFG_FORCE_DATA_TOG_VAL(regval)       (BIT(24) & ((uint32_t)(regval) << 24))        /*!< USB EP4 CFG: FORCE_DATA_TOG Bit Value */
#define USB_EP4_CFG_ONE_PKT_AVAIL                BIT(25)                                      /*!< Only valid when act as peripheral. At least one maximum sized packet in TX FIFO. */
#define USB_EP4_CFG_AUTO_SET                     BIT(26)                                      /*!< Only valid when work in TX direction. If CPU sets this bit, TxPktRdy would be automatically set when data of the maximum packet size is loaded into the TX FIFO. If a packet of less than the maximum packet size is loaded, then TxPktRdy need to be set manually. Note: Should not be set for either high-bandwidth Isochronous or Interrupt endpoints. */
#define USB_EP4_CFG_AUTO_SET_OFS                 26U                                          /*!< USB EP4 CFG: AUTO_SET Bit Offset */
#define USB_EP4_CFG_AUTO_SET_VAL(regval)             (BIT(26) & ((uint32_t)(regval) << 26))        /*!< USB EP4 CFG: AUTO_SET Bit Value */
#define USB_EP4_CFG_ISO_MODE                     BIT(27)                                      /*!< Only valid when act as peripheral. CPU set this endpoint in Isochronous Mode. */
#define USB_EP4_CFG_ISO_MODE_OFS                 27U                                          /*!< USB EP4 CFG: ISO_MODE Bit Offset */
#define USB_EP4_CFG_ISO_MODE_VAL(regval)             (BIT(27) & ((uint32_t)(regval) << 27))        /*!< USB EP4 CFG: ISO_MODE Bit Value */
#define USB_EP4_CFG_CLR_DATA_TOG                 BIT(28)                                      /*!< CPU set this bit to reset endpoint data toggle to 0. Controller would clear it after reset data toggle. */
#define USB_EP4_CFG_CLR_DATA_TOG_OFS             28U                                          /*!< USB EP4 CFG: CLR_DATA_TOG Bit Offset */
#define USB_EP4_CFG_CLR_DATA_TOG_VAL(regval)         (BIT(28) & ((uint32_t)(regval) << 28))        /*!< USB EP4 CFG: CLR_DATA_TOG Bit Value */
#define USB_EP4_CFG_RSVD_29_30                   BITS(29,30)
#define USB_EP4_CFG_ACT_RX                       BIT(31)                                      /*!< Direction of this endpoint: - 1'b0: TX - 1'b1: RX */
#define USB_EP4_CFG_ACT_RX_OFS                   31U                                          /*!< USB EP4 CFG: ACT_RX Bit Offset */
#define USB_EP4_CFG_ACT_RX_VAL(regval)               (BIT(31) & ((uint32_t)(regval) << 31))        /*!< USB EP4 CFG: ACT_RX Bit Value */
#define USB_EP4_CFG_ACT_RX_TX                         0x0UL                                             /*!< TX */
#define USB_EP4_CFG_ACT_RX_RX                         BIT(31)                                                  /*!< RX */

/**
  * \brief Check the USB ep4_cfg act_rx bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid act_rx bit.
  * \retval 1 This is a valid act_rx bit.
  */
#define IS_USB_EP4_CFG_ACT_RX(regval)                 (\
                                           ((regval) == USB_EP4_CFG_ACT_RX_TX                  ) || \
                                           ((regval) == USB_EP4_CFG_ACT_RX_RX                  )  \
                                                 )

 /* ===== USB EP4_REQ_PKT_CNT Register definition ===== */
#define USB_EP4_REQ_PKT_CNT_REQ_PKT_COUNT_MASK           BITS(0,15)                                   /*!< USB EP4 REQ PKT CNT: REQ_PKT_COUNT Bit Mask */
#define USB_EP4_REQ_PKT_CNT_REQ_PKT_COUNT_OFS            0U                                          /*!< USB EP4 REQ PKT CNT: REQ_PKT_COUNT Bit Offset */
#define USB_EP4_REQ_PKT_CNT_REQ_PKT_COUNT(regval)        (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< USB EP4 REQ PKT CNT: REQ_PKT_COUNT Bit Value */
#define USB_EP4_REQ_PKT_CNT_RSVD_16_31                   BITS(16,31)

 /* ===== USB EP4_EPX_TRAN Register definition ===== */
#define USB_EP4_EPX_TRAN_TXRX_MAX_PLD_MASK            BITS(0,10)                                   /*!< USB EP4 EPX TRAN: TXRX_MAX_PLD Bit Mask */
#define USB_EP4_EPX_TRAN_TXRX_MAX_PLD_OFS             0U                                          /*!< USB EP4 EPX TRAN: TXRX_MAX_PLD Bit Offset */
#define USB_EP4_EPX_TRAN_TXRX_MAX_PLD(regval)         (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< USB EP4 EPX TRAN: TXRX_MAX_PLD Bit Value */
#define USB_EP4_EPX_TRAN_RSVD_11_11                   BIT(11)                                      /*!< Reserved */
#define USB_EP4_EPX_TRAN_TXRX_MAX_NUM_MASK            BITS(12,13)                                   /*!< USB EP4 EPX TRAN: TXRX_MAX_NUM Bit Mask */
#define USB_EP4_EPX_TRAN_TXRX_MAX_NUM_OFS             12U                                          /*!< USB EP4 EPX TRAN: TXRX_MAX_NUM Bit Offset */
#define USB_EP4_EPX_TRAN_TXRX_MAX_NUM(regval)         (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< USB EP4 EPX TRAN: TXRX_MAX_NUM Bit Value */
#define USB_EP4_EPX_TRAN_RSVD_14_15                   BITS(14,15)
#define USB_EP4_EPX_TRAN_TXRX_PRTCL_MASK              BITS(16,17)                                   /*!< USB EP4 EPX TRAN: TXRX_PRTCL Bit Mask */
#define USB_EP4_EPX_TRAN_TXRX_PRTCL_OFS               16U                                          /*!< USB EP4 EPX TRAN: TXRX_PRTCL Bit Offset */
#define USB_EP4_EPX_TRAN_TXRX_PRTCL(regval)           (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< USB EP4 EPX TRAN: TXRX_PRTCL Bit Value */
#define USB_EP4_EPX_TRAN_TXRX_PRTCL_UNUSED                 USB_EP4_EPX_TRAN_TXRX_PRTCL(0)                                          /*!< UNUSED */
#define USB_EP4_EPX_TRAN_TXRX_PRTCL_ISOCHRONOUS             USB_EP4_EPX_TRAN_TXRX_PRTCL(1)                                          /*!< ISOCHRONOUS */
#define USB_EP4_EPX_TRAN_TXRX_PRTCL_BULK                   USB_EP4_EPX_TRAN_TXRX_PRTCL(2)                                          /*!< BULK */
#define USB_EP4_EPX_TRAN_TXRX_PRTCL_INTERRUPT              USB_EP4_EPX_TRAN_TXRX_PRTCL(3)                                          /*!< INTERRUPT */

/**
  * \brief Check the USB ep4_epx_tran txrx_prtcl bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid txrx_prtcl bits.
  * \retval 1 This is a valid txrx_prtcl bits.
  */
#define IS_USB_EP4_EPX_TRAN_TXRX_PRTCL(regval)             (\
                                       ((regval) == USB_EP4_EPX_TRAN_TXRX_PRTCL_UNUSED              ) || \
                                       ((regval) == USB_EP4_EPX_TRAN_TXRX_PRTCL_ISOCHRONOUS         ) || \
                                       ((regval) == USB_EP4_EPX_TRAN_TXRX_PRTCL_BULK                ) || \
                                       ((regval) == USB_EP4_EPX_TRAN_TXRX_PRTCL_INTERRUPT           )  \
                                                 )

#define USB_EP4_EPX_TRAN_RSVD_18_19                   BITS(18,19)
#define USB_EP4_EPX_TRAN_TXRX_EP_MASK                 BITS(20,23)                                   /*!< USB EP4 EPX TRAN: TXRX_EP Bit Mask */
#define USB_EP4_EPX_TRAN_TXRX_EP_OFS                  20U                                          /*!< USB EP4 EPX TRAN: TXRX_EP Bit Offset */
#define USB_EP4_EPX_TRAN_TXRX_EP(regval)              (BITS(20,23) & ((uint32_t)(regval) << 20))        /*!< USB EP4 EPX TRAN: TXRX_EP Bit Value */
#define USB_EP4_EPX_TRAN_TXRX_INTVAL_MASK             BITS(24,31)                                   /*!< USB EP4 EPX TRAN: TXRX_INTVAL Bit Mask */
#define USB_EP4_EPX_TRAN_TXRX_INTVAL_OFS              24U                                          /*!< USB EP4 EPX TRAN: TXRX_INTVAL Bit Offset */
#define USB_EP4_EPX_TRAN_TXRX_INTVAL(regval)          (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< USB EP4 EPX TRAN: TXRX_INTVAL Bit Value */

 /* ===== USB EP4_RX_BYTES Register definition ===== */
#define USB_EP4_RX_BYTES_RX_BYTES                     BITS(0,14)
#define USB_EP4_RX_BYTES_RSVD_15_31                   BITS(15,31)

 /* ===== USB EP4_TX_BYTES Register definition ===== */
#define USB_EP4_TX_BYTES_TX_BYTES                     BITS(0,14)
#define USB_EP4_TX_BYTES_RSVD_15_31                   BITS(15,31)

 /* ===== USB EP4_DETAIL_INT_ST Register definition ===== */
#define USB_EP4_DETAIL_INT_ST_SENT_STALL                   BIT(0)                                      /*!< Only valid when act as a peripheral. Controller has sent STALL handshake to host. This bit would be cleared after CPU read it. */
#define USB_EP4_DETAIL_INT_ST_SENT_STALL_OFS               0U                                          /*!< USB EP4 DETAIL INT ST: SENT_STALL Bit Offset */
#define USB_EP4_DETAIL_INT_ST_SENT_STALL_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP4 DETAIL INT ST: SENT_STALL Bit Value */
#define USB_EP4_DETAIL_INT_ST_RCV_STALL                    BIT(1)                                      /*!< Only valid when act as a host. Controller has received STALL handshake. This bit would be cleared after CPU clear it. */
#define USB_EP4_DETAIL_INT_ST_RCV_STALL_OFS                1U                                          /*!< USB EP4 DETAIL INT ST: RCV_STALL Bit Offset */
#define USB_EP4_DETAIL_INT_ST_RCV_STALL_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP4 DETAIL INT ST: RCV_STALL Bit Value */
#define USB_EP4_DETAIL_INT_ST_NO_RSP_ERR                   BIT(2)                                      /*!< Only valid when act as a host. This bit will be set when three attempts have been made to perform a transaction with no response from the peripheral. It would be cleared automatically after CPU read it. */
#define USB_EP4_DETAIL_INT_ST_NO_RSP_ERR_OFS               2U                                          /*!< USB EP4 DETAIL INT ST: NO_RSP_ERR Bit Offset */
#define USB_EP4_DETAIL_INT_ST_NO_RSP_ERR_VAL(regval)           (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB EP4 DETAIL INT ST: NO_RSP_ERR Bit Value */
#define USB_EP4_DETAIL_INT_ST_NAK_TIMEOUT                  BIT(3)                                      /*!< Only valid when act as a host. Controller set this bit when receive NAK for longer than the time configured in NAKLimit. It would be cleared automatically after CPU read it. */
#define USB_EP4_DETAIL_INT_ST_NAK_TIMEOUT_OFS              3U                                          /*!< USB EP4 DETAIL INT ST: NAK_TIMEOUT Bit Offset */
#define USB_EP4_DETAIL_INT_ST_NAK_TIMEOUT_VAL(regval)          (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP4 DETAIL INT ST: NAK_TIMEOUT Bit Value */
#define USB_EP4_DETAIL_INT_ST_INT_RCV_NAK                  BIT(4)                                      /*!< Only valid when act as a host in interrupt mode. Receive NAK from peripheral. Not issue further transactions for that endpoint until the next microframe. */
#define USB_EP4_DETAIL_INT_ST_INT_RCV_NAK_OFS              4U                                          /*!< USB EP4 DETAIL INT ST: INT_RCV_NAK Bit Offset */
#define USB_EP4_DETAIL_INT_ST_INT_RCV_NAK_VAL(regval)          (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP4 DETAIL INT ST: INT_RCV_NAK Bit Value */
#define USB_EP4_DETAIL_INT_ST_SPLIT_EP_HALTED              BIT(5)                                      /*!< Only valid when act as a host in split transaction.  Peripheral endpoint halted. */
#define USB_EP4_DETAIL_INT_ST_SPLIT_EP_HALTED_OFS          5U                                          /*!< USB EP4 DETAIL INT ST: SPLIT_EP_HALTED Bit Offset */
#define USB_EP4_DETAIL_INT_ST_SPLIT_EP_HALTED_VAL(regval)      (BIT(5) & ((uint32_t)(regval) << 5))        /*!< USB EP4 DETAIL INT ST: SPLIT_EP_HALTED Bit Value */
#define USB_EP4_DETAIL_INT_ST_RSVD_6_12                    BITS(6,12)
#define USB_EP4_DETAIL_INT_ST_ISO_OVERLEN_ERR              BIT(13)                                      /*!< Only valid when in RX direction. Controller set this bit when received packet length is more than configured TxRxMaxPayload. */
#define USB_EP4_DETAIL_INT_ST_ISO_OVERLEN_ERR_OFS          13U                                          /*!< USB EP4 DETAIL INT ST: ISO_OVERLEN_ERR Bit Offset */
#define USB_EP4_DETAIL_INT_ST_ISO_OVERLEN_ERR_VAL(regval)      (BIT(13) & ((uint32_t)(regval) << 13))        /*!< USB EP4 DETAIL INT ST: ISO_OVERLEN_ERR Bit Value */
#define USB_EP4_DETAIL_INT_ST_ISO_TIMEOUT                  BIT(14)                                      /*!< Only valid when in RX direction. Controller set this bit when waiting data timeout. */
#define USB_EP4_DETAIL_INT_ST_ISO_TIMEOUT_OFS              14U                                          /*!< USB EP4 DETAIL INT ST: ISO_TIMEOUT Bit Offset */
#define USB_EP4_DETAIL_INT_ST_ISO_TIMEOUT_VAL(regval)          (BIT(14) & ((uint32_t)(regval) << 14))        /*!< USB EP4 DETAIL INT ST: ISO_TIMEOUT Bit Value */
#define USB_EP4_DETAIL_INT_ST_ISO_LEN_ERR                  BIT(15)                                      /*!< Only valid when in RX direction. Controller set this bit when receive short packet. */
#define USB_EP4_DETAIL_INT_ST_ISO_LEN_ERR_OFS              15U                                          /*!< USB EP4 DETAIL INT ST: ISO_LEN_ERR Bit Offset */
#define USB_EP4_DETAIL_INT_ST_ISO_LEN_ERR_VAL(regval)          (BIT(15) & ((uint32_t)(regval) << 15))        /*!< USB EP4 DETAIL INT ST: ISO_LEN_ERR Bit Value */
#define USB_EP4_DETAIL_INT_ST_ISO_OVRFLOW                  BIT(16)                                      /*!< Only valid when act as peripheral and in RX direction. Controller set this bit when RX FIFO cannot receive a OUT packet. CPU could write zero to clear it. */
#define USB_EP4_DETAIL_INT_ST_ISO_OVRFLOW_OFS              16U                                          /*!< USB EP4 DETAIL INT ST: ISO_OVRFLOW Bit Offset */
#define USB_EP4_DETAIL_INT_ST_ISO_OVRFLOW_VAL(regval)          (BIT(16) & ((uint32_t)(regval) << 16))        /*!< USB EP4 DETAIL INT ST: ISO_OVRFLOW Bit Value */
#define USB_EP4_DETAIL_INT_ST_ISO_PID_ERR                  BIT(17)                                      /*!< Only valid when work in RX direction and ISO mode. Controller set this bit to indicate PID Error received. CPU could write zero to clear it. */
#define USB_EP4_DETAIL_INT_ST_ISO_PID_ERR_OFS              17U                                          /*!< USB EP4 DETAIL INT ST: ISO_PID_ERR Bit Offset */
#define USB_EP4_DETAIL_INT_ST_ISO_PID_ERR_VAL(regval)          (BIT(17) & ((uint32_t)(regval) << 17))        /*!< USB EP4 DETAIL INT ST: ISO_PID_ERR Bit Value */
#define USB_EP4_DETAIL_INT_ST_ISO_DATA_ERR                 BIT(18)                                      /*!< Only valid when work in RX direction and ISO mode. Controller set this bit when packet has a CRC error or bit-stuff error. CPU could write zero to clear it. */
#define USB_EP4_DETAIL_INT_ST_ISO_DATA_ERR_OFS             18U                                          /*!< USB EP4 DETAIL INT ST: ISO_DATA_ERR Bit Offset */
#define USB_EP4_DETAIL_INT_ST_ISO_DATA_ERR_VAL(regval)         (BIT(18) & ((uint32_t)(regval) << 18))        /*!< USB EP4 DETAIL INT ST: ISO_DATA_ERR Bit Value */
#define USB_EP4_DETAIL_INT_ST_ISO_INSUFF_RX                BIT(19)                                      /*!< Only valid when work in RX direction and ISO mode. Controller set this bit to indicate insufficient OUT token received from host. CPU could write zero to clear it. */
#define USB_EP4_DETAIL_INT_ST_ISO_INSUFF_RX_OFS            19U                                          /*!< USB EP4 DETAIL INT ST: ISO_INSUFF_RX Bit Offset */
#define USB_EP4_DETAIL_INT_ST_ISO_INSUFF_RX_VAL(regval)        (BIT(19) & ((uint32_t)(regval) << 19))        /*!< USB EP4 DETAIL INT ST: ISO_INSUFF_RX Bit Value */
#define USB_EP4_DETAIL_INT_ST_SET_RX_PKTRDY                BIT(20)                                      /*!< Controller set this bit after a packet has been received. CPU clear it after read the packet. */
#define USB_EP4_DETAIL_INT_ST_SET_RX_PKTRDY_OFS            20U                                          /*!< USB EP4 DETAIL INT ST: SET_RX_PKTRDY Bit Offset */
#define USB_EP4_DETAIL_INT_ST_SET_RX_PKTRDY_VAL(regval)        (BIT(20) & ((uint32_t)(regval) << 20))        /*!< USB EP4 DETAIL INT ST: SET_RX_PKTRDY Bit Value */
#define USB_EP4_DETAIL_INT_ST_RXFIFO_UNDERFLOW             BIT(21)                                      /*!< RX FIFO is underflow. */
#define USB_EP4_DETAIL_INT_ST_RXFIFO_UNDERFLOW_OFS         21U                                          /*!< USB EP4 DETAIL INT ST: RXFIFO_UNDERFLOW Bit Offset */
#define USB_EP4_DETAIL_INT_ST_RXFIFO_UNDERFLOW_VAL(regval)     (BIT(21) & ((uint32_t)(regval) << 21))        /*!< USB EP4 DETAIL INT ST: RXFIFO_UNDERFLOW Bit Value */
#define USB_EP4_DETAIL_INT_ST_RSVD_22_22                   BIT(22)                                      /*!< Reserved */
#define USB_EP4_DETAIL_INT_ST_ISO_LESS_DATA                BIT(23)                                      /*!< Only valid when act as peripheral and in TX direction. Controller set this bit to indicate TX data in FIFO is less than TxRxMaxNum in Isochronous Mode. */
#define USB_EP4_DETAIL_INT_ST_ISO_LESS_DATA_OFS            23U                                          /*!< USB EP4 DETAIL INT ST: ISO_LESS_DATA Bit Offset */
#define USB_EP4_DETAIL_INT_ST_ISO_LESS_DATA_VAL(regval)        (BIT(23) & ((uint32_t)(regval) << 23))        /*!< USB EP4 DETAIL INT ST: ISO_LESS_DATA Bit Value */
#define USB_EP4_DETAIL_INT_ST_ISO_INSUFF_TX                BIT(24)                                      /*!< Only valid when act as peripheral and in TX direction. Controller set this bit to indicate insufficient IN token received from host in Isochronous Mode. CPU could write zero to clear it. */
#define USB_EP4_DETAIL_INT_ST_ISO_INSUFF_TX_OFS            24U                                          /*!< USB EP4 DETAIL INT ST: ISO_INSUFF_TX Bit Offset */
#define USB_EP4_DETAIL_INT_ST_ISO_INSUFF_TX_VAL(regval)        (BIT(24) & ((uint32_t)(regval) << 24))        /*!< USB EP4 DETAIL INT ST: ISO_INSUFF_TX Bit Value */
#define USB_EP4_DETAIL_INT_ST_INCOMP_TX                    BIT(25)                                      /*!< Only valid when act as host and in TX direction. Controller set this bit to indicate no response received from peripheral when transmit in interrupt mode. CPU could write zero to clear it. */
#define USB_EP4_DETAIL_INT_ST_INCOMP_TX_OFS                25U                                          /*!< USB EP4 DETAIL INT ST: INCOMP_TX Bit Offset */
#define USB_EP4_DETAIL_INT_ST_INCOMP_TX_VAL(regval)            (BIT(25) & ((uint32_t)(regval) << 25))        /*!< USB EP4 DETAIL INT ST: INCOMP_TX Bit Value */
#define USB_EP4_DETAIL_INT_ST_DATA_NOT_RDY                 BIT(26)                                      /*!< Only valid when act as peripheral and in TX direction. Controller set this bit if a IN token received but TxPktRdy not set. CPU could write zero to clear it. */
#define USB_EP4_DETAIL_INT_ST_DATA_NOT_RDY_OFS             26U                                          /*!< USB EP4 DETAIL INT ST: DATA_NOT_RDY Bit Offset */
#define USB_EP4_DETAIL_INT_ST_DATA_NOT_RDY_VAL(regval)         (BIT(26) & ((uint32_t)(regval) << 26))        /*!< USB EP4 DETAIL INT ST: DATA_NOT_RDY Bit Value */
#define USB_EP4_DETAIL_INT_ST_TXFIFO_OVRFLOW               BIT(27)                                      /*!< TX FIFO is overflow because CPU write more data than the FIFO could get. */
#define USB_EP4_DETAIL_INT_ST_TXFIFO_OVRFLOW_OFS           27U                                          /*!< USB EP4 DETAIL INT ST: TXFIFO_OVRFLOW Bit Offset */
#define USB_EP4_DETAIL_INT_ST_TXFIFO_OVRFLOW_VAL(regval)       (BIT(27) & ((uint32_t)(regval) << 27))        /*!< USB EP4 DETAIL INT ST: TXFIFO_OVRFLOW Bit Value */
#define USB_EP4_DETAIL_INT_ST_CLR_TX_PKTRDY                BIT(28)                                      /*!< Controller would set it after unload all packets from FIFO. */
#define USB_EP4_DETAIL_INT_ST_CLR_TX_PKTRDY_OFS            28U                                          /*!< USB EP4 DETAIL INT ST: CLR_TX_PKTRDY Bit Offset */
#define USB_EP4_DETAIL_INT_ST_CLR_TX_PKTRDY_VAL(regval)        (BIT(28) & ((uint32_t)(regval) << 28))        /*!< USB EP4 DETAIL INT ST: CLR_TX_PKTRDY Bit Value */
#define USB_EP4_DETAIL_INT_ST_RSVC_29_31                   BITS(29,31)

 /* ===== USB EP4_DETAIL_INT_EN Register definition ===== */
#define USB_EP4_DETAIL_INT_EN_SENT_STALL                   BIT(0)                                      /*!< Stall token has been sent interrupt enable. */
#define USB_EP4_DETAIL_INT_EN_SENT_STALL_OFS               0U                                          /*!< USB EP4 DETAIL INT EN: SENT_STALL Bit Offset */
#define USB_EP4_DETAIL_INT_EN_SENT_STALL_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP4 DETAIL INT EN: SENT_STALL Bit Value */
#define USB_EP4_DETAIL_INT_EN_RCV_STALL                    BIT(1)                                      /*!< Receive STALL interrupt enable. */
#define USB_EP4_DETAIL_INT_EN_RCV_STALL_OFS                1U                                          /*!< USB EP4 DETAIL INT EN: RCV_STALL Bit Offset */
#define USB_EP4_DETAIL_INT_EN_RCV_STALL_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP4 DETAIL INT EN: RCV_STALL Bit Value */
#define USB_EP4_DETAIL_INT_EN_NO_RSP_ERR                   BIT(2)                                      /*!< No response error interrupt enable. */
#define USB_EP4_DETAIL_INT_EN_NO_RSP_ERR_OFS               2U                                          /*!< USB EP4 DETAIL INT EN: NO_RSP_ERR Bit Offset */
#define USB_EP4_DETAIL_INT_EN_NO_RSP_ERR_VAL(regval)           (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB EP4 DETAIL INT EN: NO_RSP_ERR Bit Value */
#define USB_EP4_DETAIL_INT_EN_NAK_TIMEOUT                  BIT(3)                                      /*!< Receive NAK timeout interrupt enable. */
#define USB_EP4_DETAIL_INT_EN_NAK_TIMEOUT_OFS              3U                                          /*!< USB EP4 DETAIL INT EN: NAK_TIMEOUT Bit Offset */
#define USB_EP4_DETAIL_INT_EN_NAK_TIMEOUT_VAL(regval)          (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP4 DETAIL INT EN: NAK_TIMEOUT Bit Value */
#define USB_EP4_DETAIL_INT_EN_INT_RCV_NAK                  BIT(4)                                      /*!< Receive NAK from peripheral interrupt enable. */
#define USB_EP4_DETAIL_INT_EN_INT_RCV_NAK_OFS              4U                                          /*!< USB EP4 DETAIL INT EN: INT_RCV_NAK Bit Offset */
#define USB_EP4_DETAIL_INT_EN_INT_RCV_NAK_VAL(regval)          (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP4 DETAIL INT EN: INT_RCV_NAK Bit Value */
#define USB_EP4_DETAIL_INT_EN_SPLIT_EP_HALTED              BIT(5)                                      /*!< Endpoint halted interrupt enable. */
#define USB_EP4_DETAIL_INT_EN_SPLIT_EP_HALTED_OFS          5U                                          /*!< USB EP4 DETAIL INT EN: SPLIT_EP_HALTED Bit Offset */
#define USB_EP4_DETAIL_INT_EN_SPLIT_EP_HALTED_VAL(regval)      (BIT(5) & ((uint32_t)(regval) << 5))        /*!< USB EP4 DETAIL INT EN: SPLIT_EP_HALTED Bit Value */
#define USB_EP4_DETAIL_INT_EN_RSVD_6_12                    BITS(6,12)
#define USB_EP4_DETAIL_INT_EN_ISO_OVERLEN_ERR              BIT(13)                                      /*!< Over-length error found in receive packet interrupt enable. */
#define USB_EP4_DETAIL_INT_EN_ISO_OVERLEN_ERR_OFS          13U                                          /*!< USB EP4 DETAIL INT EN: ISO_OVERLEN_ERR Bit Offset */
#define USB_EP4_DETAIL_INT_EN_ISO_OVERLEN_ERR_VAL(regval)      (BIT(13) & ((uint32_t)(regval) << 13))        /*!< USB EP4 DETAIL INT EN: ISO_OVERLEN_ERR Bit Value */
#define USB_EP4_DETAIL_INT_EN_ISO_TIMEOUT                  BIT(14)                                      /*!< Timeout error found in receive packet interrupt enable. */
#define USB_EP4_DETAIL_INT_EN_ISO_TIMEOUT_OFS              14U                                          /*!< USB EP4 DETAIL INT EN: ISO_TIMEOUT Bit Offset */
#define USB_EP4_DETAIL_INT_EN_ISO_TIMEOUT_VAL(regval)          (BIT(14) & ((uint32_t)(regval) << 14))        /*!< USB EP4 DETAIL INT EN: ISO_TIMEOUT Bit Value */
#define USB_EP4_DETAIL_INT_EN_ISO_LEN_ERR                  BIT(15)                                      /*!< Short packet error found in receive packet interrupt enable. */
#define USB_EP4_DETAIL_INT_EN_ISO_LEN_ERR_OFS              15U                                          /*!< USB EP4 DETAIL INT EN: ISO_LEN_ERR Bit Offset */
#define USB_EP4_DETAIL_INT_EN_ISO_LEN_ERR_VAL(regval)          (BIT(15) & ((uint32_t)(regval) << 15))        /*!< USB EP4 DETAIL INT EN: ISO_LEN_ERR Bit Value */
#define USB_EP4_DETAIL_INT_EN_ISO_OVRFLOW                  BIT(16)                                      /*!< More transaction request occurred interrupt enable. */
#define USB_EP4_DETAIL_INT_EN_ISO_OVRFLOW_OFS              16U                                          /*!< USB EP4 DETAIL INT EN: ISO_OVRFLOW Bit Offset */
#define USB_EP4_DETAIL_INT_EN_ISO_OVRFLOW_VAL(regval)          (BIT(16) & ((uint32_t)(regval) << 16))        /*!< USB EP4 DETAIL INT EN: ISO_OVRFLOW Bit Value */
#define USB_EP4_DETAIL_INT_EN_ISO_PID_ERR                  BIT(17)                                      /*!< PID error found in receive packet interrupt enable. */
#define USB_EP4_DETAIL_INT_EN_ISO_PID_ERR_OFS              17U                                          /*!< USB EP4 DETAIL INT EN: ISO_PID_ERR Bit Offset */
#define USB_EP4_DETAIL_INT_EN_ISO_PID_ERR_VAL(regval)          (BIT(17) & ((uint32_t)(regval) << 17))        /*!< USB EP4 DETAIL INT EN: ISO_PID_ERR Bit Value */
#define USB_EP4_DETAIL_INT_EN_ISO_DATA_ERR                 BIT(18)                                      /*!< CRC error found in receive packet interrupt enable. */
#define USB_EP4_DETAIL_INT_EN_ISO_DATA_ERR_OFS             18U                                          /*!< USB EP4 DETAIL INT EN: ISO_DATA_ERR Bit Offset */
#define USB_EP4_DETAIL_INT_EN_ISO_DATA_ERR_VAL(regval)         (BIT(18) & ((uint32_t)(regval) << 18))        /*!< USB EP4 DETAIL INT EN: ISO_DATA_ERR Bit Value */
#define USB_EP4_DETAIL_INT_EN_ISO_INSUFF_RX                BIT(19)                                      /*!< Insufficient OUT token received from host interrupt enable. */
#define USB_EP4_DETAIL_INT_EN_ISO_INSUFF_RX_OFS            19U                                          /*!< USB EP4 DETAIL INT EN: ISO_INSUFF_RX Bit Offset */
#define USB_EP4_DETAIL_INT_EN_ISO_INSUFF_RX_VAL(regval)        (BIT(19) & ((uint32_t)(regval) << 19))        /*!< USB EP4 DETAIL INT EN: ISO_INSUFF_RX Bit Value */
#define USB_EP4_DETAIL_INT_EN_SET_RX_PKTRDY                BIT(20)                                      /*!< Set RxPktRdy interrupt enable. */
#define USB_EP4_DETAIL_INT_EN_SET_RX_PKTRDY_OFS            20U                                          /*!< USB EP4 DETAIL INT EN: SET_RX_PKTRDY Bit Offset */
#define USB_EP4_DETAIL_INT_EN_SET_RX_PKTRDY_VAL(regval)        (BIT(20) & ((uint32_t)(regval) << 20))        /*!< USB EP4 DETAIL INT EN: SET_RX_PKTRDY Bit Value */
#define USB_EP4_DETAIL_INT_EN_RXFIFO_UNDERFLOW             BIT(21)                                      /*!< RX FIFO underflow interrupt enable. */
#define USB_EP4_DETAIL_INT_EN_RXFIFO_UNDERFLOW_OFS         21U                                          /*!< USB EP4 DETAIL INT EN: RXFIFO_UNDERFLOW Bit Offset */
#define USB_EP4_DETAIL_INT_EN_RXFIFO_UNDERFLOW_VAL(regval)     (BIT(21) & ((uint32_t)(regval) << 21))        /*!< USB EP4 DETAIL INT EN: RXFIFO_UNDERFLOW Bit Value */
#define USB_EP4_DETAIL_INT_EN_RSVD_22_22                   BIT(22)                                      /*!< Reserved */
#define USB_EP4_DETAIL_INT_EN_ISO_LESS_DATA                BIT(23)                                      /*!< TX data in FIFO is less than TXRX_MAX_NUM interrupt enable. */
#define USB_EP4_DETAIL_INT_EN_ISO_LESS_DATA_OFS            23U                                          /*!< USB EP4 DETAIL INT EN: ISO_LESS_DATA Bit Offset */
#define USB_EP4_DETAIL_INT_EN_ISO_LESS_DATA_VAL(regval)        (BIT(23) & ((uint32_t)(regval) << 23))        /*!< USB EP4 DETAIL INT EN: ISO_LESS_DATA Bit Value */
#define USB_EP4_DETAIL_INT_EN_ISO_INSUFF_TX                BIT(24)                                      /*!< Insufficient IN token received from host interrupt enable. */
#define USB_EP4_DETAIL_INT_EN_ISO_INSUFF_TX_OFS            24U                                          /*!< USB EP4 DETAIL INT EN: ISO_INSUFF_TX Bit Offset */
#define USB_EP4_DETAIL_INT_EN_ISO_INSUFF_TX_VAL(regval)        (BIT(24) & ((uint32_t)(regval) << 24))        /*!< USB EP4 DETAIL INT EN: ISO_INSUFF_TX Bit Value */
#define USB_EP4_DETAIL_INT_EN_INCOMP_TX                    BIT(25)                                      /*!< No response received interrupt enable. */
#define USB_EP4_DETAIL_INT_EN_INCOMP_TX_OFS                25U                                          /*!< USB EP4 DETAIL INT EN: INCOMP_TX Bit Offset */
#define USB_EP4_DETAIL_INT_EN_INCOMP_TX_VAL(regval)            (BIT(25) & ((uint32_t)(regval) << 25))        /*!< USB EP4 DETAIL INT EN: INCOMP_TX Bit Value */
#define USB_EP4_DETAIL_INT_EN_DATA_NOT_RDY                 BIT(26)                                      /*!< Data not ready when receive IN token interrupt enable. */
#define USB_EP4_DETAIL_INT_EN_DATA_NOT_RDY_OFS             26U                                          /*!< USB EP4 DETAIL INT EN: DATA_NOT_RDY Bit Offset */
#define USB_EP4_DETAIL_INT_EN_DATA_NOT_RDY_VAL(regval)         (BIT(26) & ((uint32_t)(regval) << 26))        /*!< USB EP4 DETAIL INT EN: DATA_NOT_RDY Bit Value */
#define USB_EP4_DETAIL_INT_EN_TXFIFO_OVRFLOW               BIT(27)                                      /*!< TX FIFO overflow interrupt enable. */
#define USB_EP4_DETAIL_INT_EN_TXFIFO_OVRFLOW_OFS           27U                                          /*!< USB EP4 DETAIL INT EN: TXFIFO_OVRFLOW Bit Offset */
#define USB_EP4_DETAIL_INT_EN_TXFIFO_OVRFLOW_VAL(regval)       (BIT(27) & ((uint32_t)(regval) << 27))        /*!< USB EP4 DETAIL INT EN: TXFIFO_OVRFLOW Bit Value */
#define USB_EP4_DETAIL_INT_EN_CLR_TX_PKTRDY                BIT(28)                                      /*!< Clear TxPktRdy interrupt enable. */
#define USB_EP4_DETAIL_INT_EN_CLR_TX_PKTRDY_OFS            28U                                          /*!< USB EP4 DETAIL INT EN: CLR_TX_PKTRDY Bit Offset */
#define USB_EP4_DETAIL_INT_EN_CLR_TX_PKTRDY_VAL(regval)        (BIT(28) & ((uint32_t)(regval) << 28))        /*!< USB EP4 DETAIL INT EN: CLR_TX_PKTRDY Bit Value */
#define USB_EP4_DETAIL_INT_EN_RSVD_29_31                   BITS(29,31)

 /* ===== USB EP5_FIFO_ENTRY Register definition ===== */
#define USB_EP5_FIFO_ENTRY_EP_FIFO_ENTRY_MASK           BITS(0,31)                                   /*!< USB EP5 FIFO ENTRY: EP_FIFO_ENTRY Bit Mask */
#define USB_EP5_FIFO_ENTRY_EP_FIFO_ENTRY_OFS            0U                                          /*!< USB EP5 FIFO ENTRY: EP_FIFO_ENTRY Bit Offset */
#define USB_EP5_FIFO_ENTRY_EP_FIFO_ENTRY(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< USB EP5 FIFO ENTRY: EP_FIFO_ENTRY Bit Value */

 /* ===== USB EP5_FIFO_SIZE_ADDR Register definition ===== */
#define USB_EP5_FIFO_SIZE_ADDR_FIFO_SIZE_MASK               BITS(0,3)                                   /*!< USB EP5 FIFO SIZE ADDR: FIFO_SIZE Bit Mask */
#define USB_EP5_FIFO_SIZE_ADDR_FIFO_SIZE_OFS                0U                                          /*!< USB EP5 FIFO SIZE ADDR: FIFO_SIZE Bit Offset */
#define USB_EP5_FIFO_SIZE_ADDR_FIFO_SIZE(regval)            (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< USB EP5 FIFO SIZE ADDR: FIFO_SIZE Bit Value */
#define USB_EP5_FIFO_SIZE_ADDR_FIFO_START_ADDR_MASK         BITS(4,14)                                   /*!< USB EP5 FIFO SIZE ADDR: FIFO_START_ADDR Bit Mask */
#define USB_EP5_FIFO_SIZE_ADDR_FIFO_START_ADDR_OFS          4U                                          /*!< USB EP5 FIFO SIZE ADDR: FIFO_START_ADDR Bit Offset */
#define USB_EP5_FIFO_SIZE_ADDR_FIFO_START_ADDR(regval)      (BITS(4,14) & ((uint32_t)(regval) << 4))        /*!< USB EP5 FIFO SIZE ADDR: FIFO_START_ADDR Bit Value */
#define USB_EP5_FIFO_SIZE_ADDR_RSVD_15_30                   BITS(15,30)
#define USB_EP5_FIFO_SIZE_ADDR_FLUSH_FIFO                   BIT(31)                                      /*!< Flush FIFO for EP. It would be cleared automatically after CPU set it. */
#define USB_EP5_FIFO_SIZE_ADDR_FLUSH_FIFO_OFS               31U                                          /*!< USB EP5 FIFO SIZE ADDR: FLUSH_FIFO Bit Offset */
#define USB_EP5_FIFO_SIZE_ADDR_FLUSH_FIFO_VAL(regval)           (BIT(31) & ((uint32_t)(regval) << 31))        /*!< USB EP5 FIFO SIZE ADDR: FLUSH_FIFO Bit Value */

 /* ===== USB EP5_COM_CFG Register definition ===== */
#define USB_EP5_COM_CFG_CLR_ERR_CNT_RCV_NAK          BIT(0)                                      /*!< Clear error count after receive NAK when in HUB split transaction. */
#define USB_EP5_COM_CFG_CLR_ERR_CNT_RCV_NAK_OFS      0U                                          /*!< USB EP5 COM CFG: CLR_ERR_CNT_RCV_NAK Bit Offset */
#define USB_EP5_COM_CFG_CLR_ERR_CNT_RCV_NAK_VAL(regval)  (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP5 COM CFG: CLR_ERR_CNT_RCV_NAK Bit Value */
#define USB_EP5_COM_CFG_SEND_STALL                   BIT(1)                                      /*!< Only valid when act as a peripheral. CPU set this bit to send a STALL handshake to host. After STALL handshake has been sent, this bit would be cleared. */
#define USB_EP5_COM_CFG_SEND_STALL_OFS               1U                                          /*!< USB EP5 COM CFG: SEND_STALL Bit Offset */
#define USB_EP5_COM_CFG_SEND_STALL_VAL(regval)           (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP5 COM CFG: SEND_STALL Bit Value */
#define USB_EP5_COM_CFG_RSVD_2_2                     BIT(2)                                      /*!< Reserved */
#define USB_EP5_COM_CFG_DIS_PING                     BIT(3)                                      /*!< Only valid when act as a host. CPU set this bit to instruct controller not issue PING tokens in the transaction. */
#define USB_EP5_COM_CFG_DIS_PING_OFS                 3U                                          /*!< USB EP5 COM CFG: DIS_PING Bit Offset */
#define USB_EP5_COM_CFG_DIS_PING_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP5 COM CFG: DIS_PING Bit Value */
#define USB_EP5_COM_CFG_REQ_IN                       BIT(4)                                      /*!< Only valid when act as a host. CPU set this bit to request IN transaction. It is cleared when RxPktRdy is set. */
#define USB_EP5_COM_CFG_REQ_IN_OFS                   4U                                          /*!< USB EP5 COM CFG: REQ_IN Bit Offset */
#define USB_EP5_COM_CFG_REQ_IN_VAL(regval)               (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP5 COM CFG: REQ_IN Bit Value */
#define USB_EP5_COM_CFG_RSVD_5_5                     BIT(5)                                      /*!< Reserved */
#define USB_EP5_COM_CFG_TARGET_SPEED_MASK            BITS(6,7)                                   /*!< USB EP5 COM CFG: TARGET_SPEED Bit Mask */
#define USB_EP5_COM_CFG_TARGET_SPEED_OFS             6U                                          /*!< USB EP5 COM CFG: TARGET_SPEED Bit Offset */
#define USB_EP5_COM_CFG_TARGET_SPEED(regval)         (BITS(6,7) & ((uint32_t)(regval) << 6))        /*!< USB EP5 COM CFG: TARGET_SPEED Bit Value */
#define USB_EP5_COM_CFG_TARGET_SPEED_UNUSED               USB_EP5_COM_CFG_TARGET_SPEED(0)                                           /*!< UNUSED */
#define USB_EP5_COM_CFG_TARGET_SPEED_HIGH_SPEED             USB_EP5_COM_CFG_TARGET_SPEED(1)                                           /*!< HIGH_SPEED */
#define USB_EP5_COM_CFG_TARGET_SPEED_FULL_SPEED             USB_EP5_COM_CFG_TARGET_SPEED(2)                                           /*!< FULL_SPEED */
#define USB_EP5_COM_CFG_TARGET_SPEED_LOW_SPEED             USB_EP5_COM_CFG_TARGET_SPEED(3)                                           /*!< LOW_SPEED */

/**
  * \brief Check the USB ep5_com_cfg target_speed bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid target_speed bits.
  * \retval 1 This is a valid target_speed bits.
  */
#define IS_USB_EP5_COM_CFG_TARGET_SPEED(regval)           (\
                                     ((regval) == USB_EP5_COM_CFG_TARGET_SPEED_UNUSED              ) || \
                                     ((regval) == USB_EP5_COM_CFG_TARGET_SPEED_HIGH_SPEED          ) || \
                                     ((regval) == USB_EP5_COM_CFG_TARGET_SPEED_FULL_SPEED          ) || \
                                     ((regval) == USB_EP5_COM_CFG_TARGET_SPEED_LOW_SPEED           )  \
                                                 )

#define USB_EP5_COM_CFG_NAK_LIMIT_MASK               BITS(8,12)                                   /*!< USB EP5 COM CFG: NAK_LIMIT Bit Mask */
#define USB_EP5_COM_CFG_NAK_LIMIT_OFS                8U                                          /*!< USB EP5 COM CFG: NAK_LIMIT Bit Offset */
#define USB_EP5_COM_CFG_NAK_LIMIT(regval)            (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< USB EP5 COM CFG: NAK_LIMIT Bit Value */
#define USB_EP5_COM_CFG_RSVD_13_29                   BITS(13,29)
#define USB_EP5_COM_CFG_RX_PKT_RDY                   BIT(30)                                      /*!< Controller set this bit after a packet has been received. CPU clear it after read the packet. */
#define USB_EP5_COM_CFG_RX_PKT_RDY_OFS               30U                                          /*!< USB EP5 COM CFG: RX_PKT_RDY Bit Offset */
#define USB_EP5_COM_CFG_RX_PKT_RDY_VAL(regval)           (BIT(30) & ((uint32_t)(regval) << 30))        /*!< USB EP5 COM CFG: RX_PKT_RDY Bit Value */
#define USB_EP5_COM_CFG_TX_PKT_RDY                   BIT(31)                                      /*!< CPU set this bit after loading packet into the FIFO. It would be cleared by controller after packet has been sent. */
#define USB_EP5_COM_CFG_TX_PKT_RDY_OFS               31U                                          /*!< USB EP5 COM CFG: TX_PKT_RDY Bit Offset */
#define USB_EP5_COM_CFG_TX_PKT_RDY_VAL(regval)           (BIT(31) & ((uint32_t)(regval) << 31))        /*!< USB EP5 COM CFG: TX_PKT_RDY Bit Value */

 /* ===== USB EP5_HUB_CFG Register definition ===== */
#define USB_EP5_HUB_CFG_TARGET_FUNC_ADDR_MASK        BITS(0,6)                                   /*!< USB EP5 HUB CFG: TARGET_FUNC_ADDR Bit Mask */
#define USB_EP5_HUB_CFG_TARGET_FUNC_ADDR_OFS         0U                                          /*!< USB EP5 HUB CFG: TARGET_FUNC_ADDR Bit Offset */
#define USB_EP5_HUB_CFG_TARGET_FUNC_ADDR(regval)     (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< USB EP5 HUB CFG: TARGET_FUNC_ADDR Bit Value */
#define USB_EP5_HUB_CFG_RSVD_7_7                     BIT(7)                                      /*!< Reserved */
#define USB_EP5_HUB_CFG_HUB_PORT_MASK                BITS(8,14)                                   /*!< USB EP5 HUB CFG: HUB_PORT Bit Mask */
#define USB_EP5_HUB_CFG_HUB_PORT_OFS                 8U                                          /*!< USB EP5 HUB CFG: HUB_PORT Bit Offset */
#define USB_EP5_HUB_CFG_HUB_PORT(regval)             (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< USB EP5 HUB CFG: HUB_PORT Bit Value */
#define USB_EP5_HUB_CFG_RSVD_15_15                   BIT(15)                                      /*!< Reserved */
#define USB_EP5_HUB_CFG_HUB_ADDR_MASK                BITS(16,22)                                   /*!< USB EP5 HUB CFG: HUB_ADDR Bit Mask */
#define USB_EP5_HUB_CFG_HUB_ADDR_OFS                 16U                                          /*!< USB EP5 HUB CFG: HUB_ADDR Bit Offset */
#define USB_EP5_HUB_CFG_HUB_ADDR(regval)             (BITS(16,22) & ((uint32_t)(regval) << 16))        /*!< USB EP5 HUB CFG: HUB_ADDR Bit Value */
#define USB_EP5_HUB_CFG_MULTI_TRANS                  BIT(23)                                      /*!< Support multiple transaction. */
#define USB_EP5_HUB_CFG_MULTI_TRANS_OFS              23U                                          /*!< USB EP5 HUB CFG: MULTI_TRANS Bit Offset */
#define USB_EP5_HUB_CFG_MULTI_TRANS_VAL(regval)          (BIT(23) & ((uint32_t)(regval) << 23))        /*!< USB EP5 HUB CFG: MULTI_TRANS Bit Value */
#define USB_EP5_HUB_CFG_RSVD_24_31                   BITS(24,31)

 /* ===== USB EP5_CFG Register definition ===== */
#define USB_EP5_CFG_RSVD_0_0                     BIT(0)                                      /*!< Reserved */
#define USB_EP5_CFG_DIS_NYET                     BIT(1)                                      /*!< Only valid when act as peripheral and in RX direction. Disable send NYET handshake to host. Only valid in full-speed or low-speed mode, or Interrupt endpoints in high-speed mode. */
#define USB_EP5_CFG_DIS_NYET_OFS                 1U                                          /*!< USB EP5 CFG: DIS_NYET Bit Offset */
#define USB_EP5_CFG_DIS_NYET_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP5 CFG: DIS_NYET Bit Value */
#define USB_EP5_CFG_TRANS_AT_Y7                  BIT(2)                                      /*!< Only valid when act as host and in TX direction when perform hub split periodical transaction. Begin the hub split Isochronous or Interrupt transaction at the 7th micro frame. */
#define USB_EP5_CFG_TRANS_AT_Y7_OFS              2U                                          /*!< USB EP5 CFG: TRANS_AT_Y7 Bit Offset */
#define USB_EP5_CFG_TRANS_AT_Y7_VAL(regval)          (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB EP5 CFG: TRANS_AT_Y7 Bit Value */
#define USB_EP5_CFG_CARETTNUM                    BIT(3)                                      /*!< Only valid when act as host and in TX direction when perform hub split periodical transaction. In each micro frame, only add a new EP for transaction with the same TTNum. */
#define USB_EP5_CFG_CARETTNUM_OFS                3U                                          /*!< USB EP5 CFG: CARETTNUM Bit Offset */
#define USB_EP5_CFG_CARETTNUM_VAL(regval)            (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP5 CFG: CARETTNUM Bit Value */
#define USB_EP5_CFG_SEND_GET_ALLPKTS             BIT(4)                                      /*!< Send all packets in the EP FIFO after TxPktRdy has been set when act as TX. Or get packets with the number of TXRX_MAX_NUM and then set RxPktRdy interrupt when act as RX.  Only valid in Isochronous or Interrupt transaction. */
#define USB_EP5_CFG_SEND_GET_ALLPKTS_OFS         4U                                          /*!< USB EP5 CFG: SEND_GET_ALLPKTS Bit Offset */
#define USB_EP5_CFG_SEND_GET_ALLPKTS_VAL(regval)     (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP5 CFG: SEND_GET_ALLPKTS Bit Value */
#define USB_EP5_CFG_RSVD_5_7                     BITS(5,7)
#define USB_EP5_CFG_AUTO_REQ                     BIT(8)                                      /*!< Only valid when act as host and in RX direction. If the CPU sets this bit, the ReqIn bit will be automatically set when the RxPktRdy bit is cleared. Note: This bit is automatically cleared when a short packet is received */
#define USB_EP5_CFG_AUTO_REQ_OFS                 8U                                          /*!< USB EP5 CFG: AUTO_REQ Bit Offset */
#define USB_EP5_CFG_AUTO_REQ_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< USB EP5 CFG: AUTO_REQ Bit Value */
#define USB_EP5_CFG_RSVD_9_18                    BITS(9,18)
#define USB_EP5_CFG_AUTO_CLEAR                   BIT(19)                                      /*!< Only valid when work in RX direction and Bulk mode If CPU sets this bit, RxPktRdy would be automatically cleared when data of the maximum packet size is unloaded from the Rx FIFO. If a packet of less than the maximum packet size is unloaded, then RxPktRdy need to be cleared manually. Note: Should not be set for either high-bandwidth Isochronous or Interrupt endpoints. */
#define USB_EP5_CFG_AUTO_CLEAR_OFS               19U                                          /*!< USB EP5 CFG: AUTO_CLEAR Bit Offset */
#define USB_EP5_CFG_AUTO_CLEAR_VAL(regval)           (BIT(19) & ((uint32_t)(regval) << 19))        /*!< USB EP5 CFG: AUTO_CLEAR Bit Value */
#define USB_EP5_CFG_RX_FIFO_FULL                 BIT(20)                                      /*!< Only valid when work in RX direction. Controller set this bit when RX FIFO not available to receive one packet. */
#define USB_EP5_CFG_TX_FIFO_FULL                 BIT(21)                                      /*!< Only valid when work in TX direction. Controller set this bit when TX FIFO not available to receive one packet. */
#define USB_EP5_CFG_RSVD_22_23                   BITS(22,23)
#define USB_EP5_CFG_FORCE_DATA_TOG               BIT(24)                                      /*!< Only valid when work in TX direction. CPU set this bit to force endpoint data toggle to switch, regardless whether ACK received or not. This bit would be set usually in Isochronous mode. */
#define USB_EP5_CFG_FORCE_DATA_TOG_OFS           24U                                          /*!< USB EP5 CFG: FORCE_DATA_TOG Bit Offset */
#define USB_EP5_CFG_FORCE_DATA_TOG_VAL(regval)       (BIT(24) & ((uint32_t)(regval) << 24))        /*!< USB EP5 CFG: FORCE_DATA_TOG Bit Value */
#define USB_EP5_CFG_ONE_PKT_AVAIL                BIT(25)                                      /*!< Only valid when act as peripheral. At least one maximum sized packet in TX FIFO. */
#define USB_EP5_CFG_AUTO_SET                     BIT(26)                                      /*!< Only valid when work in TX direction. If CPU sets this bit, TxPktRdy would be automatically set when data of the maximum packet size is loaded into the TX FIFO. If a packet of less than the maximum packet size is loaded, then TxPktRdy need to be set manually. Note: Should not be set for either high-bandwidth Isochronous or Interrupt endpoints. */
#define USB_EP5_CFG_AUTO_SET_OFS                 26U                                          /*!< USB EP5 CFG: AUTO_SET Bit Offset */
#define USB_EP5_CFG_AUTO_SET_VAL(regval)             (BIT(26) & ((uint32_t)(regval) << 26))        /*!< USB EP5 CFG: AUTO_SET Bit Value */
#define USB_EP5_CFG_ISO_MODE                     BIT(27)                                      /*!< Only valid when act as peripheral. CPU set this endpoint in Isochronous Mode. */
#define USB_EP5_CFG_ISO_MODE_OFS                 27U                                          /*!< USB EP5 CFG: ISO_MODE Bit Offset */
#define USB_EP5_CFG_ISO_MODE_VAL(regval)             (BIT(27) & ((uint32_t)(regval) << 27))        /*!< USB EP5 CFG: ISO_MODE Bit Value */
#define USB_EP5_CFG_CLR_DATA_TOG                 BIT(28)                                      /*!< CPU set this bit to reset endpoint data toggle to 0. Controller would clear it after reset data toggle. */
#define USB_EP5_CFG_CLR_DATA_TOG_OFS             28U                                          /*!< USB EP5 CFG: CLR_DATA_TOG Bit Offset */
#define USB_EP5_CFG_CLR_DATA_TOG_VAL(regval)         (BIT(28) & ((uint32_t)(regval) << 28))        /*!< USB EP5 CFG: CLR_DATA_TOG Bit Value */
#define USB_EP5_CFG_RSVD_29_30                   BITS(29,30)
#define USB_EP5_CFG_ACT_RX                       BIT(31)                                      /*!< Direction of this endpoint: - 1'b0: TX - 1'b1: RX */
#define USB_EP5_CFG_ACT_RX_OFS                   31U                                          /*!< USB EP5 CFG: ACT_RX Bit Offset */
#define USB_EP5_CFG_ACT_RX_VAL(regval)               (BIT(31) & ((uint32_t)(regval) << 31))        /*!< USB EP5 CFG: ACT_RX Bit Value */
#define USB_EP5_CFG_ACT_RX_TX                         0x0UL                                             /*!< TX */
#define USB_EP5_CFG_ACT_RX_RX                         BIT(31)                                                  /*!< RX */

/**
  * \brief Check the USB ep5_cfg act_rx bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid act_rx bit.
  * \retval 1 This is a valid act_rx bit.
  */
#define IS_USB_EP5_CFG_ACT_RX(regval)                 (\
                                           ((regval) == USB_EP5_CFG_ACT_RX_TX                  ) || \
                                           ((regval) == USB_EP5_CFG_ACT_RX_RX                  )  \
                                                 )

 /* ===== USB EP5_REQ_PKT_CNT Register definition ===== */
#define USB_EP5_REQ_PKT_CNT_REQ_PKT_COUNT_MASK           BITS(0,15)                                   /*!< USB EP5 REQ PKT CNT: REQ_PKT_COUNT Bit Mask */
#define USB_EP5_REQ_PKT_CNT_REQ_PKT_COUNT_OFS            0U                                          /*!< USB EP5 REQ PKT CNT: REQ_PKT_COUNT Bit Offset */
#define USB_EP5_REQ_PKT_CNT_REQ_PKT_COUNT(regval)        (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< USB EP5 REQ PKT CNT: REQ_PKT_COUNT Bit Value */
#define USB_EP5_REQ_PKT_CNT_RSVD_16_31                   BITS(16,31)

 /* ===== USB EP5_EPX_TRAN Register definition ===== */
#define USB_EP5_EPX_TRAN_TXRX_MAX_PLD_MASK            BITS(0,10)                                   /*!< USB EP5 EPX TRAN: TXRX_MAX_PLD Bit Mask */
#define USB_EP5_EPX_TRAN_TXRX_MAX_PLD_OFS             0U                                          /*!< USB EP5 EPX TRAN: TXRX_MAX_PLD Bit Offset */
#define USB_EP5_EPX_TRAN_TXRX_MAX_PLD(regval)         (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< USB EP5 EPX TRAN: TXRX_MAX_PLD Bit Value */
#define USB_EP5_EPX_TRAN_RSVD_11_11                   BIT(11)                                      /*!< Reserved */
#define USB_EP5_EPX_TRAN_TXRX_MAX_NUM_MASK            BITS(12,13)                                   /*!< USB EP5 EPX TRAN: TXRX_MAX_NUM Bit Mask */
#define USB_EP5_EPX_TRAN_TXRX_MAX_NUM_OFS             12U                                          /*!< USB EP5 EPX TRAN: TXRX_MAX_NUM Bit Offset */
#define USB_EP5_EPX_TRAN_TXRX_MAX_NUM(regval)         (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< USB EP5 EPX TRAN: TXRX_MAX_NUM Bit Value */
#define USB_EP5_EPX_TRAN_RSVD_14_15                   BITS(14,15)
#define USB_EP5_EPX_TRAN_TXRX_PRTCL_MASK              BITS(16,17)                                   /*!< USB EP5 EPX TRAN: TXRX_PRTCL Bit Mask */
#define USB_EP5_EPX_TRAN_TXRX_PRTCL_OFS               16U                                          /*!< USB EP5 EPX TRAN: TXRX_PRTCL Bit Offset */
#define USB_EP5_EPX_TRAN_TXRX_PRTCL(regval)           (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< USB EP5 EPX TRAN: TXRX_PRTCL Bit Value */
#define USB_EP5_EPX_TRAN_TXRX_PRTCL_UNUSED                 USB_EP5_EPX_TRAN_TXRX_PRTCL(0)                                          /*!< UNUSED */
#define USB_EP5_EPX_TRAN_TXRX_PRTCL_ISOCHRONOUS             USB_EP5_EPX_TRAN_TXRX_PRTCL(1)                                          /*!< ISOCHRONOUS */
#define USB_EP5_EPX_TRAN_TXRX_PRTCL_BULK                   USB_EP5_EPX_TRAN_TXRX_PRTCL(2)                                          /*!< BULK */
#define USB_EP5_EPX_TRAN_TXRX_PRTCL_INTERRUPT              USB_EP5_EPX_TRAN_TXRX_PRTCL(3)                                          /*!< INTERRUPT */

/**
  * \brief Check the USB ep5_epx_tran txrx_prtcl bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid txrx_prtcl bits.
  * \retval 1 This is a valid txrx_prtcl bits.
  */
#define IS_USB_EP5_EPX_TRAN_TXRX_PRTCL(regval)             (\
                                       ((regval) == USB_EP5_EPX_TRAN_TXRX_PRTCL_UNUSED              ) || \
                                       ((regval) == USB_EP5_EPX_TRAN_TXRX_PRTCL_ISOCHRONOUS         ) || \
                                       ((regval) == USB_EP5_EPX_TRAN_TXRX_PRTCL_BULK                ) || \
                                       ((regval) == USB_EP5_EPX_TRAN_TXRX_PRTCL_INTERRUPT           )  \
                                                 )

#define USB_EP5_EPX_TRAN_RSVD_18_19                   BITS(18,19)
#define USB_EP5_EPX_TRAN_TXRX_EP_MASK                 BITS(20,23)                                   /*!< USB EP5 EPX TRAN: TXRX_EP Bit Mask */
#define USB_EP5_EPX_TRAN_TXRX_EP_OFS                  20U                                          /*!< USB EP5 EPX TRAN: TXRX_EP Bit Offset */
#define USB_EP5_EPX_TRAN_TXRX_EP(regval)              (BITS(20,23) & ((uint32_t)(regval) << 20))        /*!< USB EP5 EPX TRAN: TXRX_EP Bit Value */
#define USB_EP5_EPX_TRAN_TXRX_INTVAL_MASK             BITS(24,31)                                   /*!< USB EP5 EPX TRAN: TXRX_INTVAL Bit Mask */
#define USB_EP5_EPX_TRAN_TXRX_INTVAL_OFS              24U                                          /*!< USB EP5 EPX TRAN: TXRX_INTVAL Bit Offset */
#define USB_EP5_EPX_TRAN_TXRX_INTVAL(regval)          (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< USB EP5 EPX TRAN: TXRX_INTVAL Bit Value */

 /* ===== USB EP5_RX_BYTES Register definition ===== */
#define USB_EP5_RX_BYTES_RX_BYTES                     BITS(0,14)
#define USB_EP5_RX_BYTES_RSVD_15_31                   BITS(15,31)

 /* ===== USB EP5_TX_BYTES Register definition ===== */
#define USB_EP5_TX_BYTES_TX_BYTES                     BITS(0,14)
#define USB_EP5_TX_BYTES_RSVD_15_31                   BITS(15,31)

 /* ===== USB EP5_DETAIL_INT_ST Register definition ===== */
#define USB_EP5_DETAIL_INT_ST_SENT_STALL                   BIT(0)                                      /*!< Only valid when act as a peripheral. Controller has sent STALL handshake to host. This bit would be cleared after CPU read it. */
#define USB_EP5_DETAIL_INT_ST_SENT_STALL_OFS               0U                                          /*!< USB EP5 DETAIL INT ST: SENT_STALL Bit Offset */
#define USB_EP5_DETAIL_INT_ST_SENT_STALL_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP5 DETAIL INT ST: SENT_STALL Bit Value */
#define USB_EP5_DETAIL_INT_ST_RCV_STALL                    BIT(1)                                      /*!< Only valid when act as a host. Controller has received STALL handshake. This bit would be cleared after CPU clear it. */
#define USB_EP5_DETAIL_INT_ST_RCV_STALL_OFS                1U                                          /*!< USB EP5 DETAIL INT ST: RCV_STALL Bit Offset */
#define USB_EP5_DETAIL_INT_ST_RCV_STALL_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP5 DETAIL INT ST: RCV_STALL Bit Value */
#define USB_EP5_DETAIL_INT_ST_NO_RSP_ERR                   BIT(2)                                      /*!< Only valid when act as a host. This bit will be set when three attempts have been made to perform a transaction with no response from the peripheral. It would be cleared automatically after CPU read it. */
#define USB_EP5_DETAIL_INT_ST_NO_RSP_ERR_OFS               2U                                          /*!< USB EP5 DETAIL INT ST: NO_RSP_ERR Bit Offset */
#define USB_EP5_DETAIL_INT_ST_NO_RSP_ERR_VAL(regval)           (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB EP5 DETAIL INT ST: NO_RSP_ERR Bit Value */
#define USB_EP5_DETAIL_INT_ST_NAK_TIMEOUT                  BIT(3)                                      /*!< Only valid when act as a host. Controller set this bit when receive NAK for longer than the time configured in NAKLimit. It would be cleared automatically after CPU read it. */
#define USB_EP5_DETAIL_INT_ST_NAK_TIMEOUT_OFS              3U                                          /*!< USB EP5 DETAIL INT ST: NAK_TIMEOUT Bit Offset */
#define USB_EP5_DETAIL_INT_ST_NAK_TIMEOUT_VAL(regval)          (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP5 DETAIL INT ST: NAK_TIMEOUT Bit Value */
#define USB_EP5_DETAIL_INT_ST_INT_RCV_NAK                  BIT(4)                                      /*!< Only valid when act as a host in interrupt mode. Receive NAK from peripheral. Not issue further transactions for that endpoint until the next microframe. */
#define USB_EP5_DETAIL_INT_ST_INT_RCV_NAK_OFS              4U                                          /*!< USB EP5 DETAIL INT ST: INT_RCV_NAK Bit Offset */
#define USB_EP5_DETAIL_INT_ST_INT_RCV_NAK_VAL(regval)          (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP5 DETAIL INT ST: INT_RCV_NAK Bit Value */
#define USB_EP5_DETAIL_INT_ST_SPLIT_EP_HALTED              BIT(5)                                      /*!< Only valid when act as a host in split transaction.  Peripheral endpoint halted. */
#define USB_EP5_DETAIL_INT_ST_SPLIT_EP_HALTED_OFS          5U                                          /*!< USB EP5 DETAIL INT ST: SPLIT_EP_HALTED Bit Offset */
#define USB_EP5_DETAIL_INT_ST_SPLIT_EP_HALTED_VAL(regval)      (BIT(5) & ((uint32_t)(regval) << 5))        /*!< USB EP5 DETAIL INT ST: SPLIT_EP_HALTED Bit Value */
#define USB_EP5_DETAIL_INT_ST_RSVD_6_12                    BITS(6,12)
#define USB_EP5_DETAIL_INT_ST_ISO_OVERLEN_ERR              BIT(13)                                      /*!< Only valid when in RX direction. Controller set this bit when received packet length is more than configured TxRxMaxPayload. */
#define USB_EP5_DETAIL_INT_ST_ISO_OVERLEN_ERR_OFS          13U                                          /*!< USB EP5 DETAIL INT ST: ISO_OVERLEN_ERR Bit Offset */
#define USB_EP5_DETAIL_INT_ST_ISO_OVERLEN_ERR_VAL(regval)      (BIT(13) & ((uint32_t)(regval) << 13))        /*!< USB EP5 DETAIL INT ST: ISO_OVERLEN_ERR Bit Value */
#define USB_EP5_DETAIL_INT_ST_ISO_TIMEOUT                  BIT(14)                                      /*!< Only valid when in RX direction. Controller set this bit when waiting data timeout. */
#define USB_EP5_DETAIL_INT_ST_ISO_TIMEOUT_OFS              14U                                          /*!< USB EP5 DETAIL INT ST: ISO_TIMEOUT Bit Offset */
#define USB_EP5_DETAIL_INT_ST_ISO_TIMEOUT_VAL(regval)          (BIT(14) & ((uint32_t)(regval) << 14))        /*!< USB EP5 DETAIL INT ST: ISO_TIMEOUT Bit Value */
#define USB_EP5_DETAIL_INT_ST_ISO_LEN_ERR                  BIT(15)                                      /*!< Only valid when in RX direction. Controller set this bit when receive short packet. */
#define USB_EP5_DETAIL_INT_ST_ISO_LEN_ERR_OFS              15U                                          /*!< USB EP5 DETAIL INT ST: ISO_LEN_ERR Bit Offset */
#define USB_EP5_DETAIL_INT_ST_ISO_LEN_ERR_VAL(regval)          (BIT(15) & ((uint32_t)(regval) << 15))        /*!< USB EP5 DETAIL INT ST: ISO_LEN_ERR Bit Value */
#define USB_EP5_DETAIL_INT_ST_ISO_OVRFLOW                  BIT(16)                                      /*!< Only valid when act as peripheral and in RX direction. Controller set this bit when RX FIFO cannot receive a OUT packet. CPU could write zero to clear it. */
#define USB_EP5_DETAIL_INT_ST_ISO_OVRFLOW_OFS              16U                                          /*!< USB EP5 DETAIL INT ST: ISO_OVRFLOW Bit Offset */
#define USB_EP5_DETAIL_INT_ST_ISO_OVRFLOW_VAL(regval)          (BIT(16) & ((uint32_t)(regval) << 16))        /*!< USB EP5 DETAIL INT ST: ISO_OVRFLOW Bit Value */
#define USB_EP5_DETAIL_INT_ST_ISO_PID_ERR                  BIT(17)                                      /*!< Only valid when work in RX direction and ISO mode. Controller set this bit to indicate PID Error received. CPU could write zero to clear it. */
#define USB_EP5_DETAIL_INT_ST_ISO_PID_ERR_OFS              17U                                          /*!< USB EP5 DETAIL INT ST: ISO_PID_ERR Bit Offset */
#define USB_EP5_DETAIL_INT_ST_ISO_PID_ERR_VAL(regval)          (BIT(17) & ((uint32_t)(regval) << 17))        /*!< USB EP5 DETAIL INT ST: ISO_PID_ERR Bit Value */
#define USB_EP5_DETAIL_INT_ST_ISO_DATA_ERR                 BIT(18)                                      /*!< Only valid when work in RX direction and ISO mode. Controller set this bit when packet has a CRC error or bit-stuff error. CPU could write zero to clear it. */
#define USB_EP5_DETAIL_INT_ST_ISO_DATA_ERR_OFS             18U                                          /*!< USB EP5 DETAIL INT ST: ISO_DATA_ERR Bit Offset */
#define USB_EP5_DETAIL_INT_ST_ISO_DATA_ERR_VAL(regval)         (BIT(18) & ((uint32_t)(regval) << 18))        /*!< USB EP5 DETAIL INT ST: ISO_DATA_ERR Bit Value */
#define USB_EP5_DETAIL_INT_ST_ISO_INSUFF_RX                BIT(19)                                      /*!< Only valid when work in RX direction and ISO mode. Controller set this bit to indicate insufficient OUT token received from host. CPU could write zero to clear it. */
#define USB_EP5_DETAIL_INT_ST_ISO_INSUFF_RX_OFS            19U                                          /*!< USB EP5 DETAIL INT ST: ISO_INSUFF_RX Bit Offset */
#define USB_EP5_DETAIL_INT_ST_ISO_INSUFF_RX_VAL(regval)        (BIT(19) & ((uint32_t)(regval) << 19))        /*!< USB EP5 DETAIL INT ST: ISO_INSUFF_RX Bit Value */
#define USB_EP5_DETAIL_INT_ST_SET_RX_PKTRDY                BIT(20)                                      /*!< Controller set this bit after a packet has been received. CPU clear it after read the packet. */
#define USB_EP5_DETAIL_INT_ST_SET_RX_PKTRDY_OFS            20U                                          /*!< USB EP5 DETAIL INT ST: SET_RX_PKTRDY Bit Offset */
#define USB_EP5_DETAIL_INT_ST_SET_RX_PKTRDY_VAL(regval)        (BIT(20) & ((uint32_t)(regval) << 20))        /*!< USB EP5 DETAIL INT ST: SET_RX_PKTRDY Bit Value */
#define USB_EP5_DETAIL_INT_ST_RXFIFO_UNDERFLOW             BIT(21)                                      /*!< RX FIFO is underflow. */
#define USB_EP5_DETAIL_INT_ST_RXFIFO_UNDERFLOW_OFS         21U                                          /*!< USB EP5 DETAIL INT ST: RXFIFO_UNDERFLOW Bit Offset */
#define USB_EP5_DETAIL_INT_ST_RXFIFO_UNDERFLOW_VAL(regval)     (BIT(21) & ((uint32_t)(regval) << 21))        /*!< USB EP5 DETAIL INT ST: RXFIFO_UNDERFLOW Bit Value */
#define USB_EP5_DETAIL_INT_ST_RSVD_22_22                   BIT(22)                                      /*!< Reserved */
#define USB_EP5_DETAIL_INT_ST_ISO_LESS_DATA                BIT(23)                                      /*!< Only valid when act as peripheral and in TX direction. Controller set this bit to indicate TX data in FIFO is less than TxRxMaxNum in Isochronous Mode. */
#define USB_EP5_DETAIL_INT_ST_ISO_LESS_DATA_OFS            23U                                          /*!< USB EP5 DETAIL INT ST: ISO_LESS_DATA Bit Offset */
#define USB_EP5_DETAIL_INT_ST_ISO_LESS_DATA_VAL(regval)        (BIT(23) & ((uint32_t)(regval) << 23))        /*!< USB EP5 DETAIL INT ST: ISO_LESS_DATA Bit Value */
#define USB_EP5_DETAIL_INT_ST_ISO_INSUFF_TX                BIT(24)                                      /*!< Only valid when act as peripheral and in TX direction. Controller set this bit to indicate insufficient IN token received from host in Isochronous Mode. CPU could write zero to clear it. */
#define USB_EP5_DETAIL_INT_ST_ISO_INSUFF_TX_OFS            24U                                          /*!< USB EP5 DETAIL INT ST: ISO_INSUFF_TX Bit Offset */
#define USB_EP5_DETAIL_INT_ST_ISO_INSUFF_TX_VAL(regval)        (BIT(24) & ((uint32_t)(regval) << 24))        /*!< USB EP5 DETAIL INT ST: ISO_INSUFF_TX Bit Value */
#define USB_EP5_DETAIL_INT_ST_INCOMP_TX                    BIT(25)                                      /*!< Only valid when act as host and in TX direction. Controller set this bit to indicate no response received from peripheral when transmit in interrupt mode. CPU could write zero to clear it. */
#define USB_EP5_DETAIL_INT_ST_INCOMP_TX_OFS                25U                                          /*!< USB EP5 DETAIL INT ST: INCOMP_TX Bit Offset */
#define USB_EP5_DETAIL_INT_ST_INCOMP_TX_VAL(regval)            (BIT(25) & ((uint32_t)(regval) << 25))        /*!< USB EP5 DETAIL INT ST: INCOMP_TX Bit Value */
#define USB_EP5_DETAIL_INT_ST_DATA_NOT_RDY                 BIT(26)                                      /*!< Only valid when act as peripheral and in TX direction. Controller set this bit if a IN token received but TxPktRdy not set. CPU could write zero to clear it. */
#define USB_EP5_DETAIL_INT_ST_DATA_NOT_RDY_OFS             26U                                          /*!< USB EP5 DETAIL INT ST: DATA_NOT_RDY Bit Offset */
#define USB_EP5_DETAIL_INT_ST_DATA_NOT_RDY_VAL(regval)         (BIT(26) & ((uint32_t)(regval) << 26))        /*!< USB EP5 DETAIL INT ST: DATA_NOT_RDY Bit Value */
#define USB_EP5_DETAIL_INT_ST_TXFIFO_OVRFLOW               BIT(27)                                      /*!< TX FIFO is overflow because CPU write more data than the FIFO could get. */
#define USB_EP5_DETAIL_INT_ST_TXFIFO_OVRFLOW_OFS           27U                                          /*!< USB EP5 DETAIL INT ST: TXFIFO_OVRFLOW Bit Offset */
#define USB_EP5_DETAIL_INT_ST_TXFIFO_OVRFLOW_VAL(regval)       (BIT(27) & ((uint32_t)(regval) << 27))        /*!< USB EP5 DETAIL INT ST: TXFIFO_OVRFLOW Bit Value */
#define USB_EP5_DETAIL_INT_ST_CLR_TX_PKTRDY                BIT(28)                                      /*!< Controller would set it after unload all packets from FIFO. */
#define USB_EP5_DETAIL_INT_ST_CLR_TX_PKTRDY_OFS            28U                                          /*!< USB EP5 DETAIL INT ST: CLR_TX_PKTRDY Bit Offset */
#define USB_EP5_DETAIL_INT_ST_CLR_TX_PKTRDY_VAL(regval)        (BIT(28) & ((uint32_t)(regval) << 28))        /*!< USB EP5 DETAIL INT ST: CLR_TX_PKTRDY Bit Value */
#define USB_EP5_DETAIL_INT_ST_RSVC_29_31                   BITS(29,31)

 /* ===== USB EP5_DETAIL_INT_EN Register definition ===== */
#define USB_EP5_DETAIL_INT_EN_SENT_STALL                   BIT(0)                                      /*!< Stall token has been sent interrupt enable. */
#define USB_EP5_DETAIL_INT_EN_SENT_STALL_OFS               0U                                          /*!< USB EP5 DETAIL INT EN: SENT_STALL Bit Offset */
#define USB_EP5_DETAIL_INT_EN_SENT_STALL_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP5 DETAIL INT EN: SENT_STALL Bit Value */
#define USB_EP5_DETAIL_INT_EN_RCV_STALL                    BIT(1)                                      /*!< Receive STALL interrupt enable. */
#define USB_EP5_DETAIL_INT_EN_RCV_STALL_OFS                1U                                          /*!< USB EP5 DETAIL INT EN: RCV_STALL Bit Offset */
#define USB_EP5_DETAIL_INT_EN_RCV_STALL_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP5 DETAIL INT EN: RCV_STALL Bit Value */
#define USB_EP5_DETAIL_INT_EN_NO_RSP_ERR                   BIT(2)                                      /*!< No response error interrupt enable. */
#define USB_EP5_DETAIL_INT_EN_NO_RSP_ERR_OFS               2U                                          /*!< USB EP5 DETAIL INT EN: NO_RSP_ERR Bit Offset */
#define USB_EP5_DETAIL_INT_EN_NO_RSP_ERR_VAL(regval)           (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB EP5 DETAIL INT EN: NO_RSP_ERR Bit Value */
#define USB_EP5_DETAIL_INT_EN_NAK_TIMEOUT                  BIT(3)                                      /*!< Receive NAK timeout interrupt enable. */
#define USB_EP5_DETAIL_INT_EN_NAK_TIMEOUT_OFS              3U                                          /*!< USB EP5 DETAIL INT EN: NAK_TIMEOUT Bit Offset */
#define USB_EP5_DETAIL_INT_EN_NAK_TIMEOUT_VAL(regval)          (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP5 DETAIL INT EN: NAK_TIMEOUT Bit Value */
#define USB_EP5_DETAIL_INT_EN_INT_RCV_NAK                  BIT(4)                                      /*!< Receive NAK from peripheral interrupt enable. */
#define USB_EP5_DETAIL_INT_EN_INT_RCV_NAK_OFS              4U                                          /*!< USB EP5 DETAIL INT EN: INT_RCV_NAK Bit Offset */
#define USB_EP5_DETAIL_INT_EN_INT_RCV_NAK_VAL(regval)          (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP5 DETAIL INT EN: INT_RCV_NAK Bit Value */
#define USB_EP5_DETAIL_INT_EN_SPLIT_EP_HALTED              BIT(5)                                      /*!< Endpoint halted interrupt enable. */
#define USB_EP5_DETAIL_INT_EN_SPLIT_EP_HALTED_OFS          5U                                          /*!< USB EP5 DETAIL INT EN: SPLIT_EP_HALTED Bit Offset */
#define USB_EP5_DETAIL_INT_EN_SPLIT_EP_HALTED_VAL(regval)      (BIT(5) & ((uint32_t)(regval) << 5))        /*!< USB EP5 DETAIL INT EN: SPLIT_EP_HALTED Bit Value */
#define USB_EP5_DETAIL_INT_EN_RSVD_6_12                    BITS(6,12)
#define USB_EP5_DETAIL_INT_EN_ISO_OVERLEN_ERR              BIT(13)                                      /*!< Over-length error found in receive packet interrupt enable. */
#define USB_EP5_DETAIL_INT_EN_ISO_OVERLEN_ERR_OFS          13U                                          /*!< USB EP5 DETAIL INT EN: ISO_OVERLEN_ERR Bit Offset */
#define USB_EP5_DETAIL_INT_EN_ISO_OVERLEN_ERR_VAL(regval)      (BIT(13) & ((uint32_t)(regval) << 13))        /*!< USB EP5 DETAIL INT EN: ISO_OVERLEN_ERR Bit Value */
#define USB_EP5_DETAIL_INT_EN_ISO_TIMEOUT                  BIT(14)                                      /*!< Timeout error found in receive packet interrupt enable. */
#define USB_EP5_DETAIL_INT_EN_ISO_TIMEOUT_OFS              14U                                          /*!< USB EP5 DETAIL INT EN: ISO_TIMEOUT Bit Offset */
#define USB_EP5_DETAIL_INT_EN_ISO_TIMEOUT_VAL(regval)          (BIT(14) & ((uint32_t)(regval) << 14))        /*!< USB EP5 DETAIL INT EN: ISO_TIMEOUT Bit Value */
#define USB_EP5_DETAIL_INT_EN_ISO_LEN_ERR                  BIT(15)                                      /*!< Short packet error found in receive packet interrupt enable. */
#define USB_EP5_DETAIL_INT_EN_ISO_LEN_ERR_OFS              15U                                          /*!< USB EP5 DETAIL INT EN: ISO_LEN_ERR Bit Offset */
#define USB_EP5_DETAIL_INT_EN_ISO_LEN_ERR_VAL(regval)          (BIT(15) & ((uint32_t)(regval) << 15))        /*!< USB EP5 DETAIL INT EN: ISO_LEN_ERR Bit Value */
#define USB_EP5_DETAIL_INT_EN_ISO_OVRFLOW                  BIT(16)                                      /*!< More transaction request occurred interrupt enable. */
#define USB_EP5_DETAIL_INT_EN_ISO_OVRFLOW_OFS              16U                                          /*!< USB EP5 DETAIL INT EN: ISO_OVRFLOW Bit Offset */
#define USB_EP5_DETAIL_INT_EN_ISO_OVRFLOW_VAL(regval)          (BIT(16) & ((uint32_t)(regval) << 16))        /*!< USB EP5 DETAIL INT EN: ISO_OVRFLOW Bit Value */
#define USB_EP5_DETAIL_INT_EN_ISO_PID_ERR                  BIT(17)                                      /*!< PID error found in receive packet interrupt enable. */
#define USB_EP5_DETAIL_INT_EN_ISO_PID_ERR_OFS              17U                                          /*!< USB EP5 DETAIL INT EN: ISO_PID_ERR Bit Offset */
#define USB_EP5_DETAIL_INT_EN_ISO_PID_ERR_VAL(regval)          (BIT(17) & ((uint32_t)(regval) << 17))        /*!< USB EP5 DETAIL INT EN: ISO_PID_ERR Bit Value */
#define USB_EP5_DETAIL_INT_EN_ISO_DATA_ERR                 BIT(18)                                      /*!< CRC error found in receive packet interrupt enable. */
#define USB_EP5_DETAIL_INT_EN_ISO_DATA_ERR_OFS             18U                                          /*!< USB EP5 DETAIL INT EN: ISO_DATA_ERR Bit Offset */
#define USB_EP5_DETAIL_INT_EN_ISO_DATA_ERR_VAL(regval)         (BIT(18) & ((uint32_t)(regval) << 18))        /*!< USB EP5 DETAIL INT EN: ISO_DATA_ERR Bit Value */
#define USB_EP5_DETAIL_INT_EN_ISO_INSUFF_RX                BIT(19)                                      /*!< Insufficient OUT token received from host interrupt enable. */
#define USB_EP5_DETAIL_INT_EN_ISO_INSUFF_RX_OFS            19U                                          /*!< USB EP5 DETAIL INT EN: ISO_INSUFF_RX Bit Offset */
#define USB_EP5_DETAIL_INT_EN_ISO_INSUFF_RX_VAL(regval)        (BIT(19) & ((uint32_t)(regval) << 19))        /*!< USB EP5 DETAIL INT EN: ISO_INSUFF_RX Bit Value */
#define USB_EP5_DETAIL_INT_EN_SET_RX_PKTRDY                BIT(20)                                      /*!< Set RxPktRdy interrupt enable. */
#define USB_EP5_DETAIL_INT_EN_SET_RX_PKTRDY_OFS            20U                                          /*!< USB EP5 DETAIL INT EN: SET_RX_PKTRDY Bit Offset */
#define USB_EP5_DETAIL_INT_EN_SET_RX_PKTRDY_VAL(regval)        (BIT(20) & ((uint32_t)(regval) << 20))        /*!< USB EP5 DETAIL INT EN: SET_RX_PKTRDY Bit Value */
#define USB_EP5_DETAIL_INT_EN_RXFIFO_UNDERFLOW             BIT(21)                                      /*!< RX FIFO underflow interrupt enable. */
#define USB_EP5_DETAIL_INT_EN_RXFIFO_UNDERFLOW_OFS         21U                                          /*!< USB EP5 DETAIL INT EN: RXFIFO_UNDERFLOW Bit Offset */
#define USB_EP5_DETAIL_INT_EN_RXFIFO_UNDERFLOW_VAL(regval)     (BIT(21) & ((uint32_t)(regval) << 21))        /*!< USB EP5 DETAIL INT EN: RXFIFO_UNDERFLOW Bit Value */
#define USB_EP5_DETAIL_INT_EN_RSVD_22_22                   BIT(22)                                      /*!< Reserved */
#define USB_EP5_DETAIL_INT_EN_ISO_LESS_DATA                BIT(23)                                      /*!< TX data in FIFO is less than TXRX_MAX_NUM interrupt enable. */
#define USB_EP5_DETAIL_INT_EN_ISO_LESS_DATA_OFS            23U                                          /*!< USB EP5 DETAIL INT EN: ISO_LESS_DATA Bit Offset */
#define USB_EP5_DETAIL_INT_EN_ISO_LESS_DATA_VAL(regval)        (BIT(23) & ((uint32_t)(regval) << 23))        /*!< USB EP5 DETAIL INT EN: ISO_LESS_DATA Bit Value */
#define USB_EP5_DETAIL_INT_EN_ISO_INSUFF_TX                BIT(24)                                      /*!< Insufficient IN token received from host interrupt enable. */
#define USB_EP5_DETAIL_INT_EN_ISO_INSUFF_TX_OFS            24U                                          /*!< USB EP5 DETAIL INT EN: ISO_INSUFF_TX Bit Offset */
#define USB_EP5_DETAIL_INT_EN_ISO_INSUFF_TX_VAL(regval)        (BIT(24) & ((uint32_t)(regval) << 24))        /*!< USB EP5 DETAIL INT EN: ISO_INSUFF_TX Bit Value */
#define USB_EP5_DETAIL_INT_EN_INCOMP_TX                    BIT(25)                                      /*!< No response received interrupt enable. */
#define USB_EP5_DETAIL_INT_EN_INCOMP_TX_OFS                25U                                          /*!< USB EP5 DETAIL INT EN: INCOMP_TX Bit Offset */
#define USB_EP5_DETAIL_INT_EN_INCOMP_TX_VAL(regval)            (BIT(25) & ((uint32_t)(regval) << 25))        /*!< USB EP5 DETAIL INT EN: INCOMP_TX Bit Value */
#define USB_EP5_DETAIL_INT_EN_DATA_NOT_RDY                 BIT(26)                                      /*!< Data not ready when receive IN token interrupt enable. */
#define USB_EP5_DETAIL_INT_EN_DATA_NOT_RDY_OFS             26U                                          /*!< USB EP5 DETAIL INT EN: DATA_NOT_RDY Bit Offset */
#define USB_EP5_DETAIL_INT_EN_DATA_NOT_RDY_VAL(regval)         (BIT(26) & ((uint32_t)(regval) << 26))        /*!< USB EP5 DETAIL INT EN: DATA_NOT_RDY Bit Value */
#define USB_EP5_DETAIL_INT_EN_TXFIFO_OVRFLOW               BIT(27)                                      /*!< TX FIFO overflow interrupt enable. */
#define USB_EP5_DETAIL_INT_EN_TXFIFO_OVRFLOW_OFS           27U                                          /*!< USB EP5 DETAIL INT EN: TXFIFO_OVRFLOW Bit Offset */
#define USB_EP5_DETAIL_INT_EN_TXFIFO_OVRFLOW_VAL(regval)       (BIT(27) & ((uint32_t)(regval) << 27))        /*!< USB EP5 DETAIL INT EN: TXFIFO_OVRFLOW Bit Value */
#define USB_EP5_DETAIL_INT_EN_CLR_TX_PKTRDY                BIT(28)                                      /*!< Clear TxPktRdy interrupt enable. */
#define USB_EP5_DETAIL_INT_EN_CLR_TX_PKTRDY_OFS            28U                                          /*!< USB EP5 DETAIL INT EN: CLR_TX_PKTRDY Bit Offset */
#define USB_EP5_DETAIL_INT_EN_CLR_TX_PKTRDY_VAL(regval)        (BIT(28) & ((uint32_t)(regval) << 28))        /*!< USB EP5 DETAIL INT EN: CLR_TX_PKTRDY Bit Value */
#define USB_EP5_DETAIL_INT_EN_RSVD_29_31                   BITS(29,31)

 /* ===== USB EP6_FIFO_ENTRY Register definition ===== */
#define USB_EP6_FIFO_ENTRY_EP_FIFO_ENTRY_MASK           BITS(0,31)                                   /*!< USB EP6 FIFO ENTRY: EP_FIFO_ENTRY Bit Mask */
#define USB_EP6_FIFO_ENTRY_EP_FIFO_ENTRY_OFS            0U                                          /*!< USB EP6 FIFO ENTRY: EP_FIFO_ENTRY Bit Offset */
#define USB_EP6_FIFO_ENTRY_EP_FIFO_ENTRY(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< USB EP6 FIFO ENTRY: EP_FIFO_ENTRY Bit Value */

 /* ===== USB EP6_FIFO_SIZE_ADDR Register definition ===== */
#define USB_EP6_FIFO_SIZE_ADDR_FIFO_SIZE_MASK               BITS(0,3)                                   /*!< USB EP6 FIFO SIZE ADDR: FIFO_SIZE Bit Mask */
#define USB_EP6_FIFO_SIZE_ADDR_FIFO_SIZE_OFS                0U                                          /*!< USB EP6 FIFO SIZE ADDR: FIFO_SIZE Bit Offset */
#define USB_EP6_FIFO_SIZE_ADDR_FIFO_SIZE(regval)            (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< USB EP6 FIFO SIZE ADDR: FIFO_SIZE Bit Value */
#define USB_EP6_FIFO_SIZE_ADDR_FIFO_START_ADDR_MASK         BITS(4,14)                                   /*!< USB EP6 FIFO SIZE ADDR: FIFO_START_ADDR Bit Mask */
#define USB_EP6_FIFO_SIZE_ADDR_FIFO_START_ADDR_OFS          4U                                          /*!< USB EP6 FIFO SIZE ADDR: FIFO_START_ADDR Bit Offset */
#define USB_EP6_FIFO_SIZE_ADDR_FIFO_START_ADDR(regval)      (BITS(4,14) & ((uint32_t)(regval) << 4))        /*!< USB EP6 FIFO SIZE ADDR: FIFO_START_ADDR Bit Value */
#define USB_EP6_FIFO_SIZE_ADDR_RSVD_15_30                   BITS(15,30)
#define USB_EP6_FIFO_SIZE_ADDR_FLUSH_FIFO                   BIT(31)                                      /*!< Flush FIFO for EP. It would be cleared automatically after CPU set it. */
#define USB_EP6_FIFO_SIZE_ADDR_FLUSH_FIFO_OFS               31U                                          /*!< USB EP6 FIFO SIZE ADDR: FLUSH_FIFO Bit Offset */
#define USB_EP6_FIFO_SIZE_ADDR_FLUSH_FIFO_VAL(regval)           (BIT(31) & ((uint32_t)(regval) << 31))        /*!< USB EP6 FIFO SIZE ADDR: FLUSH_FIFO Bit Value */

 /* ===== USB EP6_COM_CFG Register definition ===== */
#define USB_EP6_COM_CFG_CLR_ERR_CNT_RCV_NAK          BIT(0)                                      /*!< Clear error count after receive NAK when in HUB split transaction. */
#define USB_EP6_COM_CFG_CLR_ERR_CNT_RCV_NAK_OFS      0U                                          /*!< USB EP6 COM CFG: CLR_ERR_CNT_RCV_NAK Bit Offset */
#define USB_EP6_COM_CFG_CLR_ERR_CNT_RCV_NAK_VAL(regval)  (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP6 COM CFG: CLR_ERR_CNT_RCV_NAK Bit Value */
#define USB_EP6_COM_CFG_SEND_STALL                   BIT(1)                                      /*!< Only valid when act as a peripheral. CPU set this bit to send a STALL handshake to host. After STALL handshake has been sent, this bit would be cleared. */
#define USB_EP6_COM_CFG_SEND_STALL_OFS               1U                                          /*!< USB EP6 COM CFG: SEND_STALL Bit Offset */
#define USB_EP6_COM_CFG_SEND_STALL_VAL(regval)           (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP6 COM CFG: SEND_STALL Bit Value */
#define USB_EP6_COM_CFG_RSVD_2_2                     BIT(2)                                      /*!< Reserved */
#define USB_EP6_COM_CFG_DIS_PING                     BIT(3)                                      /*!< Only valid when act as a host. CPU set this bit to instruct controller not issue PING tokens in the transaction. */
#define USB_EP6_COM_CFG_DIS_PING_OFS                 3U                                          /*!< USB EP6 COM CFG: DIS_PING Bit Offset */
#define USB_EP6_COM_CFG_DIS_PING_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP6 COM CFG: DIS_PING Bit Value */
#define USB_EP6_COM_CFG_REQ_IN                       BIT(4)                                      /*!< Only valid when act as a host. CPU set this bit to request IN transaction. It is cleared when RxPktRdy is set. */
#define USB_EP6_COM_CFG_REQ_IN_OFS                   4U                                          /*!< USB EP6 COM CFG: REQ_IN Bit Offset */
#define USB_EP6_COM_CFG_REQ_IN_VAL(regval)               (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP6 COM CFG: REQ_IN Bit Value */
#define USB_EP6_COM_CFG_RSVD_5_5                     BIT(5)                                      /*!< Reserved */
#define USB_EP6_COM_CFG_TARGET_SPEED_MASK            BITS(6,7)                                   /*!< USB EP6 COM CFG: TARGET_SPEED Bit Mask */
#define USB_EP6_COM_CFG_TARGET_SPEED_OFS             6U                                          /*!< USB EP6 COM CFG: TARGET_SPEED Bit Offset */
#define USB_EP6_COM_CFG_TARGET_SPEED(regval)         (BITS(6,7) & ((uint32_t)(regval) << 6))        /*!< USB EP6 COM CFG: TARGET_SPEED Bit Value */
#define USB_EP6_COM_CFG_TARGET_SPEED_UNUSED               USB_EP6_COM_CFG_TARGET_SPEED(0)                                           /*!< UNUSED */
#define USB_EP6_COM_CFG_TARGET_SPEED_HIGH_SPEED             USB_EP6_COM_CFG_TARGET_SPEED(1)                                           /*!< HIGH_SPEED */
#define USB_EP6_COM_CFG_TARGET_SPEED_FULL_SPEED             USB_EP6_COM_CFG_TARGET_SPEED(2)                                           /*!< FULL_SPEED */
#define USB_EP6_COM_CFG_TARGET_SPEED_LOW_SPEED             USB_EP6_COM_CFG_TARGET_SPEED(3)                                           /*!< LOW_SPEED */

/**
  * \brief Check the USB ep6_com_cfg target_speed bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid target_speed bits.
  * \retval 1 This is a valid target_speed bits.
  */
#define IS_USB_EP6_COM_CFG_TARGET_SPEED(regval)           (\
                                     ((regval) == USB_EP6_COM_CFG_TARGET_SPEED_UNUSED              ) || \
                                     ((regval) == USB_EP6_COM_CFG_TARGET_SPEED_HIGH_SPEED          ) || \
                                     ((regval) == USB_EP6_COM_CFG_TARGET_SPEED_FULL_SPEED          ) || \
                                     ((regval) == USB_EP6_COM_CFG_TARGET_SPEED_LOW_SPEED           )  \
                                                 )

#define USB_EP6_COM_CFG_NAK_LIMIT_MASK               BITS(8,12)                                   /*!< USB EP6 COM CFG: NAK_LIMIT Bit Mask */
#define USB_EP6_COM_CFG_NAK_LIMIT_OFS                8U                                          /*!< USB EP6 COM CFG: NAK_LIMIT Bit Offset */
#define USB_EP6_COM_CFG_NAK_LIMIT(regval)            (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< USB EP6 COM CFG: NAK_LIMIT Bit Value */
#define USB_EP6_COM_CFG_RSVD_13_29                   BITS(13,29)
#define USB_EP6_COM_CFG_RX_PKT_RDY                   BIT(30)                                      /*!< Controller set this bit after a packet has been received. CPU clear it after read the packet. */
#define USB_EP6_COM_CFG_RX_PKT_RDY_OFS               30U                                          /*!< USB EP6 COM CFG: RX_PKT_RDY Bit Offset */
#define USB_EP6_COM_CFG_RX_PKT_RDY_VAL(regval)           (BIT(30) & ((uint32_t)(regval) << 30))        /*!< USB EP6 COM CFG: RX_PKT_RDY Bit Value */
#define USB_EP6_COM_CFG_TX_PKT_RDY                   BIT(31)                                      /*!< CPU set this bit after loading packet into the FIFO. It would be cleared by controller after packet has been sent. */
#define USB_EP6_COM_CFG_TX_PKT_RDY_OFS               31U                                          /*!< USB EP6 COM CFG: TX_PKT_RDY Bit Offset */
#define USB_EP6_COM_CFG_TX_PKT_RDY_VAL(regval)           (BIT(31) & ((uint32_t)(regval) << 31))        /*!< USB EP6 COM CFG: TX_PKT_RDY Bit Value */

 /* ===== USB EP6_HUB_CFG Register definition ===== */
#define USB_EP6_HUB_CFG_TARGET_FUNC_ADDR_MASK        BITS(0,6)                                   /*!< USB EP6 HUB CFG: TARGET_FUNC_ADDR Bit Mask */
#define USB_EP6_HUB_CFG_TARGET_FUNC_ADDR_OFS         0U                                          /*!< USB EP6 HUB CFG: TARGET_FUNC_ADDR Bit Offset */
#define USB_EP6_HUB_CFG_TARGET_FUNC_ADDR(regval)     (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< USB EP6 HUB CFG: TARGET_FUNC_ADDR Bit Value */
#define USB_EP6_HUB_CFG_RSVD_7_7                     BIT(7)                                      /*!< Reserved */
#define USB_EP6_HUB_CFG_HUB_PORT_MASK                BITS(8,14)                                   /*!< USB EP6 HUB CFG: HUB_PORT Bit Mask */
#define USB_EP6_HUB_CFG_HUB_PORT_OFS                 8U                                          /*!< USB EP6 HUB CFG: HUB_PORT Bit Offset */
#define USB_EP6_HUB_CFG_HUB_PORT(regval)             (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< USB EP6 HUB CFG: HUB_PORT Bit Value */
#define USB_EP6_HUB_CFG_RSVD_15_15                   BIT(15)                                      /*!< Reserved */
#define USB_EP6_HUB_CFG_HUB_ADDR_MASK                BITS(16,22)                                   /*!< USB EP6 HUB CFG: HUB_ADDR Bit Mask */
#define USB_EP6_HUB_CFG_HUB_ADDR_OFS                 16U                                          /*!< USB EP6 HUB CFG: HUB_ADDR Bit Offset */
#define USB_EP6_HUB_CFG_HUB_ADDR(regval)             (BITS(16,22) & ((uint32_t)(regval) << 16))        /*!< USB EP6 HUB CFG: HUB_ADDR Bit Value */
#define USB_EP6_HUB_CFG_MULTI_TRANS                  BIT(23)                                      /*!< Support multiple transaction. */
#define USB_EP6_HUB_CFG_MULTI_TRANS_OFS              23U                                          /*!< USB EP6 HUB CFG: MULTI_TRANS Bit Offset */
#define USB_EP6_HUB_CFG_MULTI_TRANS_VAL(regval)          (BIT(23) & ((uint32_t)(regval) << 23))        /*!< USB EP6 HUB CFG: MULTI_TRANS Bit Value */
#define USB_EP6_HUB_CFG_RSVD_24_31                   BITS(24,31)

 /* ===== USB EP6_CFG Register definition ===== */
#define USB_EP6_CFG_RSVD_0_0                     BIT(0)                                      /*!< Reserved */
#define USB_EP6_CFG_DIS_NYET                     BIT(1)                                      /*!< Only valid when act as peripheral and in RX direction. Disable send NYET handshake to host. Only valid in full-speed or low-speed mode, or Interrupt endpoints in high-speed mode. */
#define USB_EP6_CFG_DIS_NYET_OFS                 1U                                          /*!< USB EP6 CFG: DIS_NYET Bit Offset */
#define USB_EP6_CFG_DIS_NYET_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP6 CFG: DIS_NYET Bit Value */
#define USB_EP6_CFG_TRANS_AT_Y7                  BIT(2)                                      /*!< Only valid when act as host and in TX direction when perform hub split periodical transaction. Begin the hub split Isochronous or Interrupt transaction at the 7th micro frame. */
#define USB_EP6_CFG_TRANS_AT_Y7_OFS              2U                                          /*!< USB EP6 CFG: TRANS_AT_Y7 Bit Offset */
#define USB_EP6_CFG_TRANS_AT_Y7_VAL(regval)          (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB EP6 CFG: TRANS_AT_Y7 Bit Value */
#define USB_EP6_CFG_CARETTNUM                    BIT(3)                                      /*!< Only valid when act as host and in TX direction when perform hub split periodical transaction. In each micro frame, only add a new EP for transaction with the same TTNum. */
#define USB_EP6_CFG_CARETTNUM_OFS                3U                                          /*!< USB EP6 CFG: CARETTNUM Bit Offset */
#define USB_EP6_CFG_CARETTNUM_VAL(regval)            (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP6 CFG: CARETTNUM Bit Value */
#define USB_EP6_CFG_SEND_GET_ALLPKTS             BIT(4)                                      /*!< Send all packets in the EP FIFO after TxPktRdy has been set when act as TX. Or get packets with the number of TXRX_MAX_NUM and then set RxPktRdy interrupt when act as RX.  Only valid in Isochronous or Interrupt transaction. */
#define USB_EP6_CFG_SEND_GET_ALLPKTS_OFS         4U                                          /*!< USB EP6 CFG: SEND_GET_ALLPKTS Bit Offset */
#define USB_EP6_CFG_SEND_GET_ALLPKTS_VAL(regval)     (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP6 CFG: SEND_GET_ALLPKTS Bit Value */
#define USB_EP6_CFG_RSVD_5_7                     BITS(5,7)
#define USB_EP6_CFG_AUTO_REQ                     BIT(8)                                      /*!< Only valid when act as host and in RX direction. If the CPU sets this bit, the ReqIn bit will be automatically set when the RxPktRdy bit is cleared. Note: This bit is automatically cleared when a short packet is received */
#define USB_EP6_CFG_AUTO_REQ_OFS                 8U                                          /*!< USB EP6 CFG: AUTO_REQ Bit Offset */
#define USB_EP6_CFG_AUTO_REQ_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< USB EP6 CFG: AUTO_REQ Bit Value */
#define USB_EP6_CFG_RSVD_9_18                    BITS(9,18)
#define USB_EP6_CFG_AUTO_CLEAR                   BIT(19)                                      /*!< Only valid when work in RX direction and Bulk mode If CPU sets this bit, RxPktRdy would be automatically cleared when data of the maximum packet size is unloaded from the Rx FIFO. If a packet of less than the maximum packet size is unloaded, then RxPktRdy need to be cleared manually. Note: Should not be set for either high-bandwidth Isochronous or Interrupt endpoints. */
#define USB_EP6_CFG_AUTO_CLEAR_OFS               19U                                          /*!< USB EP6 CFG: AUTO_CLEAR Bit Offset */
#define USB_EP6_CFG_AUTO_CLEAR_VAL(regval)           (BIT(19) & ((uint32_t)(regval) << 19))        /*!< USB EP6 CFG: AUTO_CLEAR Bit Value */
#define USB_EP6_CFG_RX_FIFO_FULL                 BIT(20)                                      /*!< Only valid when work in RX direction. Controller set this bit when RX FIFO not available to receive one packet. */
#define USB_EP6_CFG_TX_FIFO_FULL                 BIT(21)                                      /*!< Only valid when work in TX direction. Controller set this bit when TX FIFO not available to receive one packet. */
#define USB_EP6_CFG_RSVD_22_23                   BITS(22,23)
#define USB_EP6_CFG_FORCE_DATA_TOG               BIT(24)                                      /*!< Only valid when work in TX direction. CPU set this bit to force endpoint data toggle to switch, regardless whether ACK received or not. This bit would be set usually in Isochronous mode. */
#define USB_EP6_CFG_FORCE_DATA_TOG_OFS           24U                                          /*!< USB EP6 CFG: FORCE_DATA_TOG Bit Offset */
#define USB_EP6_CFG_FORCE_DATA_TOG_VAL(regval)       (BIT(24) & ((uint32_t)(regval) << 24))        /*!< USB EP6 CFG: FORCE_DATA_TOG Bit Value */
#define USB_EP6_CFG_ONE_PKT_AVAIL                BIT(25)                                      /*!< Only valid when act as peripheral. At least one maximum sized packet in TX FIFO. */
#define USB_EP6_CFG_AUTO_SET                     BIT(26)                                      /*!< Only valid when work in TX direction. If CPU sets this bit, TxPktRdy would be automatically set when data of the maximum packet size is loaded into the TX FIFO. If a packet of less than the maximum packet size is loaded, then TxPktRdy need to be set manually. Note: Should not be set for either high-bandwidth Isochronous or Interrupt endpoints. */
#define USB_EP6_CFG_AUTO_SET_OFS                 26U                                          /*!< USB EP6 CFG: AUTO_SET Bit Offset */
#define USB_EP6_CFG_AUTO_SET_VAL(regval)             (BIT(26) & ((uint32_t)(regval) << 26))        /*!< USB EP6 CFG: AUTO_SET Bit Value */
#define USB_EP6_CFG_ISO_MODE                     BIT(27)                                      /*!< Only valid when act as peripheral. CPU set this endpoint in Isochronous Mode. */
#define USB_EP6_CFG_ISO_MODE_OFS                 27U                                          /*!< USB EP6 CFG: ISO_MODE Bit Offset */
#define USB_EP6_CFG_ISO_MODE_VAL(regval)             (BIT(27) & ((uint32_t)(regval) << 27))        /*!< USB EP6 CFG: ISO_MODE Bit Value */
#define USB_EP6_CFG_CLR_DATA_TOG                 BIT(28)                                      /*!< CPU set this bit to reset endpoint data toggle to 0. Controller would clear it after reset data toggle. */
#define USB_EP6_CFG_CLR_DATA_TOG_OFS             28U                                          /*!< USB EP6 CFG: CLR_DATA_TOG Bit Offset */
#define USB_EP6_CFG_CLR_DATA_TOG_VAL(regval)         (BIT(28) & ((uint32_t)(regval) << 28))        /*!< USB EP6 CFG: CLR_DATA_TOG Bit Value */
#define USB_EP6_CFG_RSVD_29_30                   BITS(29,30)
#define USB_EP6_CFG_ACT_RX                       BIT(31)                                      /*!< Direction of this endpoint: - 1'b0: TX - 1'b1: RX */
#define USB_EP6_CFG_ACT_RX_OFS                   31U                                          /*!< USB EP6 CFG: ACT_RX Bit Offset */
#define USB_EP6_CFG_ACT_RX_VAL(regval)               (BIT(31) & ((uint32_t)(regval) << 31))        /*!< USB EP6 CFG: ACT_RX Bit Value */
#define USB_EP6_CFG_ACT_RX_TX                         0x0UL                                             /*!< TX */
#define USB_EP6_CFG_ACT_RX_RX                         BIT(31)                                                  /*!< RX */

/**
  * \brief Check the USB ep6_cfg act_rx bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid act_rx bit.
  * \retval 1 This is a valid act_rx bit.
  */
#define IS_USB_EP6_CFG_ACT_RX(regval)                 (\
                                           ((regval) == USB_EP6_CFG_ACT_RX_TX                  ) || \
                                           ((regval) == USB_EP6_CFG_ACT_RX_RX                  )  \
                                                 )

 /* ===== USB EP6_REQ_PKT_CNT Register definition ===== */
#define USB_EP6_REQ_PKT_CNT_REQ_PKT_COUNT_MASK           BITS(0,15)                                   /*!< USB EP6 REQ PKT CNT: REQ_PKT_COUNT Bit Mask */
#define USB_EP6_REQ_PKT_CNT_REQ_PKT_COUNT_OFS            0U                                          /*!< USB EP6 REQ PKT CNT: REQ_PKT_COUNT Bit Offset */
#define USB_EP6_REQ_PKT_CNT_REQ_PKT_COUNT(regval)        (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< USB EP6 REQ PKT CNT: REQ_PKT_COUNT Bit Value */
#define USB_EP6_REQ_PKT_CNT_RSVD_16_31                   BITS(16,31)

 /* ===== USB EP6_EPX_TRAN Register definition ===== */
#define USB_EP6_EPX_TRAN_TXRX_MAX_PLD_MASK            BITS(0,10)                                   /*!< USB EP6 EPX TRAN: TXRX_MAX_PLD Bit Mask */
#define USB_EP6_EPX_TRAN_TXRX_MAX_PLD_OFS             0U                                          /*!< USB EP6 EPX TRAN: TXRX_MAX_PLD Bit Offset */
#define USB_EP6_EPX_TRAN_TXRX_MAX_PLD(regval)         (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< USB EP6 EPX TRAN: TXRX_MAX_PLD Bit Value */
#define USB_EP6_EPX_TRAN_RSVD_11_11                   BIT(11)                                      /*!< Reserved */
#define USB_EP6_EPX_TRAN_TXRX_MAX_NUM_MASK            BITS(12,13)                                   /*!< USB EP6 EPX TRAN: TXRX_MAX_NUM Bit Mask */
#define USB_EP6_EPX_TRAN_TXRX_MAX_NUM_OFS             12U                                          /*!< USB EP6 EPX TRAN: TXRX_MAX_NUM Bit Offset */
#define USB_EP6_EPX_TRAN_TXRX_MAX_NUM(regval)         (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< USB EP6 EPX TRAN: TXRX_MAX_NUM Bit Value */
#define USB_EP6_EPX_TRAN_RSVD_14_15                   BITS(14,15)
#define USB_EP6_EPX_TRAN_TXRX_PRTCL_MASK              BITS(16,17)                                   /*!< USB EP6 EPX TRAN: TXRX_PRTCL Bit Mask */
#define USB_EP6_EPX_TRAN_TXRX_PRTCL_OFS               16U                                          /*!< USB EP6 EPX TRAN: TXRX_PRTCL Bit Offset */
#define USB_EP6_EPX_TRAN_TXRX_PRTCL(regval)           (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< USB EP6 EPX TRAN: TXRX_PRTCL Bit Value */
#define USB_EP6_EPX_TRAN_TXRX_PRTCL_UNUSED                 USB_EP6_EPX_TRAN_TXRX_PRTCL(0)                                          /*!< UNUSED */
#define USB_EP6_EPX_TRAN_TXRX_PRTCL_ISOCHRONOUS             USB_EP6_EPX_TRAN_TXRX_PRTCL(1)                                          /*!< ISOCHRONOUS */
#define USB_EP6_EPX_TRAN_TXRX_PRTCL_BULK                   USB_EP6_EPX_TRAN_TXRX_PRTCL(2)                                          /*!< BULK */
#define USB_EP6_EPX_TRAN_TXRX_PRTCL_INTERRUPT              USB_EP6_EPX_TRAN_TXRX_PRTCL(3)                                          /*!< INTERRUPT */

/**
  * \brief Check the USB ep6_epx_tran txrx_prtcl bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid txrx_prtcl bits.
  * \retval 1 This is a valid txrx_prtcl bits.
  */
#define IS_USB_EP6_EPX_TRAN_TXRX_PRTCL(regval)             (\
                                       ((regval) == USB_EP6_EPX_TRAN_TXRX_PRTCL_UNUSED              ) || \
                                       ((regval) == USB_EP6_EPX_TRAN_TXRX_PRTCL_ISOCHRONOUS         ) || \
                                       ((regval) == USB_EP6_EPX_TRAN_TXRX_PRTCL_BULK                ) || \
                                       ((regval) == USB_EP6_EPX_TRAN_TXRX_PRTCL_INTERRUPT           )  \
                                                 )

#define USB_EP6_EPX_TRAN_RSVD_18_19                   BITS(18,19)
#define USB_EP6_EPX_TRAN_TXRX_EP_MASK                 BITS(20,23)                                   /*!< USB EP6 EPX TRAN: TXRX_EP Bit Mask */
#define USB_EP6_EPX_TRAN_TXRX_EP_OFS                  20U                                          /*!< USB EP6 EPX TRAN: TXRX_EP Bit Offset */
#define USB_EP6_EPX_TRAN_TXRX_EP(regval)              (BITS(20,23) & ((uint32_t)(regval) << 20))        /*!< USB EP6 EPX TRAN: TXRX_EP Bit Value */
#define USB_EP6_EPX_TRAN_TXRX_INTVAL_MASK             BITS(24,31)                                   /*!< USB EP6 EPX TRAN: TXRX_INTVAL Bit Mask */
#define USB_EP6_EPX_TRAN_TXRX_INTVAL_OFS              24U                                          /*!< USB EP6 EPX TRAN: TXRX_INTVAL Bit Offset */
#define USB_EP6_EPX_TRAN_TXRX_INTVAL(regval)          (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< USB EP6 EPX TRAN: TXRX_INTVAL Bit Value */

 /* ===== USB EP6_RX_BYTES Register definition ===== */
#define USB_EP6_RX_BYTES_RX_BYTES                     BITS(0,14)
#define USB_EP6_RX_BYTES_RSVD_15_31                   BITS(15,31)

 /* ===== USB EP6_TX_BYTES Register definition ===== */
#define USB_EP6_TX_BYTES_TX_BYTES                     BITS(0,14)
#define USB_EP6_TX_BYTES_RSVD_15_31                   BITS(15,31)

 /* ===== USB EP6_DETAIL_INT_ST Register definition ===== */
#define USB_EP6_DETAIL_INT_ST_SENT_STALL                   BIT(0)                                      /*!< Only valid when act as a peripheral. Controller has sent STALL handshake to host. This bit would be cleared after CPU read it. */
#define USB_EP6_DETAIL_INT_ST_SENT_STALL_OFS               0U                                          /*!< USB EP6 DETAIL INT ST: SENT_STALL Bit Offset */
#define USB_EP6_DETAIL_INT_ST_SENT_STALL_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP6 DETAIL INT ST: SENT_STALL Bit Value */
#define USB_EP6_DETAIL_INT_ST_RCV_STALL                    BIT(1)                                      /*!< Only valid when act as a host. Controller has received STALL handshake. This bit would be cleared after CPU clear it. */
#define USB_EP6_DETAIL_INT_ST_RCV_STALL_OFS                1U                                          /*!< USB EP6 DETAIL INT ST: RCV_STALL Bit Offset */
#define USB_EP6_DETAIL_INT_ST_RCV_STALL_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP6 DETAIL INT ST: RCV_STALL Bit Value */
#define USB_EP6_DETAIL_INT_ST_NO_RSP_ERR                   BIT(2)                                      /*!< Only valid when act as a host. This bit will be set when three attempts have been made to perform a transaction with no response from the peripheral. It would be cleared automatically after CPU read it. */
#define USB_EP6_DETAIL_INT_ST_NO_RSP_ERR_OFS               2U                                          /*!< USB EP6 DETAIL INT ST: NO_RSP_ERR Bit Offset */
#define USB_EP6_DETAIL_INT_ST_NO_RSP_ERR_VAL(regval)           (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB EP6 DETAIL INT ST: NO_RSP_ERR Bit Value */
#define USB_EP6_DETAIL_INT_ST_NAK_TIMEOUT                  BIT(3)                                      /*!< Only valid when act as a host. Controller set this bit when receive NAK for longer than the time configured in NAKLimit. It would be cleared automatically after CPU read it. */
#define USB_EP6_DETAIL_INT_ST_NAK_TIMEOUT_OFS              3U                                          /*!< USB EP6 DETAIL INT ST: NAK_TIMEOUT Bit Offset */
#define USB_EP6_DETAIL_INT_ST_NAK_TIMEOUT_VAL(regval)          (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP6 DETAIL INT ST: NAK_TIMEOUT Bit Value */
#define USB_EP6_DETAIL_INT_ST_INT_RCV_NAK                  BIT(4)                                      /*!< Only valid when act as a host in interrupt mode. Receive NAK from peripheral. Not issue further transactions for that endpoint until the next microframe. */
#define USB_EP6_DETAIL_INT_ST_INT_RCV_NAK_OFS              4U                                          /*!< USB EP6 DETAIL INT ST: INT_RCV_NAK Bit Offset */
#define USB_EP6_DETAIL_INT_ST_INT_RCV_NAK_VAL(regval)          (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP6 DETAIL INT ST: INT_RCV_NAK Bit Value */
#define USB_EP6_DETAIL_INT_ST_SPLIT_EP_HALTED              BIT(5)                                      /*!< Only valid when act as a host in split transaction.  Peripheral endpoint halted. */
#define USB_EP6_DETAIL_INT_ST_SPLIT_EP_HALTED_OFS          5U                                          /*!< USB EP6 DETAIL INT ST: SPLIT_EP_HALTED Bit Offset */
#define USB_EP6_DETAIL_INT_ST_SPLIT_EP_HALTED_VAL(regval)      (BIT(5) & ((uint32_t)(regval) << 5))        /*!< USB EP6 DETAIL INT ST: SPLIT_EP_HALTED Bit Value */
#define USB_EP6_DETAIL_INT_ST_RSVD_6_12                    BITS(6,12)
#define USB_EP6_DETAIL_INT_ST_ISO_OVERLEN_ERR              BIT(13)                                      /*!< Only valid when in RX direction. Controller set this bit when received packet length is more than configured TxRxMaxPayload. */
#define USB_EP6_DETAIL_INT_ST_ISO_OVERLEN_ERR_OFS          13U                                          /*!< USB EP6 DETAIL INT ST: ISO_OVERLEN_ERR Bit Offset */
#define USB_EP6_DETAIL_INT_ST_ISO_OVERLEN_ERR_VAL(regval)      (BIT(13) & ((uint32_t)(regval) << 13))        /*!< USB EP6 DETAIL INT ST: ISO_OVERLEN_ERR Bit Value */
#define USB_EP6_DETAIL_INT_ST_ISO_TIMEOUT                  BIT(14)                                      /*!< Only valid when in RX direction. Controller set this bit when waiting data timeout. */
#define USB_EP6_DETAIL_INT_ST_ISO_TIMEOUT_OFS              14U                                          /*!< USB EP6 DETAIL INT ST: ISO_TIMEOUT Bit Offset */
#define USB_EP6_DETAIL_INT_ST_ISO_TIMEOUT_VAL(regval)          (BIT(14) & ((uint32_t)(regval) << 14))        /*!< USB EP6 DETAIL INT ST: ISO_TIMEOUT Bit Value */
#define USB_EP6_DETAIL_INT_ST_ISO_LEN_ERR                  BIT(15)                                      /*!< Only valid when in RX direction. Controller set this bit when receive short packet. */
#define USB_EP6_DETAIL_INT_ST_ISO_LEN_ERR_OFS              15U                                          /*!< USB EP6 DETAIL INT ST: ISO_LEN_ERR Bit Offset */
#define USB_EP6_DETAIL_INT_ST_ISO_LEN_ERR_VAL(regval)          (BIT(15) & ((uint32_t)(regval) << 15))        /*!< USB EP6 DETAIL INT ST: ISO_LEN_ERR Bit Value */
#define USB_EP6_DETAIL_INT_ST_ISO_OVRFLOW                  BIT(16)                                      /*!< Only valid when act as peripheral and in RX direction. Controller set this bit when RX FIFO cannot receive a OUT packet. CPU could write zero to clear it. */
#define USB_EP6_DETAIL_INT_ST_ISO_OVRFLOW_OFS              16U                                          /*!< USB EP6 DETAIL INT ST: ISO_OVRFLOW Bit Offset */
#define USB_EP6_DETAIL_INT_ST_ISO_OVRFLOW_VAL(regval)          (BIT(16) & ((uint32_t)(regval) << 16))        /*!< USB EP6 DETAIL INT ST: ISO_OVRFLOW Bit Value */
#define USB_EP6_DETAIL_INT_ST_ISO_PID_ERR                  BIT(17)                                      /*!< Only valid when work in RX direction and ISO mode. Controller set this bit to indicate PID Error received. CPU could write zero to clear it. */
#define USB_EP6_DETAIL_INT_ST_ISO_PID_ERR_OFS              17U                                          /*!< USB EP6 DETAIL INT ST: ISO_PID_ERR Bit Offset */
#define USB_EP6_DETAIL_INT_ST_ISO_PID_ERR_VAL(regval)          (BIT(17) & ((uint32_t)(regval) << 17))        /*!< USB EP6 DETAIL INT ST: ISO_PID_ERR Bit Value */
#define USB_EP6_DETAIL_INT_ST_ISO_DATA_ERR                 BIT(18)                                      /*!< Only valid when work in RX direction and ISO mode. Controller set this bit when packet has a CRC error or bit-stuff error. CPU could write zero to clear it. */
#define USB_EP6_DETAIL_INT_ST_ISO_DATA_ERR_OFS             18U                                          /*!< USB EP6 DETAIL INT ST: ISO_DATA_ERR Bit Offset */
#define USB_EP6_DETAIL_INT_ST_ISO_DATA_ERR_VAL(regval)         (BIT(18) & ((uint32_t)(regval) << 18))        /*!< USB EP6 DETAIL INT ST: ISO_DATA_ERR Bit Value */
#define USB_EP6_DETAIL_INT_ST_ISO_INSUFF_RX                BIT(19)                                      /*!< Only valid when work in RX direction and ISO mode. Controller set this bit to indicate insufficient OUT token received from host. CPU could write zero to clear it. */
#define USB_EP6_DETAIL_INT_ST_ISO_INSUFF_RX_OFS            19U                                          /*!< USB EP6 DETAIL INT ST: ISO_INSUFF_RX Bit Offset */
#define USB_EP6_DETAIL_INT_ST_ISO_INSUFF_RX_VAL(regval)        (BIT(19) & ((uint32_t)(regval) << 19))        /*!< USB EP6 DETAIL INT ST: ISO_INSUFF_RX Bit Value */
#define USB_EP6_DETAIL_INT_ST_SET_RX_PKTRDY                BIT(20)                                      /*!< Controller set this bit after a packet has been received. CPU clear it after read the packet. */
#define USB_EP6_DETAIL_INT_ST_SET_RX_PKTRDY_OFS            20U                                          /*!< USB EP6 DETAIL INT ST: SET_RX_PKTRDY Bit Offset */
#define USB_EP6_DETAIL_INT_ST_SET_RX_PKTRDY_VAL(regval)        (BIT(20) & ((uint32_t)(regval) << 20))        /*!< USB EP6 DETAIL INT ST: SET_RX_PKTRDY Bit Value */
#define USB_EP6_DETAIL_INT_ST_RXFIFO_UNDERFLOW             BIT(21)                                      /*!< RX FIFO is underflow. */
#define USB_EP6_DETAIL_INT_ST_RXFIFO_UNDERFLOW_OFS         21U                                          /*!< USB EP6 DETAIL INT ST: RXFIFO_UNDERFLOW Bit Offset */
#define USB_EP6_DETAIL_INT_ST_RXFIFO_UNDERFLOW_VAL(regval)     (BIT(21) & ((uint32_t)(regval) << 21))        /*!< USB EP6 DETAIL INT ST: RXFIFO_UNDERFLOW Bit Value */
#define USB_EP6_DETAIL_INT_ST_RSVD_22_22                   BIT(22)                                      /*!< Reserved */
#define USB_EP6_DETAIL_INT_ST_ISO_LESS_DATA                BIT(23)                                      /*!< Only valid when act as peripheral and in TX direction. Controller set this bit to indicate TX data in FIFO is less than TxRxMaxNum in Isochronous Mode. */
#define USB_EP6_DETAIL_INT_ST_ISO_LESS_DATA_OFS            23U                                          /*!< USB EP6 DETAIL INT ST: ISO_LESS_DATA Bit Offset */
#define USB_EP6_DETAIL_INT_ST_ISO_LESS_DATA_VAL(regval)        (BIT(23) & ((uint32_t)(regval) << 23))        /*!< USB EP6 DETAIL INT ST: ISO_LESS_DATA Bit Value */
#define USB_EP6_DETAIL_INT_ST_ISO_INSUFF_TX                BIT(24)                                      /*!< Only valid when act as peripheral and in TX direction. Controller set this bit to indicate insufficient IN token received from host in Isochronous Mode. CPU could write zero to clear it. */
#define USB_EP6_DETAIL_INT_ST_ISO_INSUFF_TX_OFS            24U                                          /*!< USB EP6 DETAIL INT ST: ISO_INSUFF_TX Bit Offset */
#define USB_EP6_DETAIL_INT_ST_ISO_INSUFF_TX_VAL(regval)        (BIT(24) & ((uint32_t)(regval) << 24))        /*!< USB EP6 DETAIL INT ST: ISO_INSUFF_TX Bit Value */
#define USB_EP6_DETAIL_INT_ST_INCOMP_TX                    BIT(25)                                      /*!< Only valid when act as host and in TX direction. Controller set this bit to indicate no response received from peripheral when transmit in interrupt mode. CPU could write zero to clear it. */
#define USB_EP6_DETAIL_INT_ST_INCOMP_TX_OFS                25U                                          /*!< USB EP6 DETAIL INT ST: INCOMP_TX Bit Offset */
#define USB_EP6_DETAIL_INT_ST_INCOMP_TX_VAL(regval)            (BIT(25) & ((uint32_t)(regval) << 25))        /*!< USB EP6 DETAIL INT ST: INCOMP_TX Bit Value */
#define USB_EP6_DETAIL_INT_ST_DATA_NOT_RDY                 BIT(26)                                      /*!< Only valid when act as peripheral and in TX direction. Controller set this bit if a IN token received but TxPktRdy not set. CPU could write zero to clear it. */
#define USB_EP6_DETAIL_INT_ST_DATA_NOT_RDY_OFS             26U                                          /*!< USB EP6 DETAIL INT ST: DATA_NOT_RDY Bit Offset */
#define USB_EP6_DETAIL_INT_ST_DATA_NOT_RDY_VAL(regval)         (BIT(26) & ((uint32_t)(regval) << 26))        /*!< USB EP6 DETAIL INT ST: DATA_NOT_RDY Bit Value */
#define USB_EP6_DETAIL_INT_ST_TXFIFO_OVRFLOW               BIT(27)                                      /*!< TX FIFO is overflow because CPU write more data than the FIFO could get. */
#define USB_EP6_DETAIL_INT_ST_TXFIFO_OVRFLOW_OFS           27U                                          /*!< USB EP6 DETAIL INT ST: TXFIFO_OVRFLOW Bit Offset */
#define USB_EP6_DETAIL_INT_ST_TXFIFO_OVRFLOW_VAL(regval)       (BIT(27) & ((uint32_t)(regval) << 27))        /*!< USB EP6 DETAIL INT ST: TXFIFO_OVRFLOW Bit Value */
#define USB_EP6_DETAIL_INT_ST_CLR_TX_PKTRDY                BIT(28)                                      /*!< Controller would set it after unload all packets from FIFO. */
#define USB_EP6_DETAIL_INT_ST_CLR_TX_PKTRDY_OFS            28U                                          /*!< USB EP6 DETAIL INT ST: CLR_TX_PKTRDY Bit Offset */
#define USB_EP6_DETAIL_INT_ST_CLR_TX_PKTRDY_VAL(regval)        (BIT(28) & ((uint32_t)(regval) << 28))        /*!< USB EP6 DETAIL INT ST: CLR_TX_PKTRDY Bit Value */
#define USB_EP6_DETAIL_INT_ST_RSVC_29_31                   BITS(29,31)

 /* ===== USB EP6_DETAIL_INT_EN Register definition ===== */
#define USB_EP6_DETAIL_INT_EN_SENT_STALL                   BIT(0)                                      /*!< Stall token has been sent interrupt enable. */
#define USB_EP6_DETAIL_INT_EN_SENT_STALL_OFS               0U                                          /*!< USB EP6 DETAIL INT EN: SENT_STALL Bit Offset */
#define USB_EP6_DETAIL_INT_EN_SENT_STALL_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB EP6 DETAIL INT EN: SENT_STALL Bit Value */
#define USB_EP6_DETAIL_INT_EN_RCV_STALL                    BIT(1)                                      /*!< Receive STALL interrupt enable. */
#define USB_EP6_DETAIL_INT_EN_RCV_STALL_OFS                1U                                          /*!< USB EP6 DETAIL INT EN: RCV_STALL Bit Offset */
#define USB_EP6_DETAIL_INT_EN_RCV_STALL_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB EP6 DETAIL INT EN: RCV_STALL Bit Value */
#define USB_EP6_DETAIL_INT_EN_NO_RSP_ERR                   BIT(2)                                      /*!< No response error interrupt enable. */
#define USB_EP6_DETAIL_INT_EN_NO_RSP_ERR_OFS               2U                                          /*!< USB EP6 DETAIL INT EN: NO_RSP_ERR Bit Offset */
#define USB_EP6_DETAIL_INT_EN_NO_RSP_ERR_VAL(regval)           (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB EP6 DETAIL INT EN: NO_RSP_ERR Bit Value */
#define USB_EP6_DETAIL_INT_EN_NAK_TIMEOUT                  BIT(3)                                      /*!< Receive NAK timeout interrupt enable. */
#define USB_EP6_DETAIL_INT_EN_NAK_TIMEOUT_OFS              3U                                          /*!< USB EP6 DETAIL INT EN: NAK_TIMEOUT Bit Offset */
#define USB_EP6_DETAIL_INT_EN_NAK_TIMEOUT_VAL(regval)          (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB EP6 DETAIL INT EN: NAK_TIMEOUT Bit Value */
#define USB_EP6_DETAIL_INT_EN_INT_RCV_NAK                  BIT(4)                                      /*!< Receive NAK from peripheral interrupt enable. */
#define USB_EP6_DETAIL_INT_EN_INT_RCV_NAK_OFS              4U                                          /*!< USB EP6 DETAIL INT EN: INT_RCV_NAK Bit Offset */
#define USB_EP6_DETAIL_INT_EN_INT_RCV_NAK_VAL(regval)          (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB EP6 DETAIL INT EN: INT_RCV_NAK Bit Value */
#define USB_EP6_DETAIL_INT_EN_SPLIT_EP_HALTED              BIT(5)                                      /*!< Endpoint halted interrupt enable. */
#define USB_EP6_DETAIL_INT_EN_SPLIT_EP_HALTED_OFS          5U                                          /*!< USB EP6 DETAIL INT EN: SPLIT_EP_HALTED Bit Offset */
#define USB_EP6_DETAIL_INT_EN_SPLIT_EP_HALTED_VAL(regval)      (BIT(5) & ((uint32_t)(regval) << 5))        /*!< USB EP6 DETAIL INT EN: SPLIT_EP_HALTED Bit Value */
#define USB_EP6_DETAIL_INT_EN_RSVD_6_12                    BITS(6,12)
#define USB_EP6_DETAIL_INT_EN_ISO_OVERLEN_ERR              BIT(13)                                      /*!< Over-length error found in receive packet interrupt enable. */
#define USB_EP6_DETAIL_INT_EN_ISO_OVERLEN_ERR_OFS          13U                                          /*!< USB EP6 DETAIL INT EN: ISO_OVERLEN_ERR Bit Offset */
#define USB_EP6_DETAIL_INT_EN_ISO_OVERLEN_ERR_VAL(regval)      (BIT(13) & ((uint32_t)(regval) << 13))        /*!< USB EP6 DETAIL INT EN: ISO_OVERLEN_ERR Bit Value */
#define USB_EP6_DETAIL_INT_EN_ISO_TIMEOUT                  BIT(14)                                      /*!< Timeout error found in receive packet interrupt enable. */
#define USB_EP6_DETAIL_INT_EN_ISO_TIMEOUT_OFS              14U                                          /*!< USB EP6 DETAIL INT EN: ISO_TIMEOUT Bit Offset */
#define USB_EP6_DETAIL_INT_EN_ISO_TIMEOUT_VAL(regval)          (BIT(14) & ((uint32_t)(regval) << 14))        /*!< USB EP6 DETAIL INT EN: ISO_TIMEOUT Bit Value */
#define USB_EP6_DETAIL_INT_EN_ISO_LEN_ERR                  BIT(15)                                      /*!< Short packet error found in receive packet interrupt enable. */
#define USB_EP6_DETAIL_INT_EN_ISO_LEN_ERR_OFS              15U                                          /*!< USB EP6 DETAIL INT EN: ISO_LEN_ERR Bit Offset */
#define USB_EP6_DETAIL_INT_EN_ISO_LEN_ERR_VAL(regval)          (BIT(15) & ((uint32_t)(regval) << 15))        /*!< USB EP6 DETAIL INT EN: ISO_LEN_ERR Bit Value */
#define USB_EP6_DETAIL_INT_EN_ISO_OVRFLOW                  BIT(16)                                      /*!< More transaction request occurred interrupt enable. */
#define USB_EP6_DETAIL_INT_EN_ISO_OVRFLOW_OFS              16U                                          /*!< USB EP6 DETAIL INT EN: ISO_OVRFLOW Bit Offset */
#define USB_EP6_DETAIL_INT_EN_ISO_OVRFLOW_VAL(regval)          (BIT(16) & ((uint32_t)(regval) << 16))        /*!< USB EP6 DETAIL INT EN: ISO_OVRFLOW Bit Value */
#define USB_EP6_DETAIL_INT_EN_ISO_PID_ERR                  BIT(17)                                      /*!< PID error found in receive packet interrupt enable. */
#define USB_EP6_DETAIL_INT_EN_ISO_PID_ERR_OFS              17U                                          /*!< USB EP6 DETAIL INT EN: ISO_PID_ERR Bit Offset */
#define USB_EP6_DETAIL_INT_EN_ISO_PID_ERR_VAL(regval)          (BIT(17) & ((uint32_t)(regval) << 17))        /*!< USB EP6 DETAIL INT EN: ISO_PID_ERR Bit Value */
#define USB_EP6_DETAIL_INT_EN_ISO_DATA_ERR                 BIT(18)                                      /*!< CRC error found in receive packet interrupt enable. */
#define USB_EP6_DETAIL_INT_EN_ISO_DATA_ERR_OFS             18U                                          /*!< USB EP6 DETAIL INT EN: ISO_DATA_ERR Bit Offset */
#define USB_EP6_DETAIL_INT_EN_ISO_DATA_ERR_VAL(regval)         (BIT(18) & ((uint32_t)(regval) << 18))        /*!< USB EP6 DETAIL INT EN: ISO_DATA_ERR Bit Value */
#define USB_EP6_DETAIL_INT_EN_ISO_INSUFF_RX                BIT(19)                                      /*!< Insufficient OUT token received from host interrupt enable. */
#define USB_EP6_DETAIL_INT_EN_ISO_INSUFF_RX_OFS            19U                                          /*!< USB EP6 DETAIL INT EN: ISO_INSUFF_RX Bit Offset */
#define USB_EP6_DETAIL_INT_EN_ISO_INSUFF_RX_VAL(regval)        (BIT(19) & ((uint32_t)(regval) << 19))        /*!< USB EP6 DETAIL INT EN: ISO_INSUFF_RX Bit Value */
#define USB_EP6_DETAIL_INT_EN_SET_RX_PKTRDY                BIT(20)                                      /*!< Set RxPktRdy interrupt enable. */
#define USB_EP6_DETAIL_INT_EN_SET_RX_PKTRDY_OFS            20U                                          /*!< USB EP6 DETAIL INT EN: SET_RX_PKTRDY Bit Offset */
#define USB_EP6_DETAIL_INT_EN_SET_RX_PKTRDY_VAL(regval)        (BIT(20) & ((uint32_t)(regval) << 20))        /*!< USB EP6 DETAIL INT EN: SET_RX_PKTRDY Bit Value */
#define USB_EP6_DETAIL_INT_EN_RXFIFO_UNDERFLOW             BIT(21)                                      /*!< RX FIFO underflow interrupt enable. */
#define USB_EP6_DETAIL_INT_EN_RXFIFO_UNDERFLOW_OFS         21U                                          /*!< USB EP6 DETAIL INT EN: RXFIFO_UNDERFLOW Bit Offset */
#define USB_EP6_DETAIL_INT_EN_RXFIFO_UNDERFLOW_VAL(regval)     (BIT(21) & ((uint32_t)(regval) << 21))        /*!< USB EP6 DETAIL INT EN: RXFIFO_UNDERFLOW Bit Value */
#define USB_EP6_DETAIL_INT_EN_RSVD_22_22                   BIT(22)                                      /*!< Reserved */
#define USB_EP6_DETAIL_INT_EN_ISO_LESS_DATA                BIT(23)                                      /*!< TX data in FIFO is less than TXRX_MAX_NUM interrupt enable. */
#define USB_EP6_DETAIL_INT_EN_ISO_LESS_DATA_OFS            23U                                          /*!< USB EP6 DETAIL INT EN: ISO_LESS_DATA Bit Offset */
#define USB_EP6_DETAIL_INT_EN_ISO_LESS_DATA_VAL(regval)        (BIT(23) & ((uint32_t)(regval) << 23))        /*!< USB EP6 DETAIL INT EN: ISO_LESS_DATA Bit Value */
#define USB_EP6_DETAIL_INT_EN_ISO_INSUFF_TX                BIT(24)                                      /*!< Insufficient IN token received from host interrupt enable. */
#define USB_EP6_DETAIL_INT_EN_ISO_INSUFF_TX_OFS            24U                                          /*!< USB EP6 DETAIL INT EN: ISO_INSUFF_TX Bit Offset */
#define USB_EP6_DETAIL_INT_EN_ISO_INSUFF_TX_VAL(regval)        (BIT(24) & ((uint32_t)(regval) << 24))        /*!< USB EP6 DETAIL INT EN: ISO_INSUFF_TX Bit Value */
#define USB_EP6_DETAIL_INT_EN_INCOMP_TX                    BIT(25)                                      /*!< No response received interrupt enable. */
#define USB_EP6_DETAIL_INT_EN_INCOMP_TX_OFS                25U                                          /*!< USB EP6 DETAIL INT EN: INCOMP_TX Bit Offset */
#define USB_EP6_DETAIL_INT_EN_INCOMP_TX_VAL(regval)            (BIT(25) & ((uint32_t)(regval) << 25))        /*!< USB EP6 DETAIL INT EN: INCOMP_TX Bit Value */
#define USB_EP6_DETAIL_INT_EN_DATA_NOT_RDY                 BIT(26)                                      /*!< Data not ready when receive IN token interrupt enable. */
#define USB_EP6_DETAIL_INT_EN_DATA_NOT_RDY_OFS             26U                                          /*!< USB EP6 DETAIL INT EN: DATA_NOT_RDY Bit Offset */
#define USB_EP6_DETAIL_INT_EN_DATA_NOT_RDY_VAL(regval)         (BIT(26) & ((uint32_t)(regval) << 26))        /*!< USB EP6 DETAIL INT EN: DATA_NOT_RDY Bit Value */
#define USB_EP6_DETAIL_INT_EN_TXFIFO_OVRFLOW               BIT(27)                                      /*!< TX FIFO overflow interrupt enable. */
#define USB_EP6_DETAIL_INT_EN_TXFIFO_OVRFLOW_OFS           27U                                          /*!< USB EP6 DETAIL INT EN: TXFIFO_OVRFLOW Bit Offset */
#define USB_EP6_DETAIL_INT_EN_TXFIFO_OVRFLOW_VAL(regval)       (BIT(27) & ((uint32_t)(regval) << 27))        /*!< USB EP6 DETAIL INT EN: TXFIFO_OVRFLOW Bit Value */
#define USB_EP6_DETAIL_INT_EN_CLR_TX_PKTRDY                BIT(28)                                      /*!< Clear TxPktRdy interrupt enable. */
#define USB_EP6_DETAIL_INT_EN_CLR_TX_PKTRDY_OFS            28U                                          /*!< USB EP6 DETAIL INT EN: CLR_TX_PKTRDY Bit Offset */
#define USB_EP6_DETAIL_INT_EN_CLR_TX_PKTRDY_VAL(regval)        (BIT(28) & ((uint32_t)(regval) << 28))        /*!< USB EP6 DETAIL INT EN: CLR_TX_PKTRDY Bit Value */
#define USB_EP6_DETAIL_INT_EN_RSVD_29_31                   BITS(29,31)

 /* ===== USB IP_VERSION Register definition ===== */
#define USB_IP_VERSION_VERSION_NUM                  BITS(0,31)

 /* ===== USB IDMA IDMA_CHNL0_CTRL Register definition ===== */
#define USB_IDMA_IDMA_CHNL0_CTRL_DMA_EN                       BIT(0)                                      /*!< Enable IDMA of channel 0 */
#define USB_IDMA_IDMA_CHNL0_CTRL_DMA_EN_OFS                   0U                                          /*!< USB IDMA IDMA CHNL0 CTRL: DMA_EN Bit Offset */
#define USB_IDMA_IDMA_CHNL0_CTRL_DMA_EN_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB IDMA IDMA CHNL0 CTRL: DMA_EN Bit Value */
#define USB_IDMA_IDMA_CHNL0_CTRL_DMA_DIR                      BIT(1)                                      /*!< Channel n Direction.  - 1'b0: Write:DMA Write (RX endpoint) - 1'b1: Read:DMA Read (TX endpoint)  */
#define USB_IDMA_IDMA_CHNL0_CTRL_DMA_DIR_OFS                  1U                                          /*!< USB IDMA IDMA CHNL0 CTRL: DMA_DIR Bit Offset */
#define USB_IDMA_IDMA_CHNL0_CTRL_DMA_DIR_VAL(regval)              (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB IDMA IDMA CHNL0 CTRL: DMA_DIR Bit Value */
#define USB_IDMA_IDMA_CHNL0_CTRL_DMA_DIR_WRITE                     0x0UL                                     /*!< WRITE */
#define USB_IDMA_IDMA_CHNL0_CTRL_DMA_DIR_READ                      BIT(1)                                                   /*!< READ */

/**
  * \brief Check the USB_IDMA idma_chnl0_ctrl dma_dir bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid dma_dir bit.
  * \retval 1 This is a valid dma_dir bit.
  */
#define IS_USB_IDMA_IDMA_CHNL0_CTRL_DMA_DIR(regval)                (\
                                          ((regval) == USB_IDMA_IDMA_CHNL0_CTRL_DMA_DIR_WRITE               ) || \
                                          ((regval) == USB_IDMA_IDMA_CHNL0_CTRL_DMA_DIR_READ                )  \
                                                 )

#define USB_IDMA_IDMA_CHNL0_CTRL_DMA_MOD                      BIT(2)                                      /*!< Channel 0 DMA Mode. - 1'b0: Single packet mode - 1'b1: Multi packet mode */
#define USB_IDMA_IDMA_CHNL0_CTRL_DMA_MOD_OFS                  2U                                          /*!< USB IDMA IDMA CHNL0 CTRL: DMA_MOD Bit Offset */
#define USB_IDMA_IDMA_CHNL0_CTRL_DMA_MOD_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB IDMA IDMA CHNL0 CTRL: DMA_MOD Bit Value */
#define USB_IDMA_IDMA_CHNL0_CTRL_DMA_MOD_SINGLE                    0x0UL                                     /*!< SINGLE */
#define USB_IDMA_IDMA_CHNL0_CTRL_DMA_MOD_MULTI                     BIT(2)                                                   /*!< MULTI */

/**
  * \brief Check the USB_IDMA idma_chnl0_ctrl dma_mod bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid dma_mod bit.
  * \retval 1 This is a valid dma_mod bit.
  */
#define IS_USB_IDMA_IDMA_CHNL0_CTRL_DMA_MOD(regval)                (\
                                          ((regval) == USB_IDMA_IDMA_CHNL0_CTRL_DMA_MOD_SINGLE              ) || \
                                          ((regval) == USB_IDMA_IDMA_CHNL0_CTRL_DMA_MOD_MULTI               )  \
                                                 )

#define USB_IDMA_IDMA_CHNL0_CTRL_INT_EN                       BIT(3)                                      /*!< Channel 0 interrupt enable */
#define USB_IDMA_IDMA_CHNL0_CTRL_INT_EN_OFS                   3U                                          /*!< USB IDMA IDMA CHNL0 CTRL: INT_EN Bit Offset */
#define USB_IDMA_IDMA_CHNL0_CTRL_INT_EN_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB IDMA IDMA CHNL0 CTRL: INT_EN Bit Value */
#define USB_IDMA_IDMA_CHNL0_CTRL_EPN_SEL_MASK                 BITS(4,7)                                   /*!< USB IDMA IDMA CHNL0 CTRL: EPN_SEL Bit Mask */
#define USB_IDMA_IDMA_CHNL0_CTRL_EPN_SEL_OFS                  4U                                          /*!< USB IDMA IDMA CHNL0 CTRL: EPN_SEL Bit Offset */
#define USB_IDMA_IDMA_CHNL0_CTRL_EPN_SEL(regval)              (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< USB IDMA IDMA CHNL0 CTRL: EPN_SEL Bit Value */
#define USB_IDMA_IDMA_CHNL0_CTRL_BURST_MODE_MASK              BITS(8,11)                                   /*!< USB IDMA IDMA CHNL0 CTRL: BURST_MODE Bit Mask */
#define USB_IDMA_IDMA_CHNL0_CTRL_BURST_MODE_OFS               8U                                          /*!< USB IDMA IDMA CHNL0 CTRL: BURST_MODE Bit Offset */
#define USB_IDMA_IDMA_CHNL0_CTRL_BURST_MODE(regval)           (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< USB IDMA IDMA CHNL0 CTRL: BURST_MODE Bit Value */
#define USB_IDMA_IDMA_CHNL0_CTRL_RSVD_12_31                   BITS(12,31)

 /* ===== USB IDMA IDMA_CHNL0_START_ADDR_L Register definition ===== */
#define USB_IDMA_IDMA_CHNL0_START_ADDR_L_DMA_STR_ADDRL_MASK           BITS(0,31)                                   /*!< USB IDMA IDMA CHNL0 START ADDR L: DMA_STR_ADDRL Bit Mask */
#define USB_IDMA_IDMA_CHNL0_START_ADDR_L_DMA_STR_ADDRL_OFS            0U                                          /*!< USB IDMA IDMA CHNL0 START ADDR L: DMA_STR_ADDRL Bit Offset */
#define USB_IDMA_IDMA_CHNL0_START_ADDR_L_DMA_STR_ADDRL(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< USB IDMA IDMA CHNL0 START ADDR L: DMA_STR_ADDRL Bit Value */

 /* ===== USB IDMA IDMA_CHNL0_START_ADDR_H Register definition ===== */
#define USB_IDMA_IDMA_CHNL0_START_ADDR_H_DMA_STR_ADDRH_MASK           BITS(0,3)                                   /*!< USB IDMA IDMA CHNL0 START ADDR H: DMA_STR_ADDRH Bit Mask */
#define USB_IDMA_IDMA_CHNL0_START_ADDR_H_DMA_STR_ADDRH_OFS            0U                                          /*!< USB IDMA IDMA CHNL0 START ADDR H: DMA_STR_ADDRH Bit Offset */
#define USB_IDMA_IDMA_CHNL0_START_ADDR_H_DMA_STR_ADDRH(regval)        (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< USB IDMA IDMA CHNL0 START ADDR H: DMA_STR_ADDRH Bit Value */

 /* ===== USB IDMA DMA_CHNL0_COUNT Register definition ===== */
#define USB_IDMA_DMA_CHNL0_COUNT_NUM_MASK                     BITS(0,31)                                   /*!< USB IDMA DMA CHNL0 COUNT: NUM Bit Mask */
#define USB_IDMA_DMA_CHNL0_COUNT_NUM_OFS                      0U                                          /*!< USB IDMA DMA CHNL0 COUNT: NUM Bit Offset */
#define USB_IDMA_DMA_CHNL0_COUNT_NUM(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< USB IDMA DMA CHNL0 COUNT: NUM Bit Value */

 /* ===== USB IDMA DMA_CHNL0_INT_ST Register definition ===== */
#define USB_IDMA_DMA_CHNL0_INT_ST_INT_ST_MASK                  BITS(0,5)                                   /*!< USB IDMA DMA CHNL0 INT ST: INT_ST Bit Mask */
#define USB_IDMA_DMA_CHNL0_INT_ST_INT_ST_OFS                   0U                                          /*!< USB IDMA DMA CHNL0 INT ST: INT_ST Bit Offset */
#define USB_IDMA_DMA_CHNL0_INT_ST_INT_ST(regval)               (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< USB IDMA DMA CHNL0 INT ST: INT_ST Bit Value */

/**
  * \brief Check the USB_IDMA dma_chnl0_int_st int_st bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid int_st bits.
  * \retval 1 This is a valid int_st bits.
  */
#define IS_USB_IDMA_DMA_CHNL0_INT_ST_INT_ST(regval)                 (\
                                                 )

#define USB_IDMA_DMA_CHNL0_INT_ST_RSVD_6_31                    BITS(6,31)

 /* ===== USB IDMA DMA_CHNL0_INT_EN Register definition ===== */
#define USB_IDMA_DMA_CHNL0_INT_EN_INT_EN_MASK                  BITS(0,5)                                   /*!< USB IDMA DMA CHNL0 INT EN: INT_EN Bit Mask */
#define USB_IDMA_DMA_CHNL0_INT_EN_INT_EN_OFS                   0U                                          /*!< USB IDMA DMA CHNL0 INT EN: INT_EN Bit Offset */
#define USB_IDMA_DMA_CHNL0_INT_EN_INT_EN(regval)               (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< USB IDMA DMA CHNL0 INT EN: INT_EN Bit Value */
#define USB_IDMA_DMA_CHNL0_INT_EN_INT_EN_INTSTA0                    USB_IDMA_DMA_CHNL0_INT_EN_INT_EN(1)                                      /*!< INTSTA0 */
#define USB_IDMA_DMA_CHNL0_INT_EN_INT_EN_INTSTA1                    USB_IDMA_DMA_CHNL0_INT_EN_INT_EN(2)                                      /*!< INTSTA1 */
#define USB_IDMA_DMA_CHNL0_INT_EN_INT_EN_INTSTA2                    USB_IDMA_DMA_CHNL0_INT_EN_INT_EN(4)                                      /*!< INTSTA2 */
#define USB_IDMA_DMA_CHNL0_INT_EN_INT_EN_INTSTA3                    USB_IDMA_DMA_CHNL0_INT_EN_INT_EN(8)                                      /*!< INTSTA3 */
#define USB_IDMA_DMA_CHNL0_INT_EN_INT_EN_INTSTA4                    USB_IDMA_DMA_CHNL0_INT_EN_INT_EN(16)                                      /*!< INTSTA4 */
#define USB_IDMA_DMA_CHNL0_INT_EN_INT_EN_INTSTA5                    USB_IDMA_DMA_CHNL0_INT_EN_INT_EN(32)                                      /*!< INTSTA5 */

/**
  * \brief Check the USB_IDMA dma_chnl0_int_en int_en bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid int_en bits.
  * \retval 1 This is a valid int_en bits.
  */
#define IS_USB_IDMA_DMA_CHNL0_INT_EN_INT_EN(regval)                 (\
                                           ((regval) == USB_IDMA_DMA_CHNL0_INT_EN_INT_EN_INTSTA0             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL0_INT_EN_INT_EN_INTSTA1             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL0_INT_EN_INT_EN_INTSTA2             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL0_INT_EN_INT_EN_INTSTA3             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL0_INT_EN_INT_EN_INTSTA4             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL0_INT_EN_INT_EN_INTSTA5             )  \
                                                 )

#define USB_IDMA_DMA_CHNL0_INT_EN_RSVD_6_31                    BITS(6,31)

 /* ===== USB IDMA IDMA_CHNL1_CTRL Register definition ===== */
#define USB_IDMA_IDMA_CHNL1_CTRL_DMA_EN                       BIT(0)                                      /*!< Enable IDMA of channel 1 */
#define USB_IDMA_IDMA_CHNL1_CTRL_DMA_EN_OFS                   0U                                          /*!< USB IDMA IDMA CHNL1 CTRL: DMA_EN Bit Offset */
#define USB_IDMA_IDMA_CHNL1_CTRL_DMA_EN_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB IDMA IDMA CHNL1 CTRL: DMA_EN Bit Value */
#define USB_IDMA_IDMA_CHNL1_CTRL_DMA_DIR                      BIT(1)                                      /*!< Channel n Direction.  - 1'b0: Write:DMA Write (RX endpoint) - 1'b1: Read:DMA Read (TX endpoint)  */
#define USB_IDMA_IDMA_CHNL1_CTRL_DMA_DIR_OFS                  1U                                          /*!< USB IDMA IDMA CHNL1 CTRL: DMA_DIR Bit Offset */
#define USB_IDMA_IDMA_CHNL1_CTRL_DMA_DIR_VAL(regval)              (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB IDMA IDMA CHNL1 CTRL: DMA_DIR Bit Value */
#define USB_IDMA_IDMA_CHNL1_CTRL_DMA_DIR_WRITE                     0x0UL                                     /*!< WRITE */
#define USB_IDMA_IDMA_CHNL1_CTRL_DMA_DIR_READ                      BIT(1)                                                   /*!< READ */

/**
  * \brief Check the USB_IDMA idma_chnl1_ctrl dma_dir bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid dma_dir bit.
  * \retval 1 This is a valid dma_dir bit.
  */
#define IS_USB_IDMA_IDMA_CHNL1_CTRL_DMA_DIR(regval)                (\
                                          ((regval) == USB_IDMA_IDMA_CHNL1_CTRL_DMA_DIR_WRITE               ) || \
                                          ((regval) == USB_IDMA_IDMA_CHNL1_CTRL_DMA_DIR_READ                )  \
                                                 )

#define USB_IDMA_IDMA_CHNL1_CTRL_DMA_MOD                      BIT(2)                                      /*!< Channel 1 DMA Mode. - 1'b0: Single packet mode - 1'b1: Multi packet mode */
#define USB_IDMA_IDMA_CHNL1_CTRL_DMA_MOD_OFS                  2U                                          /*!< USB IDMA IDMA CHNL1 CTRL: DMA_MOD Bit Offset */
#define USB_IDMA_IDMA_CHNL1_CTRL_DMA_MOD_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB IDMA IDMA CHNL1 CTRL: DMA_MOD Bit Value */
#define USB_IDMA_IDMA_CHNL1_CTRL_DMA_MOD_SINGLE                    0x0UL                                     /*!< SINGLE */
#define USB_IDMA_IDMA_CHNL1_CTRL_DMA_MOD_MULTI                     BIT(2)                                                   /*!< MULTI */

/**
  * \brief Check the USB_IDMA idma_chnl1_ctrl dma_mod bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid dma_mod bit.
  * \retval 1 This is a valid dma_mod bit.
  */
#define IS_USB_IDMA_IDMA_CHNL1_CTRL_DMA_MOD(regval)                (\
                                          ((regval) == USB_IDMA_IDMA_CHNL1_CTRL_DMA_MOD_SINGLE              ) || \
                                          ((regval) == USB_IDMA_IDMA_CHNL1_CTRL_DMA_MOD_MULTI               )  \
                                                 )

#define USB_IDMA_IDMA_CHNL1_CTRL_INT_EN                       BIT(3)                                      /*!< Channel 1 interrupt enable */
#define USB_IDMA_IDMA_CHNL1_CTRL_INT_EN_OFS                   3U                                          /*!< USB IDMA IDMA CHNL1 CTRL: INT_EN Bit Offset */
#define USB_IDMA_IDMA_CHNL1_CTRL_INT_EN_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB IDMA IDMA CHNL1 CTRL: INT_EN Bit Value */
#define USB_IDMA_IDMA_CHNL1_CTRL_EPN_SEL_MASK                 BITS(4,7)                                   /*!< USB IDMA IDMA CHNL1 CTRL: EPN_SEL Bit Mask */
#define USB_IDMA_IDMA_CHNL1_CTRL_EPN_SEL_OFS                  4U                                          /*!< USB IDMA IDMA CHNL1 CTRL: EPN_SEL Bit Offset */
#define USB_IDMA_IDMA_CHNL1_CTRL_EPN_SEL(regval)              (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< USB IDMA IDMA CHNL1 CTRL: EPN_SEL Bit Value */
#define USB_IDMA_IDMA_CHNL1_CTRL_BURST_MODE_MASK              BITS(8,11)                                   /*!< USB IDMA IDMA CHNL1 CTRL: BURST_MODE Bit Mask */
#define USB_IDMA_IDMA_CHNL1_CTRL_BURST_MODE_OFS               8U                                          /*!< USB IDMA IDMA CHNL1 CTRL: BURST_MODE Bit Offset */
#define USB_IDMA_IDMA_CHNL1_CTRL_BURST_MODE(regval)           (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< USB IDMA IDMA CHNL1 CTRL: BURST_MODE Bit Value */
#define USB_IDMA_IDMA_CHNL1_CTRL_RSVD_12_31                   BITS(12,31)

 /* ===== USB IDMA IDMA_CHNL1_START_ADDR_L Register definition ===== */
#define USB_IDMA_IDMA_CHNL1_START_ADDR_L_DMA_STR_ADDRL_MASK           BITS(0,31)                                   /*!< USB IDMA IDMA CHNL1 START ADDR L: DMA_STR_ADDRL Bit Mask */
#define USB_IDMA_IDMA_CHNL1_START_ADDR_L_DMA_STR_ADDRL_OFS            0U                                          /*!< USB IDMA IDMA CHNL1 START ADDR L: DMA_STR_ADDRL Bit Offset */
#define USB_IDMA_IDMA_CHNL1_START_ADDR_L_DMA_STR_ADDRL(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< USB IDMA IDMA CHNL1 START ADDR L: DMA_STR_ADDRL Bit Value */

 /* ===== USB IDMA IDMA_CHNL1_START_ADDR_H Register definition ===== */
#define USB_IDMA_IDMA_CHNL1_START_ADDR_H_DMA_STR_ADDRH_MASK           BITS(0,3)                                   /*!< USB IDMA IDMA CHNL1 START ADDR H: DMA_STR_ADDRH Bit Mask */
#define USB_IDMA_IDMA_CHNL1_START_ADDR_H_DMA_STR_ADDRH_OFS            0U                                          /*!< USB IDMA IDMA CHNL1 START ADDR H: DMA_STR_ADDRH Bit Offset */
#define USB_IDMA_IDMA_CHNL1_START_ADDR_H_DMA_STR_ADDRH(regval)        (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< USB IDMA IDMA CHNL1 START ADDR H: DMA_STR_ADDRH Bit Value */

 /* ===== USB IDMA DMA_CHNL1_COUNT Register definition ===== */
#define USB_IDMA_DMA_CHNL1_COUNT_NUM_MASK                     BITS(0,31)                                   /*!< USB IDMA DMA CHNL1 COUNT: NUM Bit Mask */
#define USB_IDMA_DMA_CHNL1_COUNT_NUM_OFS                      0U                                          /*!< USB IDMA DMA CHNL1 COUNT: NUM Bit Offset */
#define USB_IDMA_DMA_CHNL1_COUNT_NUM(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< USB IDMA DMA CHNL1 COUNT: NUM Bit Value */

 /* ===== USB IDMA DMA_CHNL1_INT_ST Register definition ===== */
#define USB_IDMA_DMA_CHNL1_INT_ST_INT_ST_MASK                  BITS(0,5)                                   /*!< USB IDMA DMA CHNL1 INT ST: INT_ST Bit Mask */
#define USB_IDMA_DMA_CHNL1_INT_ST_INT_ST_OFS                   0U                                          /*!< USB IDMA DMA CHNL1 INT ST: INT_ST Bit Offset */
#define USB_IDMA_DMA_CHNL1_INT_ST_INT_ST(regval)               (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< USB IDMA DMA CHNL1 INT ST: INT_ST Bit Value */

/**
  * \brief Check the USB_IDMA dma_chnl1_int_st int_st bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid int_st bits.
  * \retval 1 This is a valid int_st bits.
  */
#define IS_USB_IDMA_DMA_CHNL1_INT_ST_INT_ST(regval)                 (\
                                                 )

#define USB_IDMA_DMA_CHNL1_INT_ST_RSVD_6_31                    BITS(6,31)

 /* ===== USB IDMA DMA_CHNL1_INT_EN Register definition ===== */
#define USB_IDMA_DMA_CHNL1_INT_EN_INT_EN_MASK                  BITS(0,5)                                   /*!< USB IDMA DMA CHNL1 INT EN: INT_EN Bit Mask */
#define USB_IDMA_DMA_CHNL1_INT_EN_INT_EN_OFS                   0U                                          /*!< USB IDMA DMA CHNL1 INT EN: INT_EN Bit Offset */
#define USB_IDMA_DMA_CHNL1_INT_EN_INT_EN(regval)               (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< USB IDMA DMA CHNL1 INT EN: INT_EN Bit Value */
#define USB_IDMA_DMA_CHNL1_INT_EN_INT_EN_INTSTA0                    USB_IDMA_DMA_CHNL1_INT_EN_INT_EN(1)                                      /*!< INTSTA0 */
#define USB_IDMA_DMA_CHNL1_INT_EN_INT_EN_INTSTA1                    USB_IDMA_DMA_CHNL1_INT_EN_INT_EN(2)                                      /*!< INTSTA1 */
#define USB_IDMA_DMA_CHNL1_INT_EN_INT_EN_INTSTA2                    USB_IDMA_DMA_CHNL1_INT_EN_INT_EN(4)                                      /*!< INTSTA2 */
#define USB_IDMA_DMA_CHNL1_INT_EN_INT_EN_INTSTA3                    USB_IDMA_DMA_CHNL1_INT_EN_INT_EN(8)                                      /*!< INTSTA3 */
#define USB_IDMA_DMA_CHNL1_INT_EN_INT_EN_INTSTA4                    USB_IDMA_DMA_CHNL1_INT_EN_INT_EN(16)                                      /*!< INTSTA4 */
#define USB_IDMA_DMA_CHNL1_INT_EN_INT_EN_INTSTA5                    USB_IDMA_DMA_CHNL1_INT_EN_INT_EN(32)                                      /*!< INTSTA5 */

/**
  * \brief Check the USB_IDMA dma_chnl1_int_en int_en bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid int_en bits.
  * \retval 1 This is a valid int_en bits.
  */
#define IS_USB_IDMA_DMA_CHNL1_INT_EN_INT_EN(regval)                 (\
                                           ((regval) == USB_IDMA_DMA_CHNL1_INT_EN_INT_EN_INTSTA0             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL1_INT_EN_INT_EN_INTSTA1             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL1_INT_EN_INT_EN_INTSTA2             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL1_INT_EN_INT_EN_INTSTA3             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL1_INT_EN_INT_EN_INTSTA4             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL1_INT_EN_INT_EN_INTSTA5             )  \
                                                 )

#define USB_IDMA_DMA_CHNL1_INT_EN_RSVD_6_31                    BITS(6,31)

 /* ===== USB IDMA IDMA_CHNL2_CTRL Register definition ===== */
#define USB_IDMA_IDMA_CHNL2_CTRL_DMA_EN                       BIT(0)                                      /*!< Enable IDMA of channel 2 */
#define USB_IDMA_IDMA_CHNL2_CTRL_DMA_EN_OFS                   0U                                          /*!< USB IDMA IDMA CHNL2 CTRL: DMA_EN Bit Offset */
#define USB_IDMA_IDMA_CHNL2_CTRL_DMA_EN_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB IDMA IDMA CHNL2 CTRL: DMA_EN Bit Value */
#define USB_IDMA_IDMA_CHNL2_CTRL_DMA_DIR                      BIT(1)                                      /*!< Channel n Direction.  - 1'b0: Write:DMA Write (RX endpoint) - 1'b1: Read:DMA Read (TX endpoint)  */
#define USB_IDMA_IDMA_CHNL2_CTRL_DMA_DIR_OFS                  1U                                          /*!< USB IDMA IDMA CHNL2 CTRL: DMA_DIR Bit Offset */
#define USB_IDMA_IDMA_CHNL2_CTRL_DMA_DIR_VAL(regval)              (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB IDMA IDMA CHNL2 CTRL: DMA_DIR Bit Value */
#define USB_IDMA_IDMA_CHNL2_CTRL_DMA_DIR_WRITE                     0x0UL                                     /*!< WRITE */
#define USB_IDMA_IDMA_CHNL2_CTRL_DMA_DIR_READ                      BIT(1)                                                   /*!< READ */

/**
  * \brief Check the USB_IDMA idma_chnl2_ctrl dma_dir bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid dma_dir bit.
  * \retval 1 This is a valid dma_dir bit.
  */
#define IS_USB_IDMA_IDMA_CHNL2_CTRL_DMA_DIR(regval)                (\
                                          ((regval) == USB_IDMA_IDMA_CHNL2_CTRL_DMA_DIR_WRITE               ) || \
                                          ((regval) == USB_IDMA_IDMA_CHNL2_CTRL_DMA_DIR_READ                )  \
                                                 )

#define USB_IDMA_IDMA_CHNL2_CTRL_DMA_MOD                      BIT(2)                                      /*!< Channel 2 DMA Mode. - 1'b0: Single packet mode - 1'b1: Multi packet mode */
#define USB_IDMA_IDMA_CHNL2_CTRL_DMA_MOD_OFS                  2U                                          /*!< USB IDMA IDMA CHNL2 CTRL: DMA_MOD Bit Offset */
#define USB_IDMA_IDMA_CHNL2_CTRL_DMA_MOD_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB IDMA IDMA CHNL2 CTRL: DMA_MOD Bit Value */
#define USB_IDMA_IDMA_CHNL2_CTRL_DMA_MOD_SINGLE                    0x0UL                                     /*!< SINGLE */
#define USB_IDMA_IDMA_CHNL2_CTRL_DMA_MOD_MULTI                     BIT(2)                                                   /*!< MULTI */

/**
  * \brief Check the USB_IDMA idma_chnl2_ctrl dma_mod bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid dma_mod bit.
  * \retval 1 This is a valid dma_mod bit.
  */
#define IS_USB_IDMA_IDMA_CHNL2_CTRL_DMA_MOD(regval)                (\
                                          ((regval) == USB_IDMA_IDMA_CHNL2_CTRL_DMA_MOD_SINGLE              ) || \
                                          ((regval) == USB_IDMA_IDMA_CHNL2_CTRL_DMA_MOD_MULTI               )  \
                                                 )

#define USB_IDMA_IDMA_CHNL2_CTRL_INT_EN                       BIT(3)                                      /*!< Channel 2 interrupt enable */
#define USB_IDMA_IDMA_CHNL2_CTRL_INT_EN_OFS                   3U                                          /*!< USB IDMA IDMA CHNL2 CTRL: INT_EN Bit Offset */
#define USB_IDMA_IDMA_CHNL2_CTRL_INT_EN_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB IDMA IDMA CHNL2 CTRL: INT_EN Bit Value */
#define USB_IDMA_IDMA_CHNL2_CTRL_EPN_SEL_MASK                 BITS(4,7)                                   /*!< USB IDMA IDMA CHNL2 CTRL: EPN_SEL Bit Mask */
#define USB_IDMA_IDMA_CHNL2_CTRL_EPN_SEL_OFS                  4U                                          /*!< USB IDMA IDMA CHNL2 CTRL: EPN_SEL Bit Offset */
#define USB_IDMA_IDMA_CHNL2_CTRL_EPN_SEL(regval)              (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< USB IDMA IDMA CHNL2 CTRL: EPN_SEL Bit Value */
#define USB_IDMA_IDMA_CHNL2_CTRL_BURST_MODE_MASK              BITS(8,11)                                   /*!< USB IDMA IDMA CHNL2 CTRL: BURST_MODE Bit Mask */
#define USB_IDMA_IDMA_CHNL2_CTRL_BURST_MODE_OFS               8U                                          /*!< USB IDMA IDMA CHNL2 CTRL: BURST_MODE Bit Offset */
#define USB_IDMA_IDMA_CHNL2_CTRL_BURST_MODE(regval)           (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< USB IDMA IDMA CHNL2 CTRL: BURST_MODE Bit Value */
#define USB_IDMA_IDMA_CHNL2_CTRL_RSVD_12_31                   BITS(12,31)

 /* ===== USB IDMA IDMA_CHNL2_START_ADDR_L Register definition ===== */
#define USB_IDMA_IDMA_CHNL2_START_ADDR_L_DMA_STR_ADDRL_MASK           BITS(0,31)                                   /*!< USB IDMA IDMA CHNL2 START ADDR L: DMA_STR_ADDRL Bit Mask */
#define USB_IDMA_IDMA_CHNL2_START_ADDR_L_DMA_STR_ADDRL_OFS            0U                                          /*!< USB IDMA IDMA CHNL2 START ADDR L: DMA_STR_ADDRL Bit Offset */
#define USB_IDMA_IDMA_CHNL2_START_ADDR_L_DMA_STR_ADDRL(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< USB IDMA IDMA CHNL2 START ADDR L: DMA_STR_ADDRL Bit Value */

 /* ===== USB IDMA IDMA_CHNL2_START_ADDR_H Register definition ===== */
#define USB_IDMA_IDMA_CHNL2_START_ADDR_H_DMA_STR_ADDRH_MASK           BITS(0,3)                                   /*!< USB IDMA IDMA CHNL2 START ADDR H: DMA_STR_ADDRH Bit Mask */
#define USB_IDMA_IDMA_CHNL2_START_ADDR_H_DMA_STR_ADDRH_OFS            0U                                          /*!< USB IDMA IDMA CHNL2 START ADDR H: DMA_STR_ADDRH Bit Offset */
#define USB_IDMA_IDMA_CHNL2_START_ADDR_H_DMA_STR_ADDRH(regval)        (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< USB IDMA IDMA CHNL2 START ADDR H: DMA_STR_ADDRH Bit Value */

 /* ===== USB IDMA DMA_CHNL2_COUNT Register definition ===== */
#define USB_IDMA_DMA_CHNL2_COUNT_NUM_MASK                     BITS(0,31)                                   /*!< USB IDMA DMA CHNL2 COUNT: NUM Bit Mask */
#define USB_IDMA_DMA_CHNL2_COUNT_NUM_OFS                      0U                                          /*!< USB IDMA DMA CHNL2 COUNT: NUM Bit Offset */
#define USB_IDMA_DMA_CHNL2_COUNT_NUM(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< USB IDMA DMA CHNL2 COUNT: NUM Bit Value */

 /* ===== USB IDMA DMA_CHNL2_INT_ST Register definition ===== */
#define USB_IDMA_DMA_CHNL2_INT_ST_INT_ST_MASK                  BITS(0,5)                                   /*!< USB IDMA DMA CHNL2 INT ST: INT_ST Bit Mask */
#define USB_IDMA_DMA_CHNL2_INT_ST_INT_ST_OFS                   0U                                          /*!< USB IDMA DMA CHNL2 INT ST: INT_ST Bit Offset */
#define USB_IDMA_DMA_CHNL2_INT_ST_INT_ST(regval)               (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< USB IDMA DMA CHNL2 INT ST: INT_ST Bit Value */

/**
  * \brief Check the USB_IDMA dma_chnl2_int_st int_st bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid int_st bits.
  * \retval 1 This is a valid int_st bits.
  */
#define IS_USB_IDMA_DMA_CHNL2_INT_ST_INT_ST(regval)                 (\
                                                 )

#define USB_IDMA_DMA_CHNL2_INT_ST_RSVD_6_31                    BITS(6,31)

 /* ===== USB IDMA DMA_CHNL2_INT_EN Register definition ===== */
#define USB_IDMA_DMA_CHNL2_INT_EN_INT_EN_MASK                  BITS(0,5)                                   /*!< USB IDMA DMA CHNL2 INT EN: INT_EN Bit Mask */
#define USB_IDMA_DMA_CHNL2_INT_EN_INT_EN_OFS                   0U                                          /*!< USB IDMA DMA CHNL2 INT EN: INT_EN Bit Offset */
#define USB_IDMA_DMA_CHNL2_INT_EN_INT_EN(regval)               (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< USB IDMA DMA CHNL2 INT EN: INT_EN Bit Value */
#define USB_IDMA_DMA_CHNL2_INT_EN_INT_EN_INTSTA0                    USB_IDMA_DMA_CHNL2_INT_EN_INT_EN(1)                                      /*!< INTSTA0 */
#define USB_IDMA_DMA_CHNL2_INT_EN_INT_EN_INTSTA1                    USB_IDMA_DMA_CHNL2_INT_EN_INT_EN(2)                                      /*!< INTSTA1 */
#define USB_IDMA_DMA_CHNL2_INT_EN_INT_EN_INTSTA2                    USB_IDMA_DMA_CHNL2_INT_EN_INT_EN(4)                                      /*!< INTSTA2 */
#define USB_IDMA_DMA_CHNL2_INT_EN_INT_EN_INTSTA3                    USB_IDMA_DMA_CHNL2_INT_EN_INT_EN(8)                                      /*!< INTSTA3 */
#define USB_IDMA_DMA_CHNL2_INT_EN_INT_EN_INTSTA4                    USB_IDMA_DMA_CHNL2_INT_EN_INT_EN(16)                                      /*!< INTSTA4 */
#define USB_IDMA_DMA_CHNL2_INT_EN_INT_EN_INTSTA5                    USB_IDMA_DMA_CHNL2_INT_EN_INT_EN(32)                                      /*!< INTSTA5 */

/**
  * \brief Check the USB_IDMA dma_chnl2_int_en int_en bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid int_en bits.
  * \retval 1 This is a valid int_en bits.
  */
#define IS_USB_IDMA_DMA_CHNL2_INT_EN_INT_EN(regval)                 (\
                                           ((regval) == USB_IDMA_DMA_CHNL2_INT_EN_INT_EN_INTSTA0             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL2_INT_EN_INT_EN_INTSTA1             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL2_INT_EN_INT_EN_INTSTA2             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL2_INT_EN_INT_EN_INTSTA3             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL2_INT_EN_INT_EN_INTSTA4             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL2_INT_EN_INT_EN_INTSTA5             )  \
                                                 )

#define USB_IDMA_DMA_CHNL2_INT_EN_RSVD_6_31                    BITS(6,31)

 /* ===== USB IDMA IDMA_CHNL3_CTRL Register definition ===== */
#define USB_IDMA_IDMA_CHNL3_CTRL_DMA_EN                       BIT(0)                                      /*!< Enable IDMA of channel 3 */
#define USB_IDMA_IDMA_CHNL3_CTRL_DMA_EN_OFS                   0U                                          /*!< USB IDMA IDMA CHNL3 CTRL: DMA_EN Bit Offset */
#define USB_IDMA_IDMA_CHNL3_CTRL_DMA_EN_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB IDMA IDMA CHNL3 CTRL: DMA_EN Bit Value */
#define USB_IDMA_IDMA_CHNL3_CTRL_DMA_DIR                      BIT(1)                                      /*!< Channel n Direction.  - 1'b0: Write:DMA Write (RX endpoint) - 1'b1: Read:DMA Read (TX endpoint)  */
#define USB_IDMA_IDMA_CHNL3_CTRL_DMA_DIR_OFS                  1U                                          /*!< USB IDMA IDMA CHNL3 CTRL: DMA_DIR Bit Offset */
#define USB_IDMA_IDMA_CHNL3_CTRL_DMA_DIR_VAL(regval)              (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB IDMA IDMA CHNL3 CTRL: DMA_DIR Bit Value */
#define USB_IDMA_IDMA_CHNL3_CTRL_DMA_DIR_WRITE                     0x0UL                                     /*!< WRITE */
#define USB_IDMA_IDMA_CHNL3_CTRL_DMA_DIR_READ                      BIT(1)                                                   /*!< READ */

/**
  * \brief Check the USB_IDMA idma_chnl3_ctrl dma_dir bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid dma_dir bit.
  * \retval 1 This is a valid dma_dir bit.
  */
#define IS_USB_IDMA_IDMA_CHNL3_CTRL_DMA_DIR(regval)                (\
                                          ((regval) == USB_IDMA_IDMA_CHNL3_CTRL_DMA_DIR_WRITE               ) || \
                                          ((regval) == USB_IDMA_IDMA_CHNL3_CTRL_DMA_DIR_READ                )  \
                                                 )

#define USB_IDMA_IDMA_CHNL3_CTRL_DMA_MOD                      BIT(2)                                      /*!< Channel 3 DMA Mode. - 1'b0: Single packet mode - 1'b1: Multi packet mode */
#define USB_IDMA_IDMA_CHNL3_CTRL_DMA_MOD_OFS                  2U                                          /*!< USB IDMA IDMA CHNL3 CTRL: DMA_MOD Bit Offset */
#define USB_IDMA_IDMA_CHNL3_CTRL_DMA_MOD_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB IDMA IDMA CHNL3 CTRL: DMA_MOD Bit Value */
#define USB_IDMA_IDMA_CHNL3_CTRL_DMA_MOD_SINGLE                    0x0UL                                     /*!< SINGLE */
#define USB_IDMA_IDMA_CHNL3_CTRL_DMA_MOD_MULTI                     BIT(2)                                                   /*!< MULTI */

/**
  * \brief Check the USB_IDMA idma_chnl3_ctrl dma_mod bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid dma_mod bit.
  * \retval 1 This is a valid dma_mod bit.
  */
#define IS_USB_IDMA_IDMA_CHNL3_CTRL_DMA_MOD(regval)                (\
                                          ((regval) == USB_IDMA_IDMA_CHNL3_CTRL_DMA_MOD_SINGLE              ) || \
                                          ((regval) == USB_IDMA_IDMA_CHNL3_CTRL_DMA_MOD_MULTI               )  \
                                                 )

#define USB_IDMA_IDMA_CHNL3_CTRL_INT_EN                       BIT(3)                                      /*!< Channel 3 interrupt enable */
#define USB_IDMA_IDMA_CHNL3_CTRL_INT_EN_OFS                   3U                                          /*!< USB IDMA IDMA CHNL3 CTRL: INT_EN Bit Offset */
#define USB_IDMA_IDMA_CHNL3_CTRL_INT_EN_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB IDMA IDMA CHNL3 CTRL: INT_EN Bit Value */
#define USB_IDMA_IDMA_CHNL3_CTRL_EPN_SEL_MASK                 BITS(4,7)                                   /*!< USB IDMA IDMA CHNL3 CTRL: EPN_SEL Bit Mask */
#define USB_IDMA_IDMA_CHNL3_CTRL_EPN_SEL_OFS                  4U                                          /*!< USB IDMA IDMA CHNL3 CTRL: EPN_SEL Bit Offset */
#define USB_IDMA_IDMA_CHNL3_CTRL_EPN_SEL(regval)              (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< USB IDMA IDMA CHNL3 CTRL: EPN_SEL Bit Value */
#define USB_IDMA_IDMA_CHNL3_CTRL_BURST_MODE_MASK              BITS(8,11)                                   /*!< USB IDMA IDMA CHNL3 CTRL: BURST_MODE Bit Mask */
#define USB_IDMA_IDMA_CHNL3_CTRL_BURST_MODE_OFS               8U                                          /*!< USB IDMA IDMA CHNL3 CTRL: BURST_MODE Bit Offset */
#define USB_IDMA_IDMA_CHNL3_CTRL_BURST_MODE(regval)           (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< USB IDMA IDMA CHNL3 CTRL: BURST_MODE Bit Value */
#define USB_IDMA_IDMA_CHNL3_CTRL_RSVD_12_31                   BITS(12,31)

 /* ===== USB IDMA IDMA_CHNL3_START_ADDR_L Register definition ===== */
#define USB_IDMA_IDMA_CHNL3_START_ADDR_L_DMA_STR_ADDRL_MASK           BITS(0,31)                                   /*!< USB IDMA IDMA CHNL3 START ADDR L: DMA_STR_ADDRL Bit Mask */
#define USB_IDMA_IDMA_CHNL3_START_ADDR_L_DMA_STR_ADDRL_OFS            0U                                          /*!< USB IDMA IDMA CHNL3 START ADDR L: DMA_STR_ADDRL Bit Offset */
#define USB_IDMA_IDMA_CHNL3_START_ADDR_L_DMA_STR_ADDRL(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< USB IDMA IDMA CHNL3 START ADDR L: DMA_STR_ADDRL Bit Value */

 /* ===== USB IDMA IDMA_CHNL3_START_ADDR_H Register definition ===== */
#define USB_IDMA_IDMA_CHNL3_START_ADDR_H_DMA_STR_ADDRH_MASK           BITS(0,3)                                   /*!< USB IDMA IDMA CHNL3 START ADDR H: DMA_STR_ADDRH Bit Mask */
#define USB_IDMA_IDMA_CHNL3_START_ADDR_H_DMA_STR_ADDRH_OFS            0U                                          /*!< USB IDMA IDMA CHNL3 START ADDR H: DMA_STR_ADDRH Bit Offset */
#define USB_IDMA_IDMA_CHNL3_START_ADDR_H_DMA_STR_ADDRH(regval)        (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< USB IDMA IDMA CHNL3 START ADDR H: DMA_STR_ADDRH Bit Value */

 /* ===== USB IDMA DMA_CHNL3_COUNT Register definition ===== */
#define USB_IDMA_DMA_CHNL3_COUNT_NUM_MASK                     BITS(0,31)                                   /*!< USB IDMA DMA CHNL3 COUNT: NUM Bit Mask */
#define USB_IDMA_DMA_CHNL3_COUNT_NUM_OFS                      0U                                          /*!< USB IDMA DMA CHNL3 COUNT: NUM Bit Offset */
#define USB_IDMA_DMA_CHNL3_COUNT_NUM(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< USB IDMA DMA CHNL3 COUNT: NUM Bit Value */

 /* ===== USB IDMA DMA_CHNL3_INT_ST Register definition ===== */
#define USB_IDMA_DMA_CHNL3_INT_ST_INT_ST_MASK                  BITS(0,5)                                   /*!< USB IDMA DMA CHNL3 INT ST: INT_ST Bit Mask */
#define USB_IDMA_DMA_CHNL3_INT_ST_INT_ST_OFS                   0U                                          /*!< USB IDMA DMA CHNL3 INT ST: INT_ST Bit Offset */
#define USB_IDMA_DMA_CHNL3_INT_ST_INT_ST(regval)               (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< USB IDMA DMA CHNL3 INT ST: INT_ST Bit Value */

/**
  * \brief Check the USB_IDMA dma_chnl3_int_st int_st bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid int_st bits.
  * \retval 1 This is a valid int_st bits.
  */
#define IS_USB_IDMA_DMA_CHNL3_INT_ST_INT_ST(regval)                 (\
                                                 )

#define USB_IDMA_DMA_CHNL3_INT_ST_RSVD_6_31                    BITS(6,31)

 /* ===== USB IDMA DMA_CHNL3_INT_EN Register definition ===== */
#define USB_IDMA_DMA_CHNL3_INT_EN_INT_EN_MASK                  BITS(0,5)                                   /*!< USB IDMA DMA CHNL3 INT EN: INT_EN Bit Mask */
#define USB_IDMA_DMA_CHNL3_INT_EN_INT_EN_OFS                   0U                                          /*!< USB IDMA DMA CHNL3 INT EN: INT_EN Bit Offset */
#define USB_IDMA_DMA_CHNL3_INT_EN_INT_EN(regval)               (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< USB IDMA DMA CHNL3 INT EN: INT_EN Bit Value */
#define USB_IDMA_DMA_CHNL3_INT_EN_INT_EN_INTSTA0                    USB_IDMA_DMA_CHNL3_INT_EN_INT_EN(1)                                      /*!< INTSTA0 */
#define USB_IDMA_DMA_CHNL3_INT_EN_INT_EN_INTSTA1                    USB_IDMA_DMA_CHNL3_INT_EN_INT_EN(2)                                      /*!< INTSTA1 */
#define USB_IDMA_DMA_CHNL3_INT_EN_INT_EN_INTSTA2                    USB_IDMA_DMA_CHNL3_INT_EN_INT_EN(4)                                      /*!< INTSTA2 */
#define USB_IDMA_DMA_CHNL3_INT_EN_INT_EN_INTSTA3                    USB_IDMA_DMA_CHNL3_INT_EN_INT_EN(8)                                      /*!< INTSTA3 */
#define USB_IDMA_DMA_CHNL3_INT_EN_INT_EN_INTSTA4                    USB_IDMA_DMA_CHNL3_INT_EN_INT_EN(16)                                      /*!< INTSTA4 */
#define USB_IDMA_DMA_CHNL3_INT_EN_INT_EN_INTSTA5                    USB_IDMA_DMA_CHNL3_INT_EN_INT_EN(32)                                      /*!< INTSTA5 */

/**
  * \brief Check the USB_IDMA dma_chnl3_int_en int_en bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid int_en bits.
  * \retval 1 This is a valid int_en bits.
  */
#define IS_USB_IDMA_DMA_CHNL3_INT_EN_INT_EN(regval)                 (\
                                           ((regval) == USB_IDMA_DMA_CHNL3_INT_EN_INT_EN_INTSTA0             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL3_INT_EN_INT_EN_INTSTA1             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL3_INT_EN_INT_EN_INTSTA2             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL3_INT_EN_INT_EN_INTSTA3             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL3_INT_EN_INT_EN_INTSTA4             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL3_INT_EN_INT_EN_INTSTA5             )  \
                                                 )

#define USB_IDMA_DMA_CHNL3_INT_EN_RSVD_6_31                    BITS(6,31)

 /* ===== USB IDMA IDMA_CHNL4_CTRL Register definition ===== */
#define USB_IDMA_IDMA_CHNL4_CTRL_DMA_EN                       BIT(0)                                      /*!< Enable IDMA of channel 4 */
#define USB_IDMA_IDMA_CHNL4_CTRL_DMA_EN_OFS                   0U                                          /*!< USB IDMA IDMA CHNL4 CTRL: DMA_EN Bit Offset */
#define USB_IDMA_IDMA_CHNL4_CTRL_DMA_EN_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB IDMA IDMA CHNL4 CTRL: DMA_EN Bit Value */
#define USB_IDMA_IDMA_CHNL4_CTRL_DMA_DIR                      BIT(1)                                      /*!< Channel n Direction.  - 1'b0: Write:DMA Write (RX endpoint) - 1'b1: Read:DMA Read (TX endpoint)  */
#define USB_IDMA_IDMA_CHNL4_CTRL_DMA_DIR_OFS                  1U                                          /*!< USB IDMA IDMA CHNL4 CTRL: DMA_DIR Bit Offset */
#define USB_IDMA_IDMA_CHNL4_CTRL_DMA_DIR_VAL(regval)              (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB IDMA IDMA CHNL4 CTRL: DMA_DIR Bit Value */
#define USB_IDMA_IDMA_CHNL4_CTRL_DMA_DIR_WRITE                     0x0UL                                     /*!< WRITE */
#define USB_IDMA_IDMA_CHNL4_CTRL_DMA_DIR_READ                      BIT(1)                                                   /*!< READ */

/**
  * \brief Check the USB_IDMA idma_chnl4_ctrl dma_dir bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid dma_dir bit.
  * \retval 1 This is a valid dma_dir bit.
  */
#define IS_USB_IDMA_IDMA_CHNL4_CTRL_DMA_DIR(regval)                (\
                                          ((regval) == USB_IDMA_IDMA_CHNL4_CTRL_DMA_DIR_WRITE               ) || \
                                          ((regval) == USB_IDMA_IDMA_CHNL4_CTRL_DMA_DIR_READ                )  \
                                                 )

#define USB_IDMA_IDMA_CHNL4_CTRL_DMA_MOD                      BIT(2)                                      /*!< Channel 4 DMA Mode. - 1'b0: Single packet mode - 1'b1: Multi packet mode */
#define USB_IDMA_IDMA_CHNL4_CTRL_DMA_MOD_OFS                  2U                                          /*!< USB IDMA IDMA CHNL4 CTRL: DMA_MOD Bit Offset */
#define USB_IDMA_IDMA_CHNL4_CTRL_DMA_MOD_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB IDMA IDMA CHNL4 CTRL: DMA_MOD Bit Value */
#define USB_IDMA_IDMA_CHNL4_CTRL_DMA_MOD_SINGLE                    0x0UL                                     /*!< SINGLE */
#define USB_IDMA_IDMA_CHNL4_CTRL_DMA_MOD_MULTI                     BIT(2)                                                   /*!< MULTI */

/**
  * \brief Check the USB_IDMA idma_chnl4_ctrl dma_mod bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid dma_mod bit.
  * \retval 1 This is a valid dma_mod bit.
  */
#define IS_USB_IDMA_IDMA_CHNL4_CTRL_DMA_MOD(regval)                (\
                                          ((regval) == USB_IDMA_IDMA_CHNL4_CTRL_DMA_MOD_SINGLE              ) || \
                                          ((regval) == USB_IDMA_IDMA_CHNL4_CTRL_DMA_MOD_MULTI               )  \
                                                 )

#define USB_IDMA_IDMA_CHNL4_CTRL_INT_EN                       BIT(3)                                      /*!< Channel 4 interrupt enable */
#define USB_IDMA_IDMA_CHNL4_CTRL_INT_EN_OFS                   3U                                          /*!< USB IDMA IDMA CHNL4 CTRL: INT_EN Bit Offset */
#define USB_IDMA_IDMA_CHNL4_CTRL_INT_EN_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB IDMA IDMA CHNL4 CTRL: INT_EN Bit Value */
#define USB_IDMA_IDMA_CHNL4_CTRL_EPN_SEL_MASK                 BITS(4,7)                                   /*!< USB IDMA IDMA CHNL4 CTRL: EPN_SEL Bit Mask */
#define USB_IDMA_IDMA_CHNL4_CTRL_EPN_SEL_OFS                  4U                                          /*!< USB IDMA IDMA CHNL4 CTRL: EPN_SEL Bit Offset */
#define USB_IDMA_IDMA_CHNL4_CTRL_EPN_SEL(regval)              (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< USB IDMA IDMA CHNL4 CTRL: EPN_SEL Bit Value */
#define USB_IDMA_IDMA_CHNL4_CTRL_BURST_MODE_MASK              BITS(8,11)                                   /*!< USB IDMA IDMA CHNL4 CTRL: BURST_MODE Bit Mask */
#define USB_IDMA_IDMA_CHNL4_CTRL_BURST_MODE_OFS               8U                                          /*!< USB IDMA IDMA CHNL4 CTRL: BURST_MODE Bit Offset */
#define USB_IDMA_IDMA_CHNL4_CTRL_BURST_MODE(regval)           (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< USB IDMA IDMA CHNL4 CTRL: BURST_MODE Bit Value */
#define USB_IDMA_IDMA_CHNL4_CTRL_RSVD_12_31                   BITS(12,31)

 /* ===== USB IDMA IDMA_CHNL4_START_ADDR_L Register definition ===== */
#define USB_IDMA_IDMA_CHNL4_START_ADDR_L_DMA_STR_ADDRL_MASK           BITS(0,31)                                   /*!< USB IDMA IDMA CHNL4 START ADDR L: DMA_STR_ADDRL Bit Mask */
#define USB_IDMA_IDMA_CHNL4_START_ADDR_L_DMA_STR_ADDRL_OFS            0U                                          /*!< USB IDMA IDMA CHNL4 START ADDR L: DMA_STR_ADDRL Bit Offset */
#define USB_IDMA_IDMA_CHNL4_START_ADDR_L_DMA_STR_ADDRL(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< USB IDMA IDMA CHNL4 START ADDR L: DMA_STR_ADDRL Bit Value */

 /* ===== USB IDMA IDMA_CHNL4_START_ADDR_H Register definition ===== */
#define USB_IDMA_IDMA_CHNL4_START_ADDR_H_DMA_STR_ADDRH_MASK           BITS(0,3)                                   /*!< USB IDMA IDMA CHNL4 START ADDR H: DMA_STR_ADDRH Bit Mask */
#define USB_IDMA_IDMA_CHNL4_START_ADDR_H_DMA_STR_ADDRH_OFS            0U                                          /*!< USB IDMA IDMA CHNL4 START ADDR H: DMA_STR_ADDRH Bit Offset */
#define USB_IDMA_IDMA_CHNL4_START_ADDR_H_DMA_STR_ADDRH(regval)        (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< USB IDMA IDMA CHNL4 START ADDR H: DMA_STR_ADDRH Bit Value */

 /* ===== USB IDMA DMA_CHNL4_COUNT Register definition ===== */
#define USB_IDMA_DMA_CHNL4_COUNT_NUM_MASK                     BITS(0,31)                                   /*!< USB IDMA DMA CHNL4 COUNT: NUM Bit Mask */
#define USB_IDMA_DMA_CHNL4_COUNT_NUM_OFS                      0U                                          /*!< USB IDMA DMA CHNL4 COUNT: NUM Bit Offset */
#define USB_IDMA_DMA_CHNL4_COUNT_NUM(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< USB IDMA DMA CHNL4 COUNT: NUM Bit Value */

 /* ===== USB IDMA DMA_CHNL4_INT_ST Register definition ===== */
#define USB_IDMA_DMA_CHNL4_INT_ST_INT_ST_MASK                  BITS(0,5)                                   /*!< USB IDMA DMA CHNL4 INT ST: INT_ST Bit Mask */
#define USB_IDMA_DMA_CHNL4_INT_ST_INT_ST_OFS                   0U                                          /*!< USB IDMA DMA CHNL4 INT ST: INT_ST Bit Offset */
#define USB_IDMA_DMA_CHNL4_INT_ST_INT_ST(regval)               (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< USB IDMA DMA CHNL4 INT ST: INT_ST Bit Value */

/**
  * \brief Check the USB_IDMA dma_chnl4_int_st int_st bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid int_st bits.
  * \retval 1 This is a valid int_st bits.
  */
#define IS_USB_IDMA_DMA_CHNL4_INT_ST_INT_ST(regval)                 (\
                                                 )

#define USB_IDMA_DMA_CHNL4_INT_ST_RSVD_6_31                    BITS(6,31)

 /* ===== USB IDMA DMA_CHNL4_INT_EN Register definition ===== */
#define USB_IDMA_DMA_CHNL4_INT_EN_INT_EN_MASK                  BITS(0,5)                                   /*!< USB IDMA DMA CHNL4 INT EN: INT_EN Bit Mask */
#define USB_IDMA_DMA_CHNL4_INT_EN_INT_EN_OFS                   0U                                          /*!< USB IDMA DMA CHNL4 INT EN: INT_EN Bit Offset */
#define USB_IDMA_DMA_CHNL4_INT_EN_INT_EN(regval)               (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< USB IDMA DMA CHNL4 INT EN: INT_EN Bit Value */
#define USB_IDMA_DMA_CHNL4_INT_EN_INT_EN_INTSTA0                    USB_IDMA_DMA_CHNL4_INT_EN_INT_EN(1)                                      /*!< INTSTA0 */
#define USB_IDMA_DMA_CHNL4_INT_EN_INT_EN_INTSTA1                    USB_IDMA_DMA_CHNL4_INT_EN_INT_EN(2)                                      /*!< INTSTA1 */
#define USB_IDMA_DMA_CHNL4_INT_EN_INT_EN_INTSTA2                    USB_IDMA_DMA_CHNL4_INT_EN_INT_EN(4)                                      /*!< INTSTA2 */
#define USB_IDMA_DMA_CHNL4_INT_EN_INT_EN_INTSTA3                    USB_IDMA_DMA_CHNL4_INT_EN_INT_EN(8)                                      /*!< INTSTA3 */
#define USB_IDMA_DMA_CHNL4_INT_EN_INT_EN_INTSTA4                    USB_IDMA_DMA_CHNL4_INT_EN_INT_EN(16)                                      /*!< INTSTA4 */
#define USB_IDMA_DMA_CHNL4_INT_EN_INT_EN_INTSTA5                    USB_IDMA_DMA_CHNL4_INT_EN_INT_EN(32)                                      /*!< INTSTA5 */

/**
  * \brief Check the USB_IDMA dma_chnl4_int_en int_en bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid int_en bits.
  * \retval 1 This is a valid int_en bits.
  */
#define IS_USB_IDMA_DMA_CHNL4_INT_EN_INT_EN(regval)                 (\
                                           ((regval) == USB_IDMA_DMA_CHNL4_INT_EN_INT_EN_INTSTA0             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL4_INT_EN_INT_EN_INTSTA1             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL4_INT_EN_INT_EN_INTSTA2             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL4_INT_EN_INT_EN_INTSTA3             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL4_INT_EN_INT_EN_INTSTA4             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL4_INT_EN_INT_EN_INTSTA5             )  \
                                                 )

#define USB_IDMA_DMA_CHNL4_INT_EN_RSVD_6_31                    BITS(6,31)

 /* ===== USB IDMA IDMA_CHNL5_CTRL Register definition ===== */
#define USB_IDMA_IDMA_CHNL5_CTRL_DMA_EN                       BIT(0)                                      /*!< Enable IDMA of channel 5 */
#define USB_IDMA_IDMA_CHNL5_CTRL_DMA_EN_OFS                   0U                                          /*!< USB IDMA IDMA CHNL5 CTRL: DMA_EN Bit Offset */
#define USB_IDMA_IDMA_CHNL5_CTRL_DMA_EN_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB IDMA IDMA CHNL5 CTRL: DMA_EN Bit Value */
#define USB_IDMA_IDMA_CHNL5_CTRL_DMA_DIR                      BIT(1)                                      /*!< Channel n Direction.  - 1'b0: Write:DMA Write (RX endpoint) - 1'b1: Read:DMA Read (TX endpoint)  */
#define USB_IDMA_IDMA_CHNL5_CTRL_DMA_DIR_OFS                  1U                                          /*!< USB IDMA IDMA CHNL5 CTRL: DMA_DIR Bit Offset */
#define USB_IDMA_IDMA_CHNL5_CTRL_DMA_DIR_VAL(regval)              (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB IDMA IDMA CHNL5 CTRL: DMA_DIR Bit Value */
#define USB_IDMA_IDMA_CHNL5_CTRL_DMA_DIR_WRITE                     0x0UL                                     /*!< WRITE */
#define USB_IDMA_IDMA_CHNL5_CTRL_DMA_DIR_READ                      BIT(1)                                                   /*!< READ */

/**
  * \brief Check the USB_IDMA idma_chnl5_ctrl dma_dir bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid dma_dir bit.
  * \retval 1 This is a valid dma_dir bit.
  */
#define IS_USB_IDMA_IDMA_CHNL5_CTRL_DMA_DIR(regval)                (\
                                          ((regval) == USB_IDMA_IDMA_CHNL5_CTRL_DMA_DIR_WRITE               ) || \
                                          ((regval) == USB_IDMA_IDMA_CHNL5_CTRL_DMA_DIR_READ                )  \
                                                 )

#define USB_IDMA_IDMA_CHNL5_CTRL_DMA_MOD                      BIT(2)                                      /*!< Channel 5 DMA Mode. - 1'b0: Single packet mode - 1'b1: Multi packet mode */
#define USB_IDMA_IDMA_CHNL5_CTRL_DMA_MOD_OFS                  2U                                          /*!< USB IDMA IDMA CHNL5 CTRL: DMA_MOD Bit Offset */
#define USB_IDMA_IDMA_CHNL5_CTRL_DMA_MOD_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB IDMA IDMA CHNL5 CTRL: DMA_MOD Bit Value */
#define USB_IDMA_IDMA_CHNL5_CTRL_DMA_MOD_SINGLE                    0x0UL                                     /*!< SINGLE */
#define USB_IDMA_IDMA_CHNL5_CTRL_DMA_MOD_MULTI                     BIT(2)                                                   /*!< MULTI */

/**
  * \brief Check the USB_IDMA idma_chnl5_ctrl dma_mod bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid dma_mod bit.
  * \retval 1 This is a valid dma_mod bit.
  */
#define IS_USB_IDMA_IDMA_CHNL5_CTRL_DMA_MOD(regval)                (\
                                          ((regval) == USB_IDMA_IDMA_CHNL5_CTRL_DMA_MOD_SINGLE              ) || \
                                          ((regval) == USB_IDMA_IDMA_CHNL5_CTRL_DMA_MOD_MULTI               )  \
                                                 )

#define USB_IDMA_IDMA_CHNL5_CTRL_INT_EN                       BIT(3)                                      /*!< Channel 5 interrupt enable */
#define USB_IDMA_IDMA_CHNL5_CTRL_INT_EN_OFS                   3U                                          /*!< USB IDMA IDMA CHNL5 CTRL: INT_EN Bit Offset */
#define USB_IDMA_IDMA_CHNL5_CTRL_INT_EN_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB IDMA IDMA CHNL5 CTRL: INT_EN Bit Value */
#define USB_IDMA_IDMA_CHNL5_CTRL_EPN_SEL_MASK                 BITS(4,7)                                   /*!< USB IDMA IDMA CHNL5 CTRL: EPN_SEL Bit Mask */
#define USB_IDMA_IDMA_CHNL5_CTRL_EPN_SEL_OFS                  4U                                          /*!< USB IDMA IDMA CHNL5 CTRL: EPN_SEL Bit Offset */
#define USB_IDMA_IDMA_CHNL5_CTRL_EPN_SEL(regval)              (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< USB IDMA IDMA CHNL5 CTRL: EPN_SEL Bit Value */
#define USB_IDMA_IDMA_CHNL5_CTRL_BURST_MODE_MASK              BITS(8,11)                                   /*!< USB IDMA IDMA CHNL5 CTRL: BURST_MODE Bit Mask */
#define USB_IDMA_IDMA_CHNL5_CTRL_BURST_MODE_OFS               8U                                          /*!< USB IDMA IDMA CHNL5 CTRL: BURST_MODE Bit Offset */
#define USB_IDMA_IDMA_CHNL5_CTRL_BURST_MODE(regval)           (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< USB IDMA IDMA CHNL5 CTRL: BURST_MODE Bit Value */
#define USB_IDMA_IDMA_CHNL5_CTRL_RSVD_12_31                   BITS(12,31)

 /* ===== USB IDMA IDMA_CHNL5_START_ADDR_L Register definition ===== */
#define USB_IDMA_IDMA_CHNL5_START_ADDR_L_DMA_STR_ADDRL_MASK           BITS(0,31)                                   /*!< USB IDMA IDMA CHNL5 START ADDR L: DMA_STR_ADDRL Bit Mask */
#define USB_IDMA_IDMA_CHNL5_START_ADDR_L_DMA_STR_ADDRL_OFS            0U                                          /*!< USB IDMA IDMA CHNL5 START ADDR L: DMA_STR_ADDRL Bit Offset */
#define USB_IDMA_IDMA_CHNL5_START_ADDR_L_DMA_STR_ADDRL(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< USB IDMA IDMA CHNL5 START ADDR L: DMA_STR_ADDRL Bit Value */

 /* ===== USB IDMA IDMA_CHNL5_START_ADDR_H Register definition ===== */
#define USB_IDMA_IDMA_CHNL5_START_ADDR_H_DMA_STR_ADDRH_MASK           BITS(0,3)                                   /*!< USB IDMA IDMA CHNL5 START ADDR H: DMA_STR_ADDRH Bit Mask */
#define USB_IDMA_IDMA_CHNL5_START_ADDR_H_DMA_STR_ADDRH_OFS            0U                                          /*!< USB IDMA IDMA CHNL5 START ADDR H: DMA_STR_ADDRH Bit Offset */
#define USB_IDMA_IDMA_CHNL5_START_ADDR_H_DMA_STR_ADDRH(regval)        (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< USB IDMA IDMA CHNL5 START ADDR H: DMA_STR_ADDRH Bit Value */

 /* ===== USB IDMA DMA_CHNL5_COUNT Register definition ===== */
#define USB_IDMA_DMA_CHNL5_COUNT_NUM_MASK                     BITS(0,31)                                   /*!< USB IDMA DMA CHNL5 COUNT: NUM Bit Mask */
#define USB_IDMA_DMA_CHNL5_COUNT_NUM_OFS                      0U                                          /*!< USB IDMA DMA CHNL5 COUNT: NUM Bit Offset */
#define USB_IDMA_DMA_CHNL5_COUNT_NUM(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< USB IDMA DMA CHNL5 COUNT: NUM Bit Value */

 /* ===== USB IDMA DMA_CHNL5_INT_ST Register definition ===== */
#define USB_IDMA_DMA_CHNL5_INT_ST_INT_ST_MASK                  BITS(0,5)                                   /*!< USB IDMA DMA CHNL5 INT ST: INT_ST Bit Mask */
#define USB_IDMA_DMA_CHNL5_INT_ST_INT_ST_OFS                   0U                                          /*!< USB IDMA DMA CHNL5 INT ST: INT_ST Bit Offset */
#define USB_IDMA_DMA_CHNL5_INT_ST_INT_ST(regval)               (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< USB IDMA DMA CHNL5 INT ST: INT_ST Bit Value */

/**
  * \brief Check the USB_IDMA dma_chnl5_int_st int_st bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid int_st bits.
  * \retval 1 This is a valid int_st bits.
  */
#define IS_USB_IDMA_DMA_CHNL5_INT_ST_INT_ST(regval)                 (\
                                                 )

#define USB_IDMA_DMA_CHNL5_INT_ST_RSVD_6_31                    BITS(6,31)

 /* ===== USB IDMA DMA_CHNL5_INT_EN Register definition ===== */
#define USB_IDMA_DMA_CHNL5_INT_EN_INT_EN_MASK                  BITS(0,5)                                   /*!< USB IDMA DMA CHNL5 INT EN: INT_EN Bit Mask */
#define USB_IDMA_DMA_CHNL5_INT_EN_INT_EN_OFS                   0U                                          /*!< USB IDMA DMA CHNL5 INT EN: INT_EN Bit Offset */
#define USB_IDMA_DMA_CHNL5_INT_EN_INT_EN(regval)               (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< USB IDMA DMA CHNL5 INT EN: INT_EN Bit Value */
#define USB_IDMA_DMA_CHNL5_INT_EN_INT_EN_INTSTA0                    USB_IDMA_DMA_CHNL5_INT_EN_INT_EN(1)                                      /*!< INTSTA0 */
#define USB_IDMA_DMA_CHNL5_INT_EN_INT_EN_INTSTA1                    USB_IDMA_DMA_CHNL5_INT_EN_INT_EN(2)                                      /*!< INTSTA1 */
#define USB_IDMA_DMA_CHNL5_INT_EN_INT_EN_INTSTA2                    USB_IDMA_DMA_CHNL5_INT_EN_INT_EN(4)                                      /*!< INTSTA2 */
#define USB_IDMA_DMA_CHNL5_INT_EN_INT_EN_INTSTA3                    USB_IDMA_DMA_CHNL5_INT_EN_INT_EN(8)                                      /*!< INTSTA3 */
#define USB_IDMA_DMA_CHNL5_INT_EN_INT_EN_INTSTA4                    USB_IDMA_DMA_CHNL5_INT_EN_INT_EN(16)                                      /*!< INTSTA4 */
#define USB_IDMA_DMA_CHNL5_INT_EN_INT_EN_INTSTA5                    USB_IDMA_DMA_CHNL5_INT_EN_INT_EN(32)                                      /*!< INTSTA5 */

/**
  * \brief Check the USB_IDMA dma_chnl5_int_en int_en bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid int_en bits.
  * \retval 1 This is a valid int_en bits.
  */
#define IS_USB_IDMA_DMA_CHNL5_INT_EN_INT_EN(regval)                 (\
                                           ((regval) == USB_IDMA_DMA_CHNL5_INT_EN_INT_EN_INTSTA0             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL5_INT_EN_INT_EN_INTSTA1             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL5_INT_EN_INT_EN_INTSTA2             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL5_INT_EN_INT_EN_INTSTA3             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL5_INT_EN_INT_EN_INTSTA4             ) || \
                                           ((regval) == USB_IDMA_DMA_CHNL5_INT_EN_INT_EN_INTSTA5             )  \
                                                 )

#define USB_IDMA_DMA_CHNL5_INT_EN_RSVD_6_31                    BITS(6,31)

 /* ===== USB IDMA DMA_TIMEOUT Register definition ===== */
#define USB_IDMA_DMA_TIMEOUT_TIMOUT_MASK                  BITS(0,31)                                   /*!< USB IDMA DMA TIMEOUT: TIMOUT Bit Mask */
#define USB_IDMA_DMA_TIMEOUT_TIMOUT_OFS                   0U                                          /*!< USB IDMA DMA TIMEOUT: TIMOUT Bit Offset */
#define USB_IDMA_DMA_TIMEOUT_TIMOUT(regval)               (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< USB IDMA DMA TIMEOUT: TIMOUT Bit Value */

 /* ===== USB IDMA DMA_CHNL_INT_ST Register definition ===== */
#define USB_IDMA_DMA_CHNL_INT_ST_CHNL0_INT                    BIT(0)                                      /*!< Channel 0 interrupt */
#define USB_IDMA_DMA_CHNL_INT_ST_CHNL0_INT_OFS                0U                                          /*!< USB IDMA DMA CHNL INT ST: CHNL0_INT Bit Offset */
#define USB_IDMA_DMA_CHNL_INT_ST_CHNL0_INT_VAL(regval)            (BIT(0) & ((uint32_t)(regval) << 0))        /*!< USB IDMA DMA CHNL INT ST: CHNL0_INT Bit Value */
#define USB_IDMA_DMA_CHNL_INT_ST_CHNL1_INT                    BIT(1)                                      /*!< Channel 1 interrupt */
#define USB_IDMA_DMA_CHNL_INT_ST_CHNL1_INT_OFS                1U                                          /*!< USB IDMA DMA CHNL INT ST: CHNL1_INT Bit Offset */
#define USB_IDMA_DMA_CHNL_INT_ST_CHNL1_INT_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< USB IDMA DMA CHNL INT ST: CHNL1_INT Bit Value */
#define USB_IDMA_DMA_CHNL_INT_ST_CHNL2_INT                    BIT(2)                                      /*!< Channel 2 interrupt */
#define USB_IDMA_DMA_CHNL_INT_ST_CHNL2_INT_OFS                2U                                          /*!< USB IDMA DMA CHNL INT ST: CHNL2_INT Bit Offset */
#define USB_IDMA_DMA_CHNL_INT_ST_CHNL2_INT_VAL(regval)            (BIT(2) & ((uint32_t)(regval) << 2))        /*!< USB IDMA DMA CHNL INT ST: CHNL2_INT Bit Value */
#define USB_IDMA_DMA_CHNL_INT_ST_CHNL3_INT                    BIT(3)                                      /*!< Channel 3 interrupt */
#define USB_IDMA_DMA_CHNL_INT_ST_CHNL3_INT_OFS                3U                                          /*!< USB IDMA DMA CHNL INT ST: CHNL3_INT Bit Offset */
#define USB_IDMA_DMA_CHNL_INT_ST_CHNL3_INT_VAL(regval)            (BIT(3) & ((uint32_t)(regval) << 3))        /*!< USB IDMA DMA CHNL INT ST: CHNL3_INT Bit Value */
#define USB_IDMA_DMA_CHNL_INT_ST_CHNL4_INT                    BIT(4)                                      /*!< Channel 4 interrupt */
#define USB_IDMA_DMA_CHNL_INT_ST_CHNL4_INT_OFS                4U                                          /*!< USB IDMA DMA CHNL INT ST: CHNL4_INT Bit Offset */
#define USB_IDMA_DMA_CHNL_INT_ST_CHNL4_INT_VAL(regval)            (BIT(4) & ((uint32_t)(regval) << 4))        /*!< USB IDMA DMA CHNL INT ST: CHNL4_INT Bit Value */
#define USB_IDMA_DMA_CHNL_INT_ST_CHNL5_INT                    BIT(5)                                      /*!< Channel 5 interrupt */
#define USB_IDMA_DMA_CHNL_INT_ST_CHNL5_INT_OFS                5U                                          /*!< USB IDMA DMA CHNL INT ST: CHNL5_INT Bit Offset */
#define USB_IDMA_DMA_CHNL_INT_ST_CHNL5_INT_VAL(regval)            (BIT(5) & ((uint32_t)(regval) << 5))        /*!< USB IDMA DMA CHNL INT ST: CHNL5_INT Bit Value */
#define USB_IDMA_DMA_CHNL_INT_ST_RSVD_6_30                    BITS(6,30)
#define USB_IDMA_DMA_CHNL_INT_ST_EP_IDLE_IND                  BIT(31)                                      /*!< This bit is used for bus error of idma stream engine.  Once idma detect bus write or read error of stream engine, Interrupt status bit3 would be setted. Then cpu would receive an Interrupt. If bus error interrupt received, software should stop to configure use dma again, and wait until this bit is high,which   Indicate all ep is idle,  then reset the hole ip and reconfigure to Start retransmission */

#define XUC_EP_FIFO_ENTRY(xuc, ep)      (*(volatile uint32_t *)((uintptr_t)&(xuc)->EP0_FIFO_ENTRY     + ((ep) * 0x40)))
#define XUC_EP_FIFO_SIZE_ADDR(xuc, ep)  (*(volatile uint32_t *)((uintptr_t)&(xuc)->EP0_FIFO_SIZE_ADDR + ((ep) * 0x40)))
#define XUC_EP_COM_CFG(xuc, ep)         (*(volatile uint32_t *)((uintptr_t)&(xuc)->EP0_COM_CFG        + ((ep) * 0x40)))
#define XUC_EP_CFG(xuc, ep)             (*(volatile uint32_t *)((uintptr_t)&(xuc)->EP0_CFG            + ((ep) * 0x40)))
/* EPX_TRAN: EP1 at 0x158, one 0x40 block per endpoint */
#define XUC_EP_EPX_TRAN(xuc, ep)        (*(volatile uint32_t *)((uintptr_t)&(xuc)->EP1_EPX_TRAN     + (((int)(ep)-1) * 0x40)))
#define XUC_EP_RX_BYTES(xuc, ep)        (*(volatile uint32_t *)((uintptr_t)&(xuc)->EP0_RX_BYTES       + ((ep) * 0x40)))
#define XUC_EP_DETAIL_INT_ST(xuc, ep)   (*(volatile uint32_t *)((uintptr_t)&(xuc)->EP0_DETAIL_INT_ST  + ((ep) * 0x40)))

#define XUC_DMA_CTRL(xuc, ch)           (*(volatile uint32_t *)((uintptr_t)&(xuc)->IDMA_CHNL0_CTRL        + ((ch) * 0x20)))
#define XUC_DMA_START_ADDR_L(xuc, ch)   (*(volatile uint32_t *)((uintptr_t)&(xuc)->IDMA_CHNL0_START_ADDR_L + ((ch) * 0x20)))
#define XUC_DMA_START_ADDR_H(xuc, ch)   (*(volatile uint32_t *)((uintptr_t)&(xuc)->IDMA_CHNL0_START_ADDR_H + ((ch) * 0x20)))
#define XUC_DMA_COUNT(xuc, ch)          (*(volatile uint32_t *)((uintptr_t)&(xuc)->DMA_CHNL0_COUNT        + ((ch) * 0x20)))
#define XUC_DMA_INT_ST(xuc, ch)         (*(volatile uint32_t *)((uintptr_t)&(xuc)->DMA_CHNL0_INT_ST       + ((ch) * 0x20)))
#define XUC_DMA_INT_EN(xuc, ch)         (*(volatile uint32_t *)((uintptr_t)&(xuc)->DMA_CHNL0_INT_EN       + ((ch) * 0x20)))

/**
 * @brief Set the USB device address
 *
 * @param xuc     Pointer to the XUC controller registers
 * @param address Device address, range 0x00 ~ 0x7F
 */
void usb_set_dev_address(XUC_TypeDef *xuc, uint8_t address);

/**
 * @brief Configure one IDMA channel for endpoint data movement
 *
 * @param xuc     Pointer to the XUC controller registers
 * @param dma_mod DMA transfer mode
 * @param dma_ch  IDMA channel index
 * @param ep      Endpoint number
 * @param dir     Transfer direction, 0 = OUT, 1 = IN
 */
static void usb_dma_cfg(XUC_TypeDef *xuc, uint8_t dma_mod, uint8_t dma_ch, uint8_t ep, uint8_t dir);

/**
 * @brief Configure an IDMA channel for a memory to endpoint (IN) transfer
 *
 * @param xuc        Pointer to the XUC controller registers
 * @param dma_mod    DMA transfer mode
 * @param dma_ch     IDMA channel index
 * @param ep         Endpoint number
 * @param start_addr Source data address
 * @param dma_count  Number of bytes to transfer
 */
static void usb_dma_write_cfg(XUC_TypeDef *xuc, uint8_t dma_mod, uint8_t dma_ch, uint8_t ep, uintptr_t start_addr, uint32_t dma_count);

/**
 * @brief Configure an IDMA channel for an endpoint (OUT) to memory transfer
 *
 * @param xuc        Pointer to the XUC controller registers
 * @param dma_mod    DMA transfer mode
 * @param dma_ch     IDMA channel index
 * @param ep         Endpoint number
 * @param start_addr Destination data address
 * @param dma_count  Number of bytes to transfer
 */
static void usb_dma_read_cfg(XUC_TypeDef *xuc, uint8_t dma_mod, uint8_t dma_ch, uint8_t ep, uintptr_t start_addr, uint32_t dma_count);

/**
 * @brief Read data from the endpoint FIFO by CPU
 *
 * @param xuc    Pointer to the XUC controller registers
 * @param nEP    Endpoint number
 * @param nBytes Number of bytes to read
 * @param pDst   Destination buffer
 */
void usb_fifo_read(XUC_TypeDef *xuc, int nEP, int nBytes, void *pDst);

/**
 * @brief Write data to the endpoint FIFO by CPU
 *
 * @param xuc    Pointer to the XUC controller registers
 * @param nEP    Endpoint number
 * @param nBytes Number of bytes to write
 * @param pSrc   Source buffer
 */
void usb_fifo_write(XUC_TypeDef *xuc, int nEP, int nBytes, const void *pSrc);

/**
 * @brief Read data from the endpoint FIFO by IDMA
 *
 * @param xuc    Pointer to the XUC controller registers
 * @param nEP    Endpoint number
 * @param nBytes Number of bytes to read
 * @param pDst   Destination buffer
 */
void usb_fifo_read_dma(XUC_TypeDef *xuc, int nEP, int nBytes, void *pDst);

/**
 * @brief Get the bus speed the controller is currently running at
 *
 * @param xuc Pointer to the XUC controller registers
 * @return USB_SPEED_HIGH or USB_SPEED_FULL
 */
uint32_t usb_get_speed(XUC_TypeDef *xuc);

/**
 * @brief Get the number of bytes available in an endpoint receive FIFO
 *
 * @param xuc   Pointer to the XUC controller registers
 * @param epnum Endpoint number
 * @return Number of received bytes, range 0 ~ 0x7FF
 */
uint16_t usb_ep_receive_fifo_byte_count(XUC_TypeDef *xuc, uint8_t epnum);

/**
 * @brief Initialize the USB PHY
 *
 * @param xuc Pointer to the XUC controller registers
 */
static void usb_phy_init(XUC_TypeDef *xuc);

/**
 * @brief Set the controller working role
 *
 * @param xuc  Pointer to the XUC controller registers
 * @param mode USB_OTG_MODE_HOST or USB_OTG_MODE_DEVICE
 */
void usb_set_current_mode(XUC_TypeDef *xuc, USB_OTG_ModeTypeDef mode);

/**
 * @brief Set the device bus speed
 *
 * @param xuc   Pointer to the XUC controller registers
 * @param speed USB_EP_SPEED_HIGH or USB_EP_SPEED_FULL
 */
void usb_set_dev_speed(XUC_TypeDef *xuc, uint8_t speed);

/**
 * @brief Configure the device connect timing
 *
 * @param xuc Pointer to the XUC controller registers
 */
void usb_set_device_connect_time(XUC_TypeDef *xuc);

/**
 * @brief Activate one endpoint and allocate its FIFO
 *
 * @param xuc             Pointer to the XUC controller registers
 * @param epnum           Endpoint number, range 0 ~ ES_USB_PERH_EP_MAX_INDEX
 * @param is_in           Direction, 0 = OUT, 1 = IN
 * @param fifosize        FIFO depth, in 8-byte units
 * @param fifo_start_addr FIFO start address
 * @param ep_mode         Endpoint transfer type
 */
void usb_activate_ep(XUC_TypeDef *xuc, uint32_t epnum, uint32_t is_in, uint32_t fifosize, uint32_t fifo_start_addr, uint32_t ep_mode);

/**
 * @brief Initialize the PHY pads
 *
 * @param xuc Pointer to the XUC controller registers
 */
void usb_phyinit(XUC_TypeDef *xuc);

/**
 * @brief Signal device connect (D+ pull-up)
 *
 * @param xuc Pointer to the XUC controller registers
 */
void usb_dev_connect(XUC_TypeDef *xuc);

/**
 * @brief Initialize the controller in device mode
 *
 * @param xuc Pointer to the XUC controller registers
 */
void usb_dcd_init(XUC_TypeDef *xuc);

/**
 * @brief Configure the packet interval for low speed transfers
 *
 * @param xuc Pointer to the XUC controller registers
 */
void usb_ls_pkt_interval_cfg(XUC_TypeDef *xuc);

/**
 * @brief Configure the packet interval for full speed transfers
 *
 * @param xuc Pointer to the XUC controller registers
 */
void usb_fs_pkt_interval_cfg(XUC_TypeDef *xuc);

/**
 * @brief Initialize the controller in host mode
 *
 * @param xuc Pointer to the XUC controller registers
 */
void usb_host_init(XUC_TypeDef *xuc);

/**
 * @brief Reset the USB PHY
 *
 * @param xuc Pointer to the XUC controller registers
 */
void usb_phyreset(XUC_TypeDef *xuc);

/**
 * @brief Initialize the XUC controller with the given configuration
 *
 * @param xuc Pointer to the XUC controller registers
 * @param cfg Controller configuration, see @ref usb_cfg_t
 */
void usb_init(XUC_TypeDef *xuc, usb_cfg_t *cfg);
#ifdef __cplusplus
}
#endif

#endif
