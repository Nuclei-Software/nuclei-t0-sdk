#include "t0_sdk_hal.h"
/******************************************************************************/
/*                                                                            */
/*                        Delay Block Interface (DLYB)                        */
/*                                                                            */
/******************************************************************************/
/*******************  Bit definition for DLYB_CR register  ********************/
#define DLYB_CR_DEN_Pos                    (0U)
#define DLYB_CR_DEN_Msk                    (0x1UL << DLYB_CR_DEN_Pos) /*!< 0x00000001 */
#define DLYB_CR_DEN                        DLYB_CR_DEN_Msk            /*!< Delay Block enable */
#define DLYB_CR_SEN_Pos                    (1U)
#define DLYB_CR_SEN_Msk                    (0x1UL << DLYB_CR_SEN_Pos) /*!< 0x00000002 */
#define DLYB_CR_SEN                        DLYB_CR_SEN_Msk            /*!< Sampler length enable */

/*******************  Bit definition for DLYB_CFGR register  ********************/
#define DLYB_CFGR_SEL_Pos                  (0U)
#define DLYB_CFGR_SEL_Msk                  (0xFUL << DLYB_CFGR_SEL_Pos) /*!< 0x0000000F */
#define DLYB_CFGR_SEL                      DLYB_CFGR_SEL_Msk            /*!< Select the phase for the Output
                                                                             clock[3:0] */
#define DLYB_CFGR_SEL_0                    (0x1UL << DLYB_CFGR_SEL_Pos) /*!< 0x00000001 */
#define DLYB_CFGR_SEL_1                    (0x2UL << DLYB_CFGR_SEL_Pos) /*!< 0x00000002 */
#define DLYB_CFGR_SEL_2                    (0x3UL << DLYB_CFGR_SEL_Pos) /*!< 0x00000003 */
#define DLYB_CFGR_SEL_3                    (0x8UL << DLYB_CFGR_SEL_Pos) /*!< 0x00000008 */

#define DLYB_CFGR_UNIT_Pos                 (8U)
#define DLYB_CFGR_UNIT_Msk                 (0x7FUL << DLYB_CFGR_UNIT_Pos) /*!< 0x00007F00 */
#define DLYB_CFGR_UNIT                     DLYB_CFGR_UNIT_Msk             /*!< Delay Defines the delay of a Unit
                                                                               delay cell[6:0] */
#define DLYB_CFGR_UNIT_0                   (0x01UL << DLYB_CFGR_UNIT_Pos) /*!< 0x00000100 */
#define DLYB_CFGR_UNIT_1                   (0x02UL << DLYB_CFGR_UNIT_Pos) /*!< 0x00000200 */
#define DLYB_CFGR_UNIT_2                   (0x04UL << DLYB_CFGR_UNIT_Pos) /*!< 0x00000400 */
#define DLYB_CFGR_UNIT_3                   (0x08UL << DLYB_CFGR_UNIT_Pos) /*!< 0x00000800 */
#define DLYB_CFGR_UNIT_4                   (0x10UL << DLYB_CFGR_UNIT_Pos) /*!< 0x00001000 */
#define DLYB_CFGR_UNIT_5                   (0x20UL << DLYB_CFGR_UNIT_Pos) /*!< 0x00002000 */
#define DLYB_CFGR_UNIT_6                   (0x40UL << DLYB_CFGR_UNIT_Pos) /*!< 0x00004000 */

#define DLYB_CFGR_LNG_Pos                  (16U)
#define DLYB_CFGR_LNG_Msk                  (0xFFFUL << DLYB_CFGR_LNG_Pos) /*!< 0x0FFF0000 */
#define DLYB_CFGR_LNG                      DLYB_CFGR_LNG_Msk              /*!< Delay line length value[11:0] */
#define DLYB_CFGR_LNG_0                    (0x001UL << DLYB_CFGR_LNG_Pos) /*!< 0x00010000 */
#define DLYB_CFGR_LNG_1                    (0x002UL << DLYB_CFGR_LNG_Pos) /*!< 0x00020000 */
#define DLYB_CFGR_LNG_2                    (0x004UL << DLYB_CFGR_LNG_Pos) /*!< 0x00040000 */
#define DLYB_CFGR_LNG_3                    (0x008UL << DLYB_CFGR_LNG_Pos) /*!< 0x00080000 */
#define DLYB_CFGR_LNG_4                    (0x010UL << DLYB_CFGR_LNG_Pos) /*!< 0x00100000 */
#define DLYB_CFGR_LNG_5                    (0x020UL << DLYB_CFGR_LNG_Pos) /*!< 0x00200000 */
#define DLYB_CFGR_LNG_6                    (0x040UL << DLYB_CFGR_LNG_Pos) /*!< 0x00400000 */
#define DLYB_CFGR_LNG_7                    (0x080UL << DLYB_CFGR_LNG_Pos) /*!< 0x00800000 */
#define DLYB_CFGR_LNG_8                    (0x100UL << DLYB_CFGR_LNG_Pos) /*!< 0x01000000 */
#define DLYB_CFGR_LNG_9                    (0x200UL << DLYB_CFGR_LNG_Pos) /*!< 0x02000000 */
#define DLYB_CFGR_LNG_10                   (0x400UL << DLYB_CFGR_LNG_Pos) /*!< 0x04000000 */
#define DLYB_CFGR_LNG_11                   (0x800UL << DLYB_CFGR_LNG_Pos) /*!< 0x08000000 */

#define DLYB_CFGR_LNGF_Pos                 (31U)
#define DLYB_CFGR_LNGF_Msk                 (0x1UL << DLYB_CFGR_LNGF_Pos) /*!< 0x80000000 */
#define DLYB_CFGR_LNGF                     DLYB_CFGR_LNGF_Msk            /*!< Length valid flag */

#define DLYB_MAX_UNIT                      ((uint32_t)0x00000080U) /*!< Max UNIT value (128) */
#define DLYB_MAX_SELECT                    ((uint32_t)0x0000000CU) /*!< Max SELECT value (12) */

typedef enum
{
    HAL_DLYB_OK = 0U,
    HAL_DLYB_TIMEOUT = 1U,
    HAL_DLYB_ERROR = 2U,
} DLYB_StatusTypeDef;

DLYB_StatusTypeDef dlyb_enable(HS_SDIO_DLYB_CFG_TypeDef *DLYBx);
DLYB_StatusTypeDef dlyb_disable(HS_SDIO_DLYB_CFG_TypeDef *DLYBx);
DLYB_StatusTypeDef dlyb_configure(HS_SDIO_DLYB_CFG_TypeDef *DLYBx, uint32_t PhaseSel, uint32_t Units);
