/**
 *  @ingroup Public
 */

/**
 * @addtogroup System_setup
 * @{
 */
#include "tensorflow/lite/micro/system_setup.h"
#include "nuclei_sdk_hal.h"

/* Patch for tflm/tensorflow/lite/micro/micro_time.cc */
namespace tflite {
namespace micro {
  uint32_t ticks_per_second() { return SystemCoreClock; }

  uint64_t GetCurrentTimeTicks() { return __get_rv_cycle(); }
}
}

#ifdef USE_NACC

NACC_HandleTypeDef nacc_hdl;

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#ifdef NACC_USE_INTERRUPT_MODE

volatile uint8_t full_trans_done_flg = 0;

void NACC0_IRQHandler(void)
{
    /* NACC calculates finish interrupt */
    // NSDK_DEBUG("Enter Interrupt\r\n");
    if (nacc_get_it_status(&nacc_hdl, NACC_REG_NACC_INT_STATUS_FULL_TRANS_DONE_INTR) == SET) {
        nacc_waiting_full_trans_done(&nacc_hdl, NACC_REG_NACC_INT_STATUS_FULL_TRANS_DONE_INTR);
        full_trans_done_flg = 1;
    } else if (nacc_get_it_status(&nacc_hdl, NACC_REG_NACC_INT_STATUS_BUS_WR_ERR_INTR) == SET) {
        NSDK_DEBUG("Error: BUS_WR_ERR happened!\r\n");
    } else if (nacc_get_it_status(&nacc_hdl, NACC_REG_NACC_INT_STATUS_BUS_RD_ERR_INTR) == SET) {
        NSDK_DEBUG("Error: BUS_RD_ERR happened!\r\n");
    }
}
#endif

void nacc_waiting_full_trans_done(void)
{
#ifndef NACC_USE_INTERRUPT_MODE
    while(nacc_get_it_status(&nacc_hdl, NACC_REG_NACC_INT_STATUS_FULL_TRANS_DONE_INTR) == RESET);
#else
    while(!full_trans_done_flg);
    full_trans_done_flg = 0;
#endif
}

  /* nacc clk en and rst */
void nacc_clk_en_and_rst(void)
{
#ifdef MISC_HAS_NACC0_HAS_CLK
  nacc0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_NACC0_RST
  nacc0_set_rst(DISABLE);
  nacc0_set_rst(ENABLE);
#endif

  nacc0_clk_s_mux_sel(NACC0_CLK_S_MUX_SEL_SYS_PLL_CLK);
  nacc0_clk_div(0);
}

  /* register irq handler for nacc */
void register_nacc_irq(void)
{
#ifdef NACC_USE_INTERRUPT_MODE
  /* enable global interrupt */
  __enable_irq();
  /* register interrupt NACC_IRQn */
  ECLIC_Register_IRQ(NACC0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                      ECLIC_LEVEL_TRIGGER, 1, 1,
                                      NACC0_IRQHandler);
#endif
}

#ifdef __cplusplus
}
#endif

#endif /* #ifdef USE_NACC */
/**
 * @} end of System_setup group
 */

