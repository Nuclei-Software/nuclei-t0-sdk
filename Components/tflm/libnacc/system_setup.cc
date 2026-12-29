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

#ifdef __cplusplus
extern "C" {
#endif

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

#ifdef __cplusplus
}
#endif

/**
 * @} end of System_setup group
 */

