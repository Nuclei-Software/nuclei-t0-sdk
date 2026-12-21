#include "dlyb.h"
#define DLYB_TIMEOUT                       0xFFFU
DLYB_StatusTypeDef dlyb_enable(HS_SDIO_DLYB_CFG_TypeDef *DLYBx)
{
    uint32_t unit = 0U;
    uint32_t sel = 0U;
    uint32_t sel_current;
    uint32_t unit_current;
    uint32_t tuning;
    uint32_t lng_mask;
    uint32_t tickstart;

    DLYBx->DLYB_CR = DLYB_CR_DEN | DLYB_CR_SEN;

    for (sel_current = 0U; sel_current < DLYB_MAX_SELECT; sel_current++) {
        /* lng_mask is the mask bit for the LNG field to check the output of the UNITx*/
        lng_mask = DLYB_CFGR_LNG_0 << sel_current;
        tuning = 0U;
        for (unit_current = 0U; unit_current < DLYB_MAX_UNIT; unit_current++) {
            /* Set the Delay of the UNIT(s)*/
            DLYBx->DLYB_CFGR = DLYB_MAX_SELECT | (unit_current << DLYB_CFGR_UNIT_Pos);

            /* Waiting for a LNG valid value */
            tickstart =  SysTimer_GetLoadValue();
            while ((DLYBx->DLYB_CFGR & DLYB_CFGR_LNGF) == 0U) {
                if ((SysTimer_GetLoadValue() - tickstart) >=  DLYB_TIMEOUT) {
                    return HAL_DLYB_TIMEOUT;
                }
            }
            if (tuning == 0U) {
                if ((DLYBx->DLYB_CFGR & lng_mask) != 0U) {
                    /* 1/2 period HIGH is detected */
                    tuning = 1U;
                }
            }
            else {
                printf("sel_current: %d, unit_current: %d, lng_mask: 0x%08X\r\n", sel_current, unit_current, lng_mask);
                /* 1/2 period LOW detected after the HIGH 1/2 period => FULL PERIOD passed*/
                if ((DLYBx->DLYB_CFGR & lng_mask ) == 0U) {
                    /* Save the first result */
                    if ( unit == 0U ) {
                        unit = unit_current;
                        sel  = sel_current + 1U;
                        printf("sel: %d, unit: %d\r\n", sel, unit);
                    }
                    break;
                }
            }
        }
    }
    printf("sel: %d, unit: %d\r\n", sel, unit);

    /* Apply the Tuning settings */
    DLYBx->DLYB_CR   = 0U;
    DLYBx->DLYB_CR   = DLYB_CR_DEN | DLYB_CR_SEN;
    DLYBx->DLYB_CFGR = sel | (unit << DLYB_CFGR_UNIT_Pos);
    DLYBx->DLYB_CR   = DLYB_CR_DEN;

    return HAL_DLYB_OK;
}

DLYB_StatusTypeDef dlyb_disable(HS_SDIO_DLYB_CFG_TypeDef *DLYBx)
{
  /* Disable DLYB */
  DLYBx->DLYB_CR = 0U;
  return HAL_DLYB_OK;
}

DLYB_StatusTypeDef dlyb_configure(HS_SDIO_DLYB_CFG_TypeDef *DLYBx, uint32_t PhaseSel, uint32_t Units )
{
  /* Apply the delay settings */

  DLYBx->DLYB_CR   = 0U;
  DLYBx->DLYB_CR   = DLYB_CR_DEN | DLYB_CR_SEN;
  DLYBx->DLYB_CFGR = PhaseSel | (Units << DLYB_CFGR_UNIT_Pos);
  DLYBx->DLYB_CR   = DLYB_CR_DEN;

  return HAL_DLYB_OK;
}
