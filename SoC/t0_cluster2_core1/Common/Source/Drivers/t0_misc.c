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

#include "t0.h"
#include "t0_misc.h"

#ifdef RESET_CTRL0_OFS
#define  RESET_CTRL0_BASE   RESET_CTRL0_OFS
#else
#define  RESET_CTRL0_BASE   SUBM_RESET_CTRL0_OFS
#endif

/**
  * \brief       Enables or disables the clock.
  * \param[in]   reg_base: mis control based adress.
  * \param[in]   offset  : mis control register offset .
  * \param[in]   bit     : mis control register bit offset.
  * \param[in]   status  : new state of the the specified peripheral clock.
  *              This parameter can be: ENABLE or DISABLE.
  */
static inline void misc_clk_cfg1(addr_xlen reg_base, uint32_t offset, uint32_t bit, ControlStatus status)
{
    if(status == ENABLE)
        REG32(reg_base + offset) |= BIT(bit);
    else
        REG32(reg_base + offset) &= ~BIT(bit);
}

/**
  * \brief     Configurates the frequency division of clock.
  * \param[in]  misc_base: mis control based adress.
  * \param[in]  clk_ctrlx_ofs: reg offset addr.
  * \param[in]  div_val: frequency division coefficient.
  */
void  misc_clk_div(addr_xlen misc_base, uint32_t clk_ctrlx_ofs ,uint8_t div_val)
{
    REG32(misc_base + clk_ctrlx_ofs  ) = div_val;
}

/**
  * \brief       Configurates the clock divider.
  * \param[in]   reg_base: mis control based adress.
  * \param[in]   offset: mis control clock control offset adress.
  * \param[in]   div_val: division coefficient.
  * \param[in]   start: control register start bit.s
  * \param[in]   end: control register end bit.
  */
 static inline  void misc_clk_div1(addr_xlen reg_base, uint32_t offset ,uint32_t div_val ,uint32_t start,uint32_t end)
{
    REG32(reg_base + offset  ) &= ~BITS(start,end);
    REG32(reg_base + offset  ) = div_val<<start;
}

/**
  * \brief      Configurates the specified peripheral Reset.
  * \param[in]  reg_base: mis control based adress.
  * \param[in]  offset: reg offset addr.
  * \param[in]  bit: mis control register bit offset.
  * \param[in]  Status: the rst status of function.
  *             This parameter can be: ENABLE or DISABLE.
  */
 static inline  void misc_reset_cfg(addr_xlen reg_base, uint32_t offset, uint32_t bit, ControlStatus Status)
{
    if(Status == ENABLE)
        REG32(reg_base + offset) |= BIT(bit);
    else
        REG32(reg_base + offset) &= ~BIT(bit);
}

uint32_t get_status_reset_ctrl(uint32_t flag)
{
    return REG32(0xf9c100000+0x0) & flag;
}

/*******************************subm_reset_ctrl0 rst ctrl******************************************/

/**
  * \brief      Enables or disables qspi_xip2_frtdec reset.
  * \param[in]  Status: new state of the qspi_xip2_frtdec reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi_xip2_frtdec_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf89010000,0x20,27,Status);

}

/**
  * \brief      Enables or disables qspi_xip0_frtdec reset.
  * \param[in]  Status: new state of the qspi_xip0_frtdec reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi_xip0_frtdec_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf89010000,0x20,26,Status);

}

/*******************************subm_reset_ctrl1 rst ctrl******************************************/

/*******************************subm_reset_ctrl2 rst ctrl******************************************/

/**
  * \brief      Enables or disables hash0 reset.
  * \param[in]  Status: new state of the hash0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void hash0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf89010000,0x28,18,Status);

}

/**
  * \brief      Enables or disables cryp0 reset.
  * \param[in]  Status: new state of the cryp0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void cryp0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf89010000,0x28,17,Status);

}

/**
  * \brief      Enables or disables acryp0 reset.
  * \param[in]  Status: new state of the acryp0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void acryp0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf89010000,0x28,16,Status);

}

/**
  * \brief      Enables or disables trng0 reset.
  * \param[in]  Status: new state of the trng0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void trng0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf89010000,0x28,15,Status);

}

/**
  * \brief      Enables or disables brom reset.
  * \param[in]  Status: new state of the brom reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void brom_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf89010000,0x28,14,Status);

}

/**
  * \brief      Enables or disables efuse0 reset.
  * \param[in]  Status: new state of the efuse0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void efuse0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf89010000,0x28,13,Status);

}

/**
  * \brief      Enables or disables hsm_udma reset.
  * \param[in]  Status: new state of the hsm_udma reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void hsm_udma_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf89010000,0x28,12,Status);

}

/**
  * \brief      Enables or disables core0_ppi reset.
  * \param[in]  Status: new state of the core0_ppi reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void core0_ppi_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf89010000,0x28,11,Status);

}

/**
  * \brief      Enables or disables basic_timer0 reset.
  * \param[in]  Status: new state of the basic_timer0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void basic_timer0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf89010000,0x28,7,Status);

}

/*******************************subm_reset_ctrl3 rst ctrl******************************************/

/*******************************subm_reset_ctrl4 rst ctrl******************************************/

/*******************************subm_reset_ctrl5 rst ctrl******************************************/

/*******************************subm_reset_ctrl6 rst ctrl******************************************/

/*******************************subm_reset_ctrl7 rst ctrl******************************************/

/*******************************subm_clk_ctrl0 clk ctrl******************************************/

/**
  * \brief      Enables or disables qspi_xip2_frtdec clock.
  * \param[in]  Status: new state of the qspi_xip2_frtdec clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi_xip2_frtdec_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf89010000,0x40,27,Status);

}

/**
  * \brief      Enables or disables qspi_xip0_frtdec clock.
  * \param[in]  Status: new state of the qspi_xip0_frtdec clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi_xip0_frtdec_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf89010000,0x40,26,Status);

}

/*******************************subm_clk_ctrl1 clk ctrl******************************************/

/*******************************subm_clk_ctrl2 clk ctrl******************************************/

/**
  * \brief      Enables or disables hash0 clock.
  * \param[in]  Status: new state of the hash0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void hash0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf89010000,0x48,18,Status);

}

/**
  * \brief      Enables or disables cryp0 clock.
  * \param[in]  Status: new state of the cryp0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void cryp0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf89010000,0x48,17,Status);

}

/**
  * \brief      Enables or disables acryp0 clock.
  * \param[in]  Status: new state of the acryp0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void acryp0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf89010000,0x48,16,Status);

}

/**
  * \brief      Enables or disables trng0 clock.
  * \param[in]  Status: new state of the trng0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void trng0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf89010000,0x48,15,Status);

}

/**
  * \brief      Enables or disables brom clock.
  * \param[in]  Status: new state of the brom clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void brom_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf89010000,0x48,14,Status);

}

/**
  * \brief      Enables or disables efuse0 clock.
  * \param[in]  Status: new state of the efuse0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void efuse0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf89010000,0x48,13,Status);

}

/**
  * \brief      Enables or disables hsm_udma clock.
  * \param[in]  Status: new state of the hsm_udma clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void hsm_udma_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf89010000,0x48,12,Status);

}

/**
  * \brief      Enables or disables core0_ppi clock.
  * \param[in]  Status: new state of the core0_ppi clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void core0_ppi_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf89010000,0x48,11,Status);

}

/**
  * \brief      Enables or disables basic_timer0 clock.
  * \param[in]  Status: new state of the basic_timer0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void basic_timer0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf89010000,0x48,7,Status);

}

/*******************************subm_clk_ctrl3 clk ctrl******************************************/

/*******************************subm_clk_ctrl4 clk ctrl******************************************/

/*******************************subm_clk_ctrl5 clk ctrl******************************************/

/*******************************subm_clk_ctrl6 clk ctrl******************************************/

/*******************************subm_clk_ctrl7 clk ctrl******************************************/

/*******************************subm_reset_ctrl0 rst ctrl******************************************/

/**
  * \brief      Enables or disables qspi3 reset.
  * \param[in]  Status: new state of the qspi3 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi3_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,31,Status);

}

/**
  * \brief      Enables or disables qspi_xip2 reset.
  * \param[in]  Status: new state of the qspi_xip2 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi_xip2_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,30,Status);

}

/**
  * \brief      Enables or disables qspi_xip1 reset.
  * \param[in]  Status: new state of the qspi_xip1 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi_xip1_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,29,Status);

}

/**
  * \brief      Enables or disables qspi_xip0 reset.
  * \param[in]  Status: new state of the qspi_xip0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi_xip0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,28,Status);

}

/**
  * \brief      Enables or disables i2c3 reset.
  * \param[in]  Status: new state of the i2c3 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void i2c3_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,25,Status);

}

/**
  * \brief      Enables or disables i2c2 reset.
  * \param[in]  Status: new state of the i2c2 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void i2c2_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,24,Status);

}

/**
  * \brief      Enables or disables i2c1 reset.
  * \param[in]  Status: new state of the i2c1 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void i2c1_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,23,Status);

}

/**
  * \brief      Enables or disables i2c0 reset.
  * \param[in]  Status: new state of the i2c0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void i2c0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,22,Status);

}

/**
  * \brief      Enables or disables usart12 reset.
  * \param[in]  Status: new state of the usart12 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart12_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,21,Status);

}

/**
  * \brief      Enables or disables usart11 reset.
  * \param[in]  Status: new state of the usart11 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart11_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,20,Status);

}

/**
  * \brief      Enables or disables usart10 reset.
  * \param[in]  Status: new state of the usart10 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart10_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,19,Status);

}

/**
  * \brief      Enables or disables usart9 reset.
  * \param[in]  Status: new state of the usart9 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart9_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,18,Status);

}

/**
  * \brief      Enables or disables usart8 reset.
  * \param[in]  Status: new state of the usart8 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart8_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,17,Status);

}

/**
  * \brief      Enables or disables usart7 reset.
  * \param[in]  Status: new state of the usart7 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart7_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,16,Status);

}

/**
  * \brief      Enables or disables usart6 reset.
  * \param[in]  Status: new state of the usart6 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart6_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,15,Status);

}

/**
  * \brief      Enables or disables usart5 reset.
  * \param[in]  Status: new state of the usart5 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart5_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,14,Status);

}

/**
  * \brief      Enables or disables usart4 reset.
  * \param[in]  Status: new state of the usart4 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart4_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,13,Status);

}

/**
  * \brief      Enables or disables usart3 reset.
  * \param[in]  Status: new state of the usart3 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart3_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,12,Status);

}

/**
  * \brief      Enables or disables usart2 reset.
  * \param[in]  Status: new state of the usart2 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart2_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,11,Status);

}

/**
  * \brief      Enables or disables usart1 reset.
  * \param[in]  Status: new state of the usart1 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart1_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,10,Status);

}

/**
  * \brief      Enables or disables usart0 reset.
  * \param[in]  Status: new state of the usart0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,9,Status);

}

/**
  * \brief      Enables or disables opamp reset.
  * \param[in]  Status: new state of the opamp reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void opamp_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,6,Status);

}

/**
  * \brief      Enables or disables comp reset.
  * \param[in]  Status: new state of the comp reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void comp_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,5,Status);

}

/**
  * \brief      Enables or disables vref reset.
  * \param[in]  Status: new state of the vref reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void vref_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,4,Status);

}

/**
  * \brief      Enables or disables dac reset.
  * \param[in]  Status: new state of the dac reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void dac_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,3,Status);

}

/**
  * \brief      Enables or disables tsens reset.
  * \param[in]  Status: new state of the tsens reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void tsens_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,2,Status);

}

/**
  * \brief      Enables or disables adc reset.
  * \param[in]  Status: new state of the adc reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void adc_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,1,Status);

}

/**
  * \brief      Enables or disables pid0 reset.
  * \param[in]  Status: new state of the pid0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void pid0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x20,0,Status);

}

/*******************************subm_reset_ctrl1 rst ctrl******************************************/

/**
  * \brief      Enables or disables flt_macc0 reset.
  * \param[in]  Status: new state of the flt_macc0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void flt_macc0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,31,Status);

}

/**
  * \brief      Enables or disables filter0 reset.
  * \param[in]  Status: new state of the filter0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void filter0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,30,Status);

}

/**
  * \brief      Enables or disables nacc0 reset.
  * \param[in]  Status: new state of the nacc0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void nacc0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,29,Status);

}

/**
  * \brief      Enables or disables jpeg0 reset.
  * \param[in]  Status: new state of the jpeg0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void jpeg0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,28,Status);

}

/**
  * \brief      Enables or disables g2d0 reset.
  * \param[in]  Status: new state of the g2d0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void g2d0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,27,Status);

}

/**
  * \brief      Enables or disables dcmi0 reset.
  * \param[in]  Status: new state of the dcmi0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void dcmi0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,26,Status);

}

/**
  * \brief      Enables or disables disp0 reset.
  * \param[in]  Status: new state of the disp0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void disp0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,25,Status);

}

/**
  * \brief      Enables or disables i2c2icb0 reset.
  * \param[in]  Status: new state of the i2c2icb0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void i2c2icb0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,24,Status);

}

/**
  * \brief      Enables or disables lgpio0 reset.
  * \param[in]  Status: new state of the lgpio0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void lgpio0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,23,Status);

}

/**
  * \brief      Enables or disables advanced_timer15 reset.
  * \param[in]  Status: new state of the advanced_timer15 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer15_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,22,Status);

}

/**
  * \brief      Enables or disables advanced_timer14 reset.
  * \param[in]  Status: new state of the advanced_timer14 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer14_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,21,Status);

}

/**
  * \brief      Enables or disables advanced_timer13 reset.
  * \param[in]  Status: new state of the advanced_timer13 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer13_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,20,Status);

}

/**
  * \brief      Enables or disables advanced_timer12 reset.
  * \param[in]  Status: new state of the advanced_timer12 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer12_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,19,Status);

}

/**
  * \brief      Enables or disables advanced_timer11 reset.
  * \param[in]  Status: new state of the advanced_timer11 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer11_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,18,Status);

}

/**
  * \brief      Enables or disables advanced_timer10 reset.
  * \param[in]  Status: new state of the advanced_timer10 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer10_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,17,Status);

}

/**
  * \brief      Enables or disables advanced_timer9 reset.
  * \param[in]  Status: new state of the advanced_timer9 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer9_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,16,Status);

}

/**
  * \brief      Enables or disables advanced_timer8 reset.
  * \param[in]  Status: new state of the advanced_timer8 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer8_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,15,Status);

}

/**
  * \brief      Enables or disables advanced_timer7 reset.
  * \param[in]  Status: new state of the advanced_timer7 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer7_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,14,Status);

}

/**
  * \brief      Enables or disables advanced_timer6 reset.
  * \param[in]  Status: new state of the advanced_timer6 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer6_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,13,Status);

}

/**
  * \brief      Enables or disables advanced_timer5 reset.
  * \param[in]  Status: new state of the advanced_timer5 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer5_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,12,Status);

}

/**
  * \brief      Enables or disables advanced_timer4 reset.
  * \param[in]  Status: new state of the advanced_timer4 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer4_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,11,Status);

}

/**
  * \brief      Enables or disables advanced_timer3 reset.
  * \param[in]  Status: new state of the advanced_timer3 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer3_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,10,Status);

}

/**
  * \brief      Enables or disables advanced_timer2 reset.
  * \param[in]  Status: new state of the advanced_timer2 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer2_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,9,Status);

}

/**
  * \brief      Enables or disables advanced_timer1 reset.
  * \param[in]  Status: new state of the advanced_timer1 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer1_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,8,Status);

}

/**
  * \brief      Enables or disables advanced_timer0 reset.
  * \param[in]  Status: new state of the advanced_timer0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,7,Status);

}

/**
  * \brief      Enables or disables sai0 reset.
  * \param[in]  Status: new state of the sai0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sai0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,6,Status);

}

/**
  * \brief      Enables or disables xkan2 reset.
  * \param[in]  Status: new state of the xkan2 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void xkan2_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,5,Status);

}

/**
  * \brief      Enables or disables xkan1 reset.
  * \param[in]  Status: new state of the xkan1 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void xkan1_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,4,Status);

}

/**
  * \brief      Enables or disables xkan0 reset.
  * \param[in]  Status: new state of the xkan0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void xkan0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,3,Status);

}

/**
  * \brief      Enables or disables qspi6 reset.
  * \param[in]  Status: new state of the qspi6 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi6_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,2,Status);

}

/**
  * \brief      Enables or disables qspi5 reset.
  * \param[in]  Status: new state of the qspi5 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi5_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,1,Status);

}

/**
  * \brief      Enables or disables qspi4 reset.
  * \param[in]  Status: new state of the qspi4 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi4_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x24,0,Status);

}

/*******************************subm_reset_ctrl2 rst ctrl******************************************/

/**
  * \brief      Enables or disables ctc0 reset.
  * \param[in]  Status: new state of the ctc0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void ctc0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x28,31,Status);

}

/**
  * \brief      Enables or disables capc0 reset.
  * \param[in]  Status: new state of the capc0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void capc0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x28,30,Status);

}

/**
  * \brief      Enables or disables dfsdm0 reset.
  * \param[in]  Status: new state of the dfsdm0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void dfsdm0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x28,29,Status);

}

/**
  * \brief      Enables or disables cec0 reset.
  * \param[in]  Status: new state of the cec0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void cec0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x28,28,Status);

}

/**
  * \brief      Enables or disables swpmi0 reset.
  * \param[in]  Status: new state of the swpmi0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void swpmi0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x28,27,Status);

}

/**
  * \brief      Enables or disables spdifrx0 reset.
  * \param[in]  Status: new state of the spdifrx0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void spdifrx0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x28,26,Status);

}

/**
  * \brief      Enables or disables cordic0 reset.
  * \param[in]  Status: new state of the cordic0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void cordic0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x28,25,Status);

}

/**
  * \brief      Enables or disables mdios0 reset.
  * \param[in]  Status: new state of the mdios0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void mdios0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x28,24,Status);

}

/**
  * \brief      Enables or disables i3c0 reset.
  * \param[in]  Status: new state of the i3c0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void i3c0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x28,23,Status);

}

/**
  * \brief      Enables or disables hs_sdio0 reset.
  * \param[in]  Status: new state of the hs_sdio0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void hs_sdio0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x28,22,Status);

}

/**
  * \brief      Enables or disables sdio0 reset.
  * \param[in]  Status: new state of the sdio0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sdio0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x28,21,Status);

}

/**
  * \brief      Enables or disables iomux reset.
  * \param[in]  Status: new state of the iomux reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void iomux_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x28,20,Status);

}

/**
  * \brief      Enables or disables sys_udma reset.
  * \param[in]  Status: new state of the sys_udma reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sys_udma_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x28,19,Status);

}

/**
  * \brief      Enables or disables pcrc0 reset.
  * \param[in]  Status: new state of the pcrc0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void pcrc0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x28,10,Status);

}

/**
  * \brief      Enables or disables soc_glue reset.
  * \param[in]  Status: new state of the soc_glue reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_glue_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x28,9,Status);

}

/**
  * \brief      Enables or disables idu reset.
  * \param[in]  Status: new state of the idu reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void idu_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x28,8,Status);

}

/**
  * \brief      Enables or disables xuc0 reset.
  * \param[in]  Status: new state of the xuc0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void xuc0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x28,4,Status);

}

/**
  * \brief      Enables or disables xec_gen20 reset.
  * \param[in]  Status: new state of the xec_gen20 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void xec_gen20_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x28,2,Status);

}

/**
  * \brief      Enables or disables gmc0 reset.
  * \param[in]  Status: new state of the gmc0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void gmc0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x28,1,Status);

}

/**
  * \brief      Enables or disables fft0 reset.
  * \param[in]  Status: new state of the fft0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void fft0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x28,0,Status);

}

/*******************************subm_reset_ctrl3 rst ctrl******************************************/

/**
  * \brief      Enables or disables atb2axi0 reset.
  * \param[in]  Status: new state of the atb2axi0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void atb2axi0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x2c,4,Status);

}

/**
  * \brief      Enables or disables sys_cache reset.
  * \param[in]  Status: new state of the sys_cache reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sys_cache_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x2c,3,Status);

}

/**
  * \brief      Enables or disables acc_udma1 reset.
  * \param[in]  Status: new state of the acc_udma1 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void acc_udma1_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x2c,2,Status);

}

/**
  * \brief      Enables or disables flt_macc_udma reset.
  * \param[in]  Status: new state of the flt_macc_udma reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void flt_macc_udma_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x2c,1,Status);

}

/**
  * \brief      Enables or disables acc_udma0 reset.
  * \param[in]  Status: new state of the acc_udma0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void acc_udma0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c880000,0x2c,0,Status);

}

/*******************************subm_reset_ctrl4 rst ctrl******************************************/

/*******************************subm_reset_ctrl5 rst ctrl******************************************/

/*******************************subm_reset_ctrl6 rst ctrl******************************************/

/*******************************subm_reset_ctrl7 rst ctrl******************************************/

/*******************************subm_clk_ctrl0 clk ctrl******************************************/

/**
  * \brief      Enables or disables qspi3 clock.
  * \param[in]  Status: new state of the qspi3 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi3_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,31,Status);

    #ifdef MISC_HAS_UDMA_QSPI3_HAS_CLK
    udma_qspi3_clk_en(Status);
    #endif

}

/**
  * \brief      Enables or disables qspi_xip2 clock.
  * \param[in]  Status: new state of the qspi_xip2 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi_xip2_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,30,Status);

}

/**
  * \brief      Enables or disables qspi_xip1 clock.
  * \param[in]  Status: new state of the qspi_xip1 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi_xip1_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,29,Status);

}

/**
  * \brief      Enables or disables qspi_xip0 clock.
  * \param[in]  Status: new state of the qspi_xip0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi_xip0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,28,Status);

}

/**
  * \brief      Enables or disables i2c3 clock.
  * \param[in]  Status: new state of the i2c3 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void i2c3_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,25,Status);

}

/**
  * \brief      Enables or disables i2c2 clock.
  * \param[in]  Status: new state of the i2c2 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void i2c2_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,24,Status);

}

/**
  * \brief      Enables or disables i2c1 clock.
  * \param[in]  Status: new state of the i2c1 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void i2c1_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,23,Status);

}

/**
  * \brief      Enables or disables i2c0 clock.
  * \param[in]  Status: new state of the i2c0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void i2c0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,22,Status);

}

/**
  * \brief      Enables or disables usart12 clock.
  * \param[in]  Status: new state of the usart12 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart12_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,21,Status);

}

/**
  * \brief      Enables or disables usart11 clock.
  * \param[in]  Status: new state of the usart11 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart11_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,20,Status);

}

/**
  * \brief      Enables or disables usart10 clock.
  * \param[in]  Status: new state of the usart10 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart10_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,19,Status);

}

/**
  * \brief      Enables or disables usart9 clock.
  * \param[in]  Status: new state of the usart9 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart9_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,18,Status);

}

/**
  * \brief      Enables or disables usart8 clock.
  * \param[in]  Status: new state of the usart8 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart8_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,17,Status);

}

/**
  * \brief      Enables or disables usart7 clock.
  * \param[in]  Status: new state of the usart7 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart7_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,16,Status);

}

/**
  * \brief      Enables or disables usart6 clock.
  * \param[in]  Status: new state of the usart6 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart6_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,15,Status);

}

/**
  * \brief      Enables or disables usart5 clock.
  * \param[in]  Status: new state of the usart5 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart5_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,14,Status);

}

/**
  * \brief      Enables or disables usart4 clock.
  * \param[in]  Status: new state of the usart4 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart4_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,13,Status);

}

/**
  * \brief      Enables or disables usart3 clock.
  * \param[in]  Status: new state of the usart3 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart3_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,12,Status);

}

/**
  * \brief      Enables or disables usart2 clock.
  * \param[in]  Status: new state of the usart2 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart2_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,11,Status);

}

/**
  * \brief      Enables or disables usart1 clock.
  * \param[in]  Status: new state of the usart1 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart1_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,10,Status);

}

/**
  * \brief      Enables or disables usart0 clock.
  * \param[in]  Status: new state of the usart0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,9,Status);

}

/**
  * \brief      Enables or disables opamp clock.
  * \param[in]  Status: new state of the opamp clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void opamp_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,6,Status);

}

/**
  * \brief      Enables or disables comp clock.
  * \param[in]  Status: new state of the comp clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void comp_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,5,Status);

}

/**
  * \brief      Enables or disables vref clock.
  * \param[in]  Status: new state of the vref clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void vref_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,4,Status);

}

/**
  * \brief      Enables or disables dac clock.
  * \param[in]  Status: new state of the dac clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void dac_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,3,Status);

}

/**
  * \brief      Enables or disables tsens clock.
  * \param[in]  Status: new state of the tsens clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void tsens_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,2,Status);

}

/**
  * \brief      Enables or disables adc clock.
  * \param[in]  Status: new state of the adc clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void adc_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,1,Status);

}

/**
  * \brief      Enables or disables pid0 clock.
  * \param[in]  Status: new state of the pid0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void pid0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x40,0,Status);

}

/*******************************subm_clk_ctrl1 clk ctrl******************************************/

/**
  * \brief      Enables or disables flt_macc0 clock.
  * \param[in]  Status: new state of the flt_macc0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void flt_macc0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,31,Status);

}

/**
  * \brief      Enables or disables filter0 clock.
  * \param[in]  Status: new state of the filter0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void filter0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,30,Status);

}

/**
  * \brief      Enables or disables nacc0 clock.
  * \param[in]  Status: new state of the nacc0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void nacc0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,29,Status);

}

/**
  * \brief      Enables or disables jpeg0 clock.
  * \param[in]  Status: new state of the jpeg0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void jpeg0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,28,Status);

}

/**
  * \brief      Enables or disables g2d0 clock.
  * \param[in]  Status: new state of the g2d0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void g2d0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,27,Status);

}

/**
  * \brief      Enables or disables dcmi0 clock.
  * \param[in]  Status: new state of the dcmi0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void dcmi0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,26,Status);

}

/**
  * \brief      Enables or disables disp0 clock.
  * \param[in]  Status: new state of the disp0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void disp0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,25,Status);

}

/**
  * \brief      Enables or disables i2c2icb0 clock.
  * \param[in]  Status: new state of the i2c2icb0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void i2c2icb0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,24,Status);

}

/**
  * \brief      Enables or disables lgpio0 clock.
  * \param[in]  Status: new state of the lgpio0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void lgpio0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,23,Status);

}

/**
  * \brief      Enables or disables advanced_timer15 clock.
  * \param[in]  Status: new state of the advanced_timer15 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer15_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,22,Status);

}

/**
  * \brief      Enables or disables advanced_timer14 clock.
  * \param[in]  Status: new state of the advanced_timer14 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer14_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,21,Status);

}

/**
  * \brief      Enables or disables advanced_timer13 clock.
  * \param[in]  Status: new state of the advanced_timer13 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer13_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,20,Status);

}

/**
  * \brief      Enables or disables advanced_timer12 clock.
  * \param[in]  Status: new state of the advanced_timer12 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer12_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,19,Status);

}

/**
  * \brief      Enables or disables advanced_timer11 clock.
  * \param[in]  Status: new state of the advanced_timer11 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer11_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,18,Status);

}

/**
  * \brief      Enables or disables advanced_timer10 clock.
  * \param[in]  Status: new state of the advanced_timer10 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer10_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,17,Status);

}

/**
  * \brief      Enables or disables advanced_timer9 clock.
  * \param[in]  Status: new state of the advanced_timer9 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer9_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,16,Status);

}

/**
  * \brief      Enables or disables advanced_timer8 clock.
  * \param[in]  Status: new state of the advanced_timer8 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer8_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,15,Status);

}

/**
  * \brief      Enables or disables advanced_timer7 clock.
  * \param[in]  Status: new state of the advanced_timer7 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer7_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,14,Status);

}

/**
  * \brief      Enables or disables advanced_timer6 clock.
  * \param[in]  Status: new state of the advanced_timer6 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer6_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,13,Status);

}

/**
  * \brief      Enables or disables advanced_timer5 clock.
  * \param[in]  Status: new state of the advanced_timer5 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer5_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,12,Status);

}

/**
  * \brief      Enables or disables advanced_timer4 clock.
  * \param[in]  Status: new state of the advanced_timer4 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer4_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,11,Status);

}

/**
  * \brief      Enables or disables advanced_timer3 clock.
  * \param[in]  Status: new state of the advanced_timer3 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer3_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,10,Status);

}

/**
  * \brief      Enables or disables advanced_timer2 clock.
  * \param[in]  Status: new state of the advanced_timer2 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer2_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,9,Status);

}

/**
  * \brief      Enables or disables advanced_timer1 clock.
  * \param[in]  Status: new state of the advanced_timer1 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer1_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,8,Status);

}

/**
  * \brief      Enables or disables advanced_timer0 clock.
  * \param[in]  Status: new state of the advanced_timer0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,7,Status);

}

/**
  * \brief      Enables or disables sai0 clock.
  * \param[in]  Status: new state of the sai0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sai0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,6,Status);

}

/**
  * \brief      Enables or disables xkan2 clock.
  * \param[in]  Status: new state of the xkan2 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void xkan2_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,5,Status);

}

/**
  * \brief      Enables or disables xkan1 clock.
  * \param[in]  Status: new state of the xkan1 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void xkan1_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,4,Status);

}

/**
  * \brief      Enables or disables xkan0 clock.
  * \param[in]  Status: new state of the xkan0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void xkan0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,3,Status);

}

/**
  * \brief      Enables or disables qspi6 clock.
  * \param[in]  Status: new state of the qspi6 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi6_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,2,Status);

}

/**
  * \brief      Enables or disables qspi5 clock.
  * \param[in]  Status: new state of the qspi5 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi5_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,1,Status);

}

/**
  * \brief      Enables or disables qspi4 clock.
  * \param[in]  Status: new state of the qspi4 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi4_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x44,0,Status);

}

/*******************************subm_clk_ctrl2 clk ctrl******************************************/

/**
  * \brief      Enables or disables ctc0 clock.
  * \param[in]  Status: new state of the ctc0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void ctc0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x48,31,Status);

}

/**
  * \brief      Enables or disables capc0 clock.
  * \param[in]  Status: new state of the capc0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void capc0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x48,30,Status);

}

/**
  * \brief      Enables or disables dfsdm0 clock.
  * \param[in]  Status: new state of the dfsdm0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void dfsdm0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x48,29,Status);

}

/**
  * \brief      Enables or disables cec0 clock.
  * \param[in]  Status: new state of the cec0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void cec0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x48,28,Status);

}

/**
  * \brief      Enables or disables swpmi0 clock.
  * \param[in]  Status: new state of the swpmi0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void swpmi0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x48,27,Status);

}

/**
  * \brief      Enables or disables spdifrx0 clock.
  * \param[in]  Status: new state of the spdifrx0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void spdifrx0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x48,26,Status);

}

/**
  * \brief      Enables or disables cordic0 clock.
  * \param[in]  Status: new state of the cordic0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void cordic0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x48,25,Status);

}

/**
  * \brief      Enables or disables mdios0 clock.
  * \param[in]  Status: new state of the mdios0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void mdios0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x48,24,Status);

}

/**
  * \brief      Enables or disables i3c0 clock.
  * \param[in]  Status: new state of the i3c0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void i3c0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x48,23,Status);

}

/**
  * \brief      Enables or disables hs_sdio0 clock.
  * \param[in]  Status: new state of the hs_sdio0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void hs_sdio0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x48,22,Status);

}

/**
  * \brief      Enables or disables sdio0 clock.
  * \param[in]  Status: new state of the sdio0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sdio0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x48,21,Status);

}

/**
  * \brief      Enables or disables iomux clock.
  * \param[in]  Status: new state of the iomux clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void iomux_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x48,20,Status);

}

/**
  * \brief      Enables or disables sys_udma clock.
  * \param[in]  Status: new state of the sys_udma clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sys_udma_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x48,19,Status);

}

/**
  * \brief      Enables or disables pcrc0 clock.
  * \param[in]  Status: new state of the pcrc0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void pcrc0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x48,10,Status);

}

/**
  * \brief      Enables or disables soc_glue clock.
  * \param[in]  Status: new state of the soc_glue clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_glue_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x48,9,Status);

}

/**
  * \brief      Enables or disables idu clock.
  * \param[in]  Status: new state of the idu clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void idu_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x48,8,Status);

}

/**
  * \brief      Enables or disables xuc0 clock.
  * \param[in]  Status: new state of the xuc0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void xuc0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x48,4,Status);

}

/**
  * \brief      Enables or disables xec_gen20 clock.
  * \param[in]  Status: new state of the xec_gen20 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void xec_gen20_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x48,2,Status);

}

/**
  * \brief      Enables or disables gmc0 clock.
  * \param[in]  Status: new state of the gmc0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void gmc0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x48,1,Status);

}

/**
  * \brief      Enables or disables fft0 clock.
  * \param[in]  Status: new state of the fft0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void fft0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x48,0,Status);

}

/*******************************subm_clk_ctrl3 clk ctrl******************************************/

/**
  * \brief      Enables or disables atb2axi0 clock.
  * \param[in]  Status: new state of the atb2axi0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void atb2axi0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x4c,4,Status);

}

/**
  * \brief      Enables or disables sys_cache clock.
  * \param[in]  Status: new state of the sys_cache clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sys_cache_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x4c,3,Status);

}

/**
  * \brief      Enables or disables acc_udma1 clock.
  * \param[in]  Status: new state of the acc_udma1 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void acc_udma1_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x4c,2,Status);

}

/**
  * \brief      Enables or disables flt_macc_udma clock.
  * \param[in]  Status: new state of the flt_macc_udma clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void flt_macc_udma_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x4c,1,Status);

}

/**
  * \brief      Enables or disables acc_udma0 clock.
  * \param[in]  Status: new state of the acc_udma0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void acc_udma0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c880000,0x4c,0,Status);

}

/*******************************subm_clk_ctrl4 clk ctrl******************************************/

/*******************************subm_clk_ctrl5 clk ctrl******************************************/

/*******************************subm_clk_ctrl6 clk ctrl******************************************/

/*******************************subm_clk_ctrl7 clk ctrl******************************************/

/**
  * \brief sys pll clk div2 div configuration
  * \param div_val: clk div number
  */
void sys_pll_clk_div2_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x104,div_val,0,1);
}

/**
  * \brief sys clk dft div div configuration
  * \param div_val: clk div number
  */
void sys_clk_dft_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x154,div_val,0,1);
}

/**
  * \brief sys intf clk dft div div configuration
  * \param div_val: clk div number
  */
void sys_intf_clk_dft_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x158,div_val,0,1);
}

/**
  * \brief pad clk dft div 1 div configuration
  * \param div_val: clk div number
  */
void pad_clk_dft_div_1_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x15c,div_val,0,1);
}

/**
  * \brief pad clk dft div 2 div configuration
  * \param div_val: clk div number
  */
void pad_clk_dft_div_2_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x160,div_val,0,1);
}

/**
  * \brief g2d0 clk i div configuration
  * \param div_val: clk div number
  */
void g2d0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x164,div_val,0,7);
}

/**
  * \brief jpeg0 clk i div configuration
  * \param div_val: clk div number
  */
void jpeg0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x168,div_val,0,7);
}

/**
  * \brief flt macc0 clk i div configuration
  * \param div_val: clk div number
  */
void flt_macc0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x16c,div_val,0,7);
}

/**
  * \brief fft0 clk i div configuration
  * \param div_val: clk div number
  */
void fft0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x170,div_val,0,7);
}

/**
  * \brief idu clk i div configuration
  * \param div_val: clk div number
  */
void idu_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x174,div_val,0,7);
}

/**
  * \brief soc glue clk i div configuration
  * \param div_val: clk div number
  */
void soc_glue_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x178,div_val,0,7);
}

/**
  * \brief hsm udma clk i div configuration
  * \param div_val: clk div number
  */
void hsm_udma_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x17c,div_val,0,7);
}

/**
  * \brief sys udma clk i div configuration
  * \param div_val: clk div number
  */
void sys_udma_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x180,div_val,0,7);
}

/**
  * \brief acc udma0 clk i div configuration
  * \param div_val: clk div number
  */
void acc_udma0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x184,div_val,0,7);
}

/**
  * \brief acc udma1 clk i div configuration
  * \param div_val: clk div number
  */
void acc_udma1_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x188,div_val,0,7);
}

/**
  * \brief flt macc udma clk i div configuration
  * \param div_val: clk div number
  */
void flt_macc_udma_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x18c,div_val,0,7);
}

/**
  * \brief atb2axi clk i div configuration
  * \param div_val: clk div number
  */
void atb2axi_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x190,div_val,0,7);
}

/**
  * \brief hsm rtc clk i div configuration
  * \param div_val: clk div number
  */
void hsm_rtc_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x194,div_val,0,7);
}

/**
  * \brief nacc0 clk i div configuration
  * \param div_val: clk div number
  */
void nacc0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x198,div_val,0,7);
}

/**
  * \brief filter0 clk i div configuration
  * \param div_val: clk div number
  */
void filter0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x19c,div_val,0,7);
}

/**
  * \brief iomux clk i div configuration
  * \param div_val: clk div number
  */
void iomux_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1a0,div_val,0,7);
}

/**
  * \brief usart0 clk i div configuration
  * \param div_val: clk div number
  */
void usart0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1a4,div_val,0,7);
}

/**
  * \brief usart0 intf clk i div configuration
  * \param div_val: clk div number
  */
void usart0_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1a8,div_val,0,7);
}

/**
  * \brief usart1 clk i div configuration
  * \param div_val: clk div number
  */
void usart1_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1ac,div_val,0,7);
}

/**
  * \brief usart1 intf clk i div configuration
  * \param div_val: clk div number
  */
void usart1_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1b0,div_val,0,7);
}

/**
  * \brief usart2 clk i div configuration
  * \param div_val: clk div number
  */
void usart2_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1b4,div_val,0,7);
}

/**
  * \brief usart2 intf clk i div configuration
  * \param div_val: clk div number
  */
void usart2_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1b8,div_val,0,7);
}

/**
  * \brief usart3 clk i div configuration
  * \param div_val: clk div number
  */
void usart3_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1bc,div_val,0,7);
}

/**
  * \brief usart3 intf clk i div configuration
  * \param div_val: clk div number
  */
void usart3_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1c0,div_val,0,7);
}

/**
  * \brief usart4 clk i div configuration
  * \param div_val: clk div number
  */
void usart4_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1c4,div_val,0,7);
}

/**
  * \brief usart4 intf clk i div configuration
  * \param div_val: clk div number
  */
void usart4_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1c8,div_val,0,7);
}

/**
  * \brief usart5 clk i div configuration
  * \param div_val: clk div number
  */
void usart5_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1cc,div_val,0,7);
}

/**
  * \brief usart5 intf clk i div configuration
  * \param div_val: clk div number
  */
void usart5_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1d0,div_val,0,7);
}

/**
  * \brief usart6 clk i div configuration
  * \param div_val: clk div number
  */
void usart6_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1d4,div_val,0,7);
}

/**
  * \brief usart6 intf clk i div configuration
  * \param div_val: clk div number
  */
void usart6_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1d8,div_val,0,7);
}

/**
  * \brief usart7 clk i div configuration
  * \param div_val: clk div number
  */
void usart7_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1dc,div_val,0,7);
}

/**
  * \brief usart7 intf clk i div configuration
  * \param div_val: clk div number
  */
void usart7_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1e0,div_val,0,7);
}

/**
  * \brief usart8 clk i div configuration
  * \param div_val: clk div number
  */
void usart8_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1e4,div_val,0,7);
}

/**
  * \brief usart8 intf clk i div configuration
  * \param div_val: clk div number
  */
void usart8_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1e8,div_val,0,7);
}

/**
  * \brief usart9 clk i div configuration
  * \param div_val: clk div number
  */
void usart9_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1ec,div_val,0,7);
}

/**
  * \brief usart9 intf clk i div configuration
  * \param div_val: clk div number
  */
void usart9_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1f0,div_val,0,7);
}

/**
  * \brief usart10 clk i div configuration
  * \param div_val: clk div number
  */
void usart10_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1f4,div_val,0,7);
}

/**
  * \brief usart10 intf clk i div configuration
  * \param div_val: clk div number
  */
void usart10_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1f8,div_val,0,7);
}

/**
  * \brief usart11 clk i div configuration
  * \param div_val: clk div number
  */
void usart11_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x1fc,div_val,0,7);
}

/**
  * \brief usart11 intf clk i div configuration
  * \param div_val: clk div number
  */
void usart11_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x200,div_val,0,7);
}

/**
  * \brief usart12 clk i div configuration
  * \param div_val: clk div number
  */
void usart12_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x204,div_val,0,7);
}

/**
  * \brief usart12 intf clk i div configuration
  * \param div_val: clk div number
  */
void usart12_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x208,div_val,0,7);
}

/**
  * \brief pid0 clk i div configuration
  * \param div_val: clk div number
  */
void pid0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x20c,div_val,0,7);
}

/**
  * \brief i2c0 clk i div configuration
  * \param div_val: clk div number
  */
void i2c0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x210,div_val,0,7);
}

/**
  * \brief i2c0 intf clk i div configuration
  * \param div_val: clk div number
  */
void i2c0_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x214,div_val,0,7);
}

/**
  * \brief i2c1 clk i div configuration
  * \param div_val: clk div number
  */
void i2c1_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x218,div_val,0,7);
}

/**
  * \brief i2c1 intf clk i div configuration
  * \param div_val: clk div number
  */
void i2c1_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x21c,div_val,0,7);
}

/**
  * \brief i2c2 clk i div configuration
  * \param div_val: clk div number
  */
void i2c2_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x220,div_val,0,7);
}

/**
  * \brief i2c2 intf clk i div configuration
  * \param div_val: clk div number
  */
void i2c2_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x224,div_val,0,7);
}

/**
  * \brief i2c3 clk i div configuration
  * \param div_val: clk div number
  */
void i2c3_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x228,div_val,0,7);
}

/**
  * \brief i2c3 intf clk i div configuration
  * \param div_val: clk div number
  */
void i2c3_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x22c,div_val,0,7);
}

/**
  * \brief i3c0 clk i div configuration
  * \param div_val: clk div number
  */
void i3c0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x230,div_val,0,7);
}

/**
  * \brief i3c0 intf clk i div configuration
  * \param div_val: clk div number
  */
void i3c0_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x234,div_val,0,7);
}

/**
  * \brief qspi xip0 clk i div configuration
  * \param div_val: clk div number
  */
void qspi_xip0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x238,div_val,0,7);
}

/**
  * \brief qspi xip0 intf clk i div configuration
  * \param div_val: clk div number
  */
void qspi_xip0_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x23c,div_val,0,7);
}

/**
  * \brief qspi xip1 clk i div configuration
  * \param div_val: clk div number
  */
void qspi_xip1_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x240,div_val,0,7);
}

/**
  * \brief qspi xip1 intf clk i div configuration
  * \param div_val: clk div number
  */
void qspi_xip1_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x244,div_val,0,7);
}

/**
  * \brief qspi xip2 clk i div configuration
  * \param div_val: clk div number
  */
void qspi_xip2_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x248,div_val,0,7);
}

/**
  * \brief qspi xip2 intf clk i div configuration
  * \param div_val: clk div number
  */
void qspi_xip2_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x24c,div_val,0,7);
}

/**
  * \brief qspi3 clk i div configuration
  * \param div_val: clk div number
  */
void qspi3_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x250,div_val,0,7);
}

/**
  * \brief qspi3 intf clk i div configuration
  * \param div_val: clk div number
  */
void qspi3_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x254,div_val,0,7);
}

/**
  * \brief qspi4 clk i div configuration
  * \param div_val: clk div number
  */
void qspi4_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x258,div_val,0,7);
}

/**
  * \brief qspi4 intf clk i div configuration
  * \param div_val: clk div number
  */
void qspi4_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x25c,div_val,0,7);
}

/**
  * \brief qspi5 clk i div configuration
  * \param div_val: clk div number
  */
void qspi5_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x260,div_val,0,7);
}

/**
  * \brief qspi5 intf clk i div configuration
  * \param div_val: clk div number
  */
void qspi5_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x264,div_val,0,7);
}

/**
  * \brief qspi6 clk i div configuration
  * \param div_val: clk div number
  */
void qspi6_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x268,div_val,0,7);
}

/**
  * \brief qspi6 intf clk i div configuration
  * \param div_val: clk div number
  */
void qspi6_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x26c,div_val,0,7);
}

/**
  * \brief xkan0 clk i div configuration
  * \param div_val: clk div number
  */
void xkan0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x270,div_val,0,7);
}

/**
  * \brief xkan0 intf clk i div configuration
  * \param div_val: clk div number
  */
void xkan0_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x274,div_val,0,7);
}

/**
  * \brief xkan1 clk i div configuration
  * \param div_val: clk div number
  */
void xkan1_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x278,div_val,0,7);
}

/**
  * \brief xkan1 intf clk i div configuration
  * \param div_val: clk div number
  */
void xkan1_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x27c,div_val,0,7);
}

/**
  * \brief xkan2 clk i div configuration
  * \param div_val: clk div number
  */
void xkan2_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x280,div_val,0,7);
}

/**
  * \brief xkan2 intf clk i div configuration
  * \param div_val: clk div number
  */
void xkan2_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x284,div_val,0,7);
}

/**
  * \brief sai0 clk i div configuration
  * \param div_val: clk div number
  */
void sai0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x288,div_val,0,7);
}

/**
  * \brief sai0 s0 intf clk i div configuration
  * \param div_val: clk div number
  */
void sai0_s0_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x28c,div_val,0,7);
}

/**
  * \brief sai0 s1 intf clk i div configuration
  * \param div_val: clk div number
  */
void sai0_s1_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x290,div_val,0,7);
}

/**
  * \brief sai0 s2 intf clk i div configuration
  * \param div_val: clk div number
  */
void sai0_s2_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x294,div_val,0,7);
}

/**
  * \brief sai0 s3 intf clk i div configuration
  * \param div_val: clk div number
  */
void sai0_s3_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x298,div_val,0,7);
}

/**
  * \brief lgpio0 clk i div configuration
  * \param div_val: clk div number
  */
void lgpio0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x29c,div_val,0,7);
}

/**
  * \brief advanced timer0 clk i div configuration
  * \param div_val: clk div number
  */
void advanced_timer0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2a0,div_val,0,7);
}

/**
  * \brief advanced timer1 clk i div configuration
  * \param div_val: clk div number
  */
void advanced_timer1_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2a4,div_val,0,7);
}

/**
  * \brief advanced timer2 clk i div configuration
  * \param div_val: clk div number
  */
void advanced_timer2_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2a8,div_val,0,7);
}

/**
  * \brief advanced timer3 clk i div configuration
  * \param div_val: clk div number
  */
void advanced_timer3_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2ac,div_val,0,7);
}

/**
  * \brief advanced timer4 clk i div configuration
  * \param div_val: clk div number
  */
void advanced_timer4_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2b0,div_val,0,7);
}

/**
  * \brief advanced timer5 clk i div configuration
  * \param div_val: clk div number
  */
void advanced_timer5_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2b4,div_val,0,7);
}

/**
  * \brief advanced timer6 clk i div configuration
  * \param div_val: clk div number
  */
void advanced_timer6_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2b8,div_val,0,7);
}

/**
  * \brief advanced timer7 clk i div configuration
  * \param div_val: clk div number
  */
void advanced_timer7_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2bc,div_val,0,7);
}

/**
  * \brief advanced timer8 clk i div configuration
  * \param div_val: clk div number
  */
void advanced_timer8_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2c0,div_val,0,7);
}

/**
  * \brief advanced timer9 clk i div configuration
  * \param div_val: clk div number
  */
void advanced_timer9_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2c4,div_val,0,7);
}

/**
  * \brief advanced timer10 clk i div configuration
  * \param div_val: clk div number
  */
void advanced_timer10_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2c8,div_val,0,7);
}

/**
  * \brief advanced timer11 clk i div configuration
  * \param div_val: clk div number
  */
void advanced_timer11_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2cc,div_val,0,7);
}

/**
  * \brief advanced timer12 clk i div configuration
  * \param div_val: clk div number
  */
void advanced_timer12_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2d0,div_val,0,7);
}

/**
  * \brief advanced timer13 clk i div configuration
  * \param div_val: clk div number
  */
void advanced_timer13_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2d4,div_val,0,7);
}

/**
  * \brief advanced timer14 clk i div configuration
  * \param div_val: clk div number
  */
void advanced_timer14_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2d8,div_val,0,7);
}

/**
  * \brief advanced timer15 clk i div configuration
  * \param div_val: clk div number
  */
void advanced_timer15_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2dc,div_val,0,7);
}

/**
  * \brief pcrc0 clk i div configuration
  * \param div_val: clk div number
  */
void pcrc0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2e0,div_val,0,7);
}

/**
  * \brief disp0 clk i div configuration
  * \param div_val: clk div number
  */
void disp0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2e4,div_val,0,7);
}

/**
  * \brief disp0 intf clk i div configuration
  * \param div_val: clk div number
  */
void disp0_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2e8,div_val,0,7);
}

/**
  * \brief dcmi0 clk i div configuration
  * \param div_val: clk div number
  */
void dcmi0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2ec,div_val,0,7);
}

/**
  * \brief dcmi0 intf clk i div configuration
  * \param div_val: clk div number
  */
void dcmi0_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2f0,div_val,0,7);
}

/**
  * \brief gmc0 clk i div configuration
  * \param div_val: clk div number
  */
void gmc0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2f4,div_val,0,7);
}

/**
  * \brief xec gen20 sys clk i div configuration
  * \param div_val: clk div number
  */
void xec_gen20_sys_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2f8,div_val,0,7);
}

/**
  * \brief xec gen2 sys clk i div configuration
  * \param div_val: clk div number
  */
void xec_gen2_sys_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x2fc,div_val,0,7);
}

/**
  * \brief rmii clk ref i div configuration
  * \param div_val: clk div number
  */
void rmii_clk_ref_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x300,div_val,0,7);
}

/**
  * \brief ptp ref clk i div configuration
  * \param div_val: clk div number
  */
void ptp_ref_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x304,div_val,0,7);
}

/**
  * \brief xuc0 clk i div configuration
  * \param div_val: clk div number
  */
void xuc0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x308,div_val,0,7);
}

/**
  * \brief xuc clk phy i div configuration
  * \param div_val: clk div number
  */
void xuc_clk_phy_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x30c,div_val,0,7);
}

/**
  * \brief usb top0 clk i div configuration
  * \param div_val: clk div number
  */
void usb_top0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x310,div_val,0,7);
}

/**
  * \brief usb top0 scan clk 480 div configuration
  * \param div_val: clk div number
  */
void usb_top0_scan_clk_480_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x314,div_val,0,7);
}

/**
  * \brief usb top clkcore i div configuration
  * \param div_val: clk div number
  */
void usb_top_clkcore_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x31c,div_val,0,7);
}

/**
  * \brief sdio0 clk i div configuration
  * \param div_val: clk div number
  */
void sdio0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x320,div_val,0,7);
}

/**
  * \brief sdio0 intf clk i div configuration
  * \param div_val: clk div number
  */
void sdio0_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x324,div_val,0,7);
}

/**
  * \brief hs sdio0 clk i div configuration
  * \param div_val: clk div number
  */
void hs_sdio0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x328,div_val,0,7);
}

/**
  * \brief hs sdio0 intf clk i div configuration
  * \param div_val: clk div number
  */
void hs_sdio0_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x32c,div_val,0,7);
}

/**
  * \brief mdios0 clk i div configuration
  * \param div_val: clk div number
  */
void mdios0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x330,div_val,0,7);
}

/**
  * \brief cordic0 clk i div configuration
  * \param div_val: clk div number
  */
void cordic0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x334,div_val,0,7);
}

/**
  * \brief spdifrx0 clk i div configuration
  * \param div_val: clk div number
  */
void spdifrx0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x338,div_val,0,7);
}

/**
  * \brief spdifrx0 intf clk i div configuration
  * \param div_val: clk div number
  */
void spdifrx0_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x33c,div_val,0,7);
}

/**
  * \brief swpmi0 clk i div configuration
  * \param div_val: clk div number
  */
void swpmi0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x340,div_val,0,7);
}

/**
  * \brief swpmi0 intf clk i div configuration
  * \param div_val: clk div number
  */
void swpmi0_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x344,div_val,0,7);
}

/**
  * \brief cec0 clk i div configuration
  * \param div_val: clk div number
  */
void cec0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x348,div_val,0,7);
}

/**
  * \brief cec0 intf clk i div configuration
  * \param div_val: clk div number
  */
void cec0_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x34c,div_val,0,7);
}

/**
  * \brief dfsdm0 clk i div configuration
  * \param div_val: clk div number
  */
void dfsdm0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x350,div_val,0,7);
}

/**
  * \brief dfsdm0 intf clk i div configuration
  * \param div_val: clk div number
  */
void dfsdm0_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x354,div_val,0,7);
}

/**
  * \brief capc0 clk i div configuration
  * \param div_val: clk div number
  */
void capc0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x358,div_val,0,7);
}

/**
  * \brief capc0 intf clk i div configuration
  * \param div_val: clk div number
  */
void capc0_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x35c,div_val,0,7);
}

/**
  * \brief basic timer0 clk i div configuration
  * \param div_val: clk div number
  */
void basic_timer0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x360,div_val,0,7);
}

/**
  * \brief acryp0 clk i div configuration
  * \param div_val: clk div number
  */
void acryp0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x364,div_val,0,7);
}

/**
  * \brief cryp0 clk i div configuration
  * \param div_val: clk div number
  */
void cryp0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x368,div_val,0,7);
}

/**
  * \brief hash0 clk i div configuration
  * \param div_val: clk div number
  */
void hash0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x36c,div_val,0,7);
}

/**
  * \brief trng0 clk i div configuration
  * \param div_val: clk div number
  */
void trng0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x370,div_val,0,7);
}

/**
  * \brief trng0 clk smp i div configuration
  * \param div_val: clk div number
  */
void trng0_clk_smp_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x374,div_val,0,7);
}

/**
  * \brief wwdg0 clk i div configuration
  * \param div_val: clk div number
  */
void wwdg0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x378,div_val,0,7);
}

/**
  * \brief wwdg1 clk i div configuration
  * \param div_val: clk div number
  */
void wwdg1_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x37c,div_val,0,7);
}

/**
  * \brief brom clk i div configuration
  * \param div_val: clk div number
  */
void brom_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x380,div_val,0,7);
}

/**
  * \brief tsens intf clk i div configuration
  * \param div_val: clk div number
  */
void tsens_intf_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x384,div_val,0,7);
}

/**
  * \brief adc clk i div configuration
  * \param div_val: clk div number
  */
void adc_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x388,div_val,0,7);
}

/**
  * \brief dac clk i div configuration
  * \param div_val: clk div number
  */
void dac_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x38c,div_val,0,7);
}

/**
  * \brief vref clk i div configuration
  * \param div_val: clk div number
  */
void vref_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x390,div_val,0,7);
}

/**
  * \brief tsens clk i div configuration
  * \param div_val: clk div number
  */
void tsens_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x394,div_val,0,7);
}

/**
  * \brief pvd clk i div configuration
  * \param div_val: clk div number
  */
void pvd_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x398,div_val,0,7);
}

/**
  * \brief comp clk i div configuration
  * \param div_val: clk div number
  */
void comp_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x39c,div_val,0,7);
}

/**
  * \brief opamp clk i div configuration
  * \param div_val: clk div number
  */
void opamp_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x3a0,div_val,0,7);
}

/**
  * \brief ctc0 clk i div configuration
  * \param div_val: clk div number
  */
void ctc0_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x3a4,div_val,0,7);
}

/**
  * \brief ctc0 ref clk i div configuration
  * \param div_val: clk div number
  */
void ctc0_ref_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c880000, 0x3a8,div_val,0,7);
}

/**
  * \brief      clear_reset_status.
  */
void clear_reset_status(void)
{
    REG32(0xf9c100000+0x0) |=BIT(31);
}

/**
  * \brief      Get the status_ of soc_c2_sysrstreq.
  * \retval     The status_ of soc_c2_sysrstreq.
  */
uint32_t get_status_soc_c2_sysrstreq(void)
{
    return REG32(0xf9c100000+0x0) & BIT(18);
}

/**
  * \brief      Get the status_ of soc_c2_sysrstreq.
  * \retval     The status_ of soc_c2_sysrstreq.
  */
uint32_t Get_status_soc_c2_sysrstreq(void)
{
    return REG32(0xf9c100000+0x0) & BIT(18);
}

/**
  * \brief      Get the status_ of soc_c1_sysrstreq.
  * \retval     The status_ of soc_c1_sysrstreq.
  */
uint32_t get_status_soc_c1_sysrstreq(void)
{
    return REG32(0xf9c100000+0x0) & BIT(17);
}

/**
  * \brief      Get the status_ of soc_c1_sysrstreq.
  * \retval     The status_ of soc_c1_sysrstreq.
  */
uint32_t Get_status_soc_c1_sysrstreq(void)
{
    return REG32(0xf9c100000+0x0) & BIT(17);
}

/**
  * \brief      Get the status_ of soc_c0_sysrstreq.
  * \retval     The status_ of soc_c0_sysrstreq.
  */
uint32_t get_status_soc_c0_sysrstreq(void)
{
    return REG32(0xf9c100000+0x0) & BIT(16);
}

/**
  * \brief      Get the status_ of soc_c0_sysrstreq.
  * \retval     The status_ of soc_c0_sysrstreq.
  */
uint32_t Get_status_soc_c0_sysrstreq(void)
{
    return REG32(0xf9c100000+0x0) & BIT(16);
}

/**
  * \brief      Get the status_ of soc_rcc_core2_rst_n.
  * \retval     The status_ of soc_rcc_core2_rst_n.
  */
uint32_t get_status_soc_rcc_core2_rst_n(void)
{
    return REG32(0xf9c100000+0x0) & BIT(15);
}

/**
  * \brief      Get the status_ of soc_rcc_core2_rst_n.
  * \retval     The status_ of soc_rcc_core2_rst_n.
  */
uint32_t Get_status_soc_rcc_core2_rst_n(void)
{
    return REG32(0xf9c100000+0x0) & BIT(15);
}

/**
  * \brief      Get the status_ of soc_rcc_core1_rst_n.
  * \retval     The status_ of soc_rcc_core1_rst_n.
  */
uint32_t get_status_soc_rcc_core1_rst_n(void)
{
    return REG32(0xf9c100000+0x0) & BIT(14);
}

/**
  * \brief      Get the status_ of soc_rcc_core1_rst_n.
  * \retval     The status_ of soc_rcc_core1_rst_n.
  */
uint32_t Get_status_soc_rcc_core1_rst_n(void)
{
    return REG32(0xf9c100000+0x0) & BIT(14);
}

/**
  * \brief      Get the status_ of soc_rcc_core0_rst_n.
  * \retval     The status_ of soc_rcc_core0_rst_n.
  */
uint32_t get_status_soc_rcc_core0_rst_n(void)
{
    return REG32(0xf9c100000+0x0) & BIT(13);
}

/**
  * \brief      Get the status_ of soc_rcc_core0_rst_n.
  * \retval     The status_ of soc_rcc_core0_rst_n.
  */
uint32_t Get_status_soc_rcc_core0_rst_n(void)
{
    return REG32(0xf9c100000+0x0) & BIT(13);
}

/**
  * \brief      Get the status_ of soc_rcc_bdrst_n.
  * \retval     The status_ of soc_rcc_bdrst_n.
  */
uint32_t get_status_soc_rcc_bdrst_n(void)
{
    return REG32(0xf9c100000+0x0) & BIT(12);
}

/**
  * \brief      Get the status_ of soc_rcc_bdrst_n.
  * \retval     The status_ of soc_rcc_bdrst_n.
  */
uint32_t Get_status_soc_rcc_bdrst_n(void)
{
    return REG32(0xf9c100000+0x0) & BIT(12);
}

/**
  * \brief      Get the status_ of iwdg0_iwdg_rst_o.
  * \retval     The status_ of iwdg0_iwdg_rst_o.
  */
uint32_t get_status_iwdg0_iwdg_rst_o(void)
{
    return REG32(0xf9c100000+0x0) & BIT(11);
}

/**
  * \brief      Get the status_ of iwdg0_iwdg_rst_o.
  * \retval     The status_ of iwdg0_iwdg_rst_o.
  */
uint32_t Get_status_iwdg0_iwdg_rst_o(void)
{
    return REG32(0xf9c100000+0x0) & BIT(11);
}

/**
  * \brief      Get the status_ of wwdg1_WDOGRES.
  * \retval     The status_ of wwdg1_WDOGRES.
  */
uint32_t get_status_wwdg1_wdogres(void)
{
    return REG32(0xf9c100000+0x0) & BIT(10);
}

/**
  * \brief      Get the status_ of wwdg1_WDOGRES.
  * \retval     The status_ of wwdg1_WDOGRES.
  */
uint32_t Get_status_wwdg1_WDOGRES(void)
{
    return REG32(0xf9c100000+0x0) & BIT(10);
}

/**
  * \brief      Get the status_ of wwdg0_WDOGRES.
  * \retval     The status_ of wwdg0_WDOGRES.
  */
uint32_t get_status_wwdg0_wdogres(void)
{
    return REG32(0xf9c100000+0x0) & BIT(9);
}

/**
  * \brief      Get the status_ of wwdg0_WDOGRES.
  * \retval     The status_ of wwdg0_WDOGRES.
  */
uint32_t Get_status_wwdg0_WDOGRES(void)
{
    return REG32(0xf9c100000+0x0) & BIT(9);
}

/**
  * \brief      Get the status_ of brom_cpu_rst_n_o.
  * \retval     The status_ of brom_cpu_rst_n_o.
  */
uint32_t get_status_brom_cpu_rst_n_o(void)
{
    return REG32(0xf9c100000+0x0) & BIT(8);
}

/**
  * \brief      Get the status_ of brom_cpu_rst_n_o.
  * \retval     The status_ of brom_cpu_rst_n_o.
  */
uint32_t Get_status_brom_cpu_rst_n_o(void)
{
    return REG32(0xf9c100000+0x0) & BIT(8);
}

/**
  * \brief      Get the status_ of cluster2_sysrstreq.
  * \retval     The status_ of cluster2_sysrstreq.
  */
uint32_t get_status_cluster2_sysrstreq(void)
{
    return REG32(0xf9c100000+0x0) & BIT(7);
}

/**
  * \brief      Get the status_ of cluster2_sysrstreq.
  * \retval     The status_ of cluster2_sysrstreq.
  */
uint32_t Get_status_cluster2_sysrstreq(void)
{
    return REG32(0xf9c100000+0x0) & BIT(7);
}

/**
  * \brief      Get the status_ of cluster1_sysrstreq.
  * \retval     The status_ of cluster1_sysrstreq.
  */
uint32_t get_status_cluster1_sysrstreq(void)
{
    return REG32(0xf9c100000+0x0) & BIT(6);
}

/**
  * \brief      Get the status_ of cluster1_sysrstreq.
  * \retval     The status_ of cluster1_sysrstreq.
  */
uint32_t Get_status_cluster1_sysrstreq(void)
{
    return REG32(0xf9c100000+0x0) & BIT(6);
}

/**
  * \brief      Get the status_ of core0_sysrstreq.
  * \retval     The status_ of core0_sysrstreq.
  */
uint32_t get_status_core0_sysrstreq(void)
{
    return REG32(0xf9c100000+0x0) & BIT(5);
}

/**
  * \brief      Get the status_ of core0_sysrstreq.
  * \retval     The status_ of core0_sysrstreq.
  */
uint32_t Get_status_core0_sysrstreq(void)
{
    return REG32(0xf9c100000+0x0) & BIT(5);
}

/**
  * \brief      Get the status_ of pudc_v33_FP.
  * \retval     The status_ of pudc_v33_FP.
  */
uint32_t get_status_pudc_v33_fp(void)
{
    return REG32(0xf9c100000+0x0) & BIT(4);
}

/**
  * \brief      Get the status_ of pudc_v33_FP.
  * \retval     The status_ of pudc_v33_FP.
  */
uint32_t Get_status_pudc_v33_FP(void)
{
    return REG32(0xf9c100000+0x0) & BIT(4);
}

/**
  * \brief      Get the status_ of por_aon.
  * \retval     The status_ of por_aon.
  */
uint32_t get_status_por_aon(void)
{
    return REG32(0xf9c100000+0x0) & BIT(3);
}

/**
  * \brief      Get the status_ of por_aon.
  * \retval     The status_ of por_aon.
  */
uint32_t Get_status_por_aon(void)
{
    return REG32(0xf9c100000+0x0) & BIT(3);
}

/**
  * \brief      Get the status_ of por_psi.
  * \retval     The status_ of por_psi.
  */
uint32_t get_status_por_psi(void)
{
    return REG32(0xf9c100000+0x0) & BIT(2);
}

/**
  * \brief      Get the status_ of por_psi.
  * \retval     The status_ of por_psi.
  */
uint32_t Get_status_por_psi(void)
{
    return REG32(0xf9c100000+0x0) & BIT(2);
}

/**
  * \brief      Get the status_ of por_sys.
  * \retval     The status_ of por_sys.
  */
uint32_t get_status_por_sys(void)
{
    return REG32(0xf9c100000+0x0) & BIT(1);
}

/**
  * \brief      Get the status_ of por_sys.
  * \retval     The status_ of por_sys.
  */
uint32_t Get_status_por_sys(void)
{
    return REG32(0xf9c100000+0x0) & BIT(1);
}

/**
  * \brief      Get the status_ of nrst.
  * \retval     The status_ of nrst.
  */
uint32_t get_status_nrst(void)
{
    return REG32(0xf9c100000+0x0) & BIT(0);
}

/**
  * \brief      Get the status_ of nrst.
  * \retval     The status_ of nrst.
  */
uint32_t Get_status_nrst(void)
{
    return REG32(0xf9c100000+0x0) & BIT(0);
}

/*******************************subm_reset_ctrl0 rst ctrl******************************************/

/**
  * \brief      Enables or disables lsi reset.
  * \param[in]  Status: new state of the lsi reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void lsi_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c100000,0x20,8,Status);

}

/**
  * \brief      Enables or disables ldo_1a reset.
  * \param[in]  Status: new state of the ldo_1a reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void ldo_1a_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c100000,0x20,7,Status);

}

/*******************************subm_reset_ctrl1 rst ctrl******************************************/

/*******************************subm_reset_ctrl2 rst ctrl******************************************/

/*******************************subm_reset_ctrl3 rst ctrl******************************************/

/**
  * \brief      Enables or disables iomux_aond reset.
  * \param[in]  Status: new state of the iomux_aond reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void iomux_aond_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c100000,0x2c,5,Status);

}

/*******************************subm_reset_ctrl4 rst ctrl******************************************/

/*******************************subm_reset_ctrl5 rst ctrl******************************************/

/*******************************subm_reset_ctrl6 rst ctrl******************************************/

/*******************************subm_reset_ctrl7 rst ctrl******************************************/

/*******************************subm_clk_ctrl0 clk ctrl******************************************/

/**
  * \brief      Enables or disables lsi clock.
  * \param[in]  Status: new state of the lsi clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void lsi_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c100000,0x40,8,Status);

}

/**
  * \brief      Enables or disables ldo_1a clock.
  * \param[in]  Status: new state of the ldo_1a clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void ldo_1a_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c100000,0x40,7,Status);

}

/*******************************subm_clk_ctrl1 clk ctrl******************************************/

/*******************************subm_clk_ctrl2 clk ctrl******************************************/

/*******************************subm_clk_ctrl3 clk ctrl******************************************/

/**
  * \brief      Enables or disables iomux_aond clock.
  * \param[in]  Status: new state of the iomux_aond clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void iomux_aond_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c100000,0x4c,5,Status);

}

/*******************************subm_clk_ctrl4 clk ctrl******************************************/

/*******************************subm_clk_ctrl5 clk ctrl******************************************/

/*******************************subm_clk_ctrl6 clk ctrl******************************************/

/*******************************subm_clk_ctrl7 clk ctrl******************************************/

/**
  * \brief hse div 512 clk d div configuration
  * \param div_val: clk div number
  */
void hse_div_512_clk_d_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c100000, 0x100,div_val,0,9);
}

/**
  * \brief aond sys clk div configuration
  * \param div_val: clk div number
  */
void aond_sys_clk_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c100000, 0x108,div_val,0,5);
}

/**
  * \brief clk tmr toggle div configuration
  * \param div_val: clk div number
  */
void clk_tmr_toggle_div(uint32_t div_val)
{
    misc_clk_div1(0xf9c100000, 0x114,div_val,0,7);
}

/*******************************subm_reset_ctrl0 rst ctrl******************************************/

/*******************************subm_reset_ctrl1 rst ctrl******************************************/

/*******************************subm_reset_ctrl2 rst ctrl******************************************/

/**
  * \brief      Enables or disables usb_top0 reset.
  * \param[in]  Status: new state of the usb_top0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usb_top0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c890000,0x28,5,Status);

}

/*******************************subm_reset_ctrl3 rst ctrl******************************************/

/*******************************subm_reset_ctrl4 rst ctrl******************************************/

/*******************************subm_reset_ctrl5 rst ctrl******************************************/

/*******************************subm_reset_ctrl6 rst ctrl******************************************/

/*******************************subm_reset_ctrl7 rst ctrl******************************************/

/*******************************subm_clk_ctrl0 clk ctrl******************************************/

/*******************************subm_clk_ctrl1 clk ctrl******************************************/

/*******************************subm_clk_ctrl2 clk ctrl******************************************/

/**
  * \brief      Enables or disables usb_top0 clock.
  * \param[in]  Status: new state of the usb_top0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usb_top0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c890000,0x48,5,Status);

}

/*******************************subm_clk_ctrl3 clk ctrl******************************************/

/*******************************subm_clk_ctrl4 clk ctrl******************************************/

/*******************************subm_clk_ctrl5 clk ctrl******************************************/

/*******************************subm_clk_ctrl6 clk ctrl******************************************/

/*******************************subm_clk_ctrl7 clk ctrl******************************************/

/*******************************subm_reset_ctrl0 rst ctrl******************************************/

/*******************************subm_reset_ctrl1 rst ctrl******************************************/

/*******************************subm_reset_ctrl2 rst ctrl******************************************/

/**
  * \brief      Enables or disables ddr_top0 reset.
  * \param[in]  Status: new state of the ddr_top0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void ddr_top0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9c4a0000,0x28,6,Status);

}

/*******************************subm_reset_ctrl3 rst ctrl******************************************/

/*******************************subm_reset_ctrl4 rst ctrl******************************************/

/*******************************subm_reset_ctrl5 rst ctrl******************************************/

/*******************************subm_reset_ctrl6 rst ctrl******************************************/

/*******************************subm_reset_ctrl7 rst ctrl******************************************/

/*******************************subm_clk_ctrl0 clk ctrl******************************************/

/*******************************subm_clk_ctrl1 clk ctrl******************************************/

/*******************************subm_clk_ctrl2 clk ctrl******************************************/

/**
  * \brief      Enables or disables ddr_top0 clock.
  * \param[in]  Status: new state of the ddr_top0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void ddr_top0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9c4a0000,0x48,6,Status);

}

/*******************************subm_clk_ctrl3 clk ctrl******************************************/

/*******************************subm_clk_ctrl4 clk ctrl******************************************/

/*******************************subm_clk_ctrl5 clk ctrl******************************************/

/*******************************subm_clk_ctrl6 clk ctrl******************************************/

/*******************************subm_clk_ctrl7 clk ctrl******************************************/

/*******************************subm_reset_ctrl0 rst ctrl******************************************/

/*******************************subm_reset_ctrl1 rst ctrl******************************************/

/*******************************subm_reset_ctrl2 rst ctrl******************************************/

/**
  * \brief      Enables or disables xec_gen21 reset.
  * \param[in]  Status: new state of the xec_gen21 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void xec_gen21_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0xf9cdb0000,0x28,3,Status);

}

/*******************************subm_reset_ctrl3 rst ctrl******************************************/

/*******************************subm_reset_ctrl4 rst ctrl******************************************/

/*******************************subm_reset_ctrl5 rst ctrl******************************************/

/*******************************subm_reset_ctrl6 rst ctrl******************************************/

/*******************************subm_reset_ctrl7 rst ctrl******************************************/

/*******************************subm_clk_ctrl0 clk ctrl******************************************/

/*******************************subm_clk_ctrl1 clk ctrl******************************************/

/*******************************subm_clk_ctrl2 clk ctrl******************************************/

/**
  * \brief      Enables or disables xec_gen21 clock.
  * \param[in]  Status: new state of the xec_gen21 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void xec_gen21_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0xf9cdb0000,0x48,3,Status);

}

/*******************************subm_clk_ctrl3 clk ctrl******************************************/

/*******************************subm_clk_ctrl4 clk ctrl******************************************/

/*******************************subm_clk_ctrl5 clk ctrl******************************************/

/*******************************subm_clk_ctrl6 clk ctrl******************************************/

/*******************************subm_clk_ctrl7 clk ctrl******************************************/

void all_clk_div(uint32_t div_val)
{

#ifdef MISC_HAS_SYS_PLL_CLK_DIV2_DIV
 sys_pll_clk_div2_div(div_val);
#endif

#ifdef MISC_HAS_SYS_CLK_DFT_DIV_DIV
 sys_clk_dft_div(div_val);
#endif

#ifdef MISC_HAS_SYS_INTF_CLK_DFT_DIV_DIV
 sys_intf_clk_dft_div(div_val);
#endif

#ifdef MISC_HAS_PAD_CLK_DFT_DIV_1_DIV
 pad_clk_dft_div_1_div(div_val);
#endif

#ifdef MISC_HAS_PAD_CLK_DFT_DIV_2_DIV
 pad_clk_dft_div_2_div(div_val);
#endif

#ifdef MISC_HAS_G2D0_CLK_DIV
 g2d0_clk_div(div_val);
#endif

#ifdef MISC_HAS_JPEG0_CLK_DIV
 jpeg0_clk_div(div_val);
#endif

#ifdef MISC_HAS_FLT_MACC0_CLK_DIV
 flt_macc0_clk_div(div_val);
#endif

#ifdef MISC_HAS_FFT0_CLK_DIV
 fft0_clk_div(div_val);
#endif

#ifdef MISC_HAS_IDU_CLK_DIV
 idu_clk_div(div_val);
#endif

#ifdef MISC_HAS_SOC_GLUE_CLK_DIV
 soc_glue_clk_div(div_val);
#endif

#ifdef MISC_HAS_HSM_UDMA_CLK_DIV
 hsm_udma_clk_div(div_val);
#endif

#ifdef MISC_HAS_SYS_UDMA_CLK_DIV
 sys_udma_clk_div(div_val);
#endif

#ifdef MISC_HAS_ACC_UDMA0_CLK_DIV
 acc_udma0_clk_div(div_val);
#endif

#ifdef MISC_HAS_ACC_UDMA1_CLK_DIV
 acc_udma1_clk_div(div_val);
#endif

#ifdef MISC_HAS_FLT_MACC_UDMA_CLK_DIV
 flt_macc_udma_clk_div(div_val);
#endif

#ifdef MISC_HAS_ATB2AXI_CLK_DIV
 atb2axi_clk_div(div_val);
#endif

#ifdef MISC_HAS_HSM_RTC_CLK_DIV
 hsm_rtc_clk_div(div_val);
#endif

#ifdef MISC_HAS_NACC0_CLK_DIV
 nacc0_clk_div(div_val);
#endif

#ifdef MISC_HAS_FILTER0_CLK_DIV
 filter0_clk_div(div_val);
#endif

#ifdef MISC_HAS_IOMUX_CLK_DIV
 iomux_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART1_CLK_DIV
 usart1_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART1_INTF_CLK_DIV
 usart1_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART2_CLK_DIV
 usart2_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART2_INTF_CLK_DIV
 usart2_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART3_CLK_DIV
 usart3_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART3_INTF_CLK_DIV
 usart3_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART4_CLK_DIV
 usart4_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART4_INTF_CLK_DIV
 usart4_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART5_CLK_DIV
 usart5_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART5_INTF_CLK_DIV
 usart5_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART6_CLK_DIV
 usart6_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART6_INTF_CLK_DIV
 usart6_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART7_CLK_DIV
 usart7_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART7_INTF_CLK_DIV
 usart7_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART8_CLK_DIV
 usart8_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART8_INTF_CLK_DIV
 usart8_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART9_CLK_DIV
 usart9_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART9_INTF_CLK_DIV
 usart9_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART10_CLK_DIV
 usart10_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART10_INTF_CLK_DIV
 usart10_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART11_CLK_DIV
 usart11_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART11_INTF_CLK_DIV
 usart11_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART12_CLK_DIV
 usart12_clk_div(div_val);
#endif

#ifdef MISC_HAS_USART12_INTF_CLK_DIV
 usart12_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_PID0_CLK_DIV
 pid0_clk_div(div_val);
#endif

#ifdef MISC_HAS_I2C0_CLK_DIV
 i2c0_clk_div(div_val);
#endif

#ifdef MISC_HAS_I2C0_INTF_CLK_DIV
 i2c0_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_I2C1_CLK_DIV
 i2c1_clk_div(div_val);
#endif

#ifdef MISC_HAS_I2C1_INTF_CLK_DIV
 i2c1_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_I2C2_CLK_DIV
 i2c2_clk_div(div_val);
#endif

#ifdef MISC_HAS_I2C2_INTF_CLK_DIV
 i2c2_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_I2C3_CLK_DIV
 i2c3_clk_div(div_val);
#endif

#ifdef MISC_HAS_I2C3_INTF_CLK_DIV
 i2c3_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_I3C0_CLK_DIV
 i3c0_clk_div(div_val);
#endif

#ifdef MISC_HAS_I3C0_INTF_CLK_DIV
 i3c0_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_QSPI_XIP0_CLK_DIV
 qspi_xip0_clk_div(div_val);
#endif

#ifdef MISC_HAS_QSPI_XIP0_INTF_CLK_DIV
 qspi_xip0_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_QSPI_XIP1_CLK_DIV
 qspi_xip1_clk_div(div_val);
#endif

#ifdef MISC_HAS_QSPI_XIP1_INTF_CLK_DIV
 qspi_xip1_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_QSPI_XIP2_CLK_DIV
 qspi_xip2_clk_div(div_val);
#endif

#ifdef MISC_HAS_QSPI_XIP2_INTF_CLK_DIV
 qspi_xip2_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_QSPI3_CLK_DIV
 qspi3_clk_div(div_val);
#endif

#ifdef MISC_HAS_QSPI3_INTF_CLK_DIV
 qspi3_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_QSPI4_CLK_DIV
 qspi4_clk_div(div_val);
#endif

#ifdef MISC_HAS_QSPI4_INTF_CLK_DIV
 qspi4_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_QSPI5_CLK_DIV
 qspi5_clk_div(div_val);
#endif

#ifdef MISC_HAS_QSPI5_INTF_CLK_DIV
 qspi5_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_QSPI6_CLK_DIV
 qspi6_clk_div(div_val);
#endif

#ifdef MISC_HAS_QSPI6_INTF_CLK_DIV
 qspi6_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_XKAN0_CLK_DIV
 xkan0_clk_div(div_val);
#endif

#ifdef MISC_HAS_XKAN0_INTF_CLK_DIV
 xkan0_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_XKAN1_CLK_DIV
 xkan1_clk_div(div_val);
#endif

#ifdef MISC_HAS_XKAN1_INTF_CLK_DIV
 xkan1_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_XKAN2_CLK_DIV
 xkan2_clk_div(div_val);
#endif

#ifdef MISC_HAS_XKAN2_INTF_CLK_DIV
 xkan2_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_SAI0_CLK_DIV
 sai0_clk_div(div_val);
#endif

#ifdef MISC_HAS_SAI0_S0_INTF_CLK_DIV
 sai0_s0_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_SAI0_S1_INTF_CLK_DIV
 sai0_s1_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_SAI0_S2_INTF_CLK_DIV
 sai0_s2_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_SAI0_S3_INTF_CLK_DIV
 sai0_s3_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_LGPIO0_CLK_DIV
 lgpio0_clk_div(div_val);
#endif

#ifdef MISC_HAS_ADVANCED_TIMER0_CLK_DIV
 advanced_timer0_clk_div(div_val);
#endif

#ifdef MISC_HAS_ADVANCED_TIMER1_CLK_DIV
 advanced_timer1_clk_div(div_val);
#endif

#ifdef MISC_HAS_ADVANCED_TIMER2_CLK_DIV
 advanced_timer2_clk_div(div_val);
#endif

#ifdef MISC_HAS_ADVANCED_TIMER3_CLK_DIV
 advanced_timer3_clk_div(div_val);
#endif

#ifdef MISC_HAS_ADVANCED_TIMER4_CLK_DIV
 advanced_timer4_clk_div(div_val);
#endif

#ifdef MISC_HAS_ADVANCED_TIMER5_CLK_DIV
 advanced_timer5_clk_div(div_val);
#endif

#ifdef MISC_HAS_ADVANCED_TIMER6_CLK_DIV
 advanced_timer6_clk_div(div_val);
#endif

#ifdef MISC_HAS_ADVANCED_TIMER7_CLK_DIV
 advanced_timer7_clk_div(div_val);
#endif

#ifdef MISC_HAS_ADVANCED_TIMER8_CLK_DIV
 advanced_timer8_clk_div(div_val);
#endif

#ifdef MISC_HAS_ADVANCED_TIMER9_CLK_DIV
 advanced_timer9_clk_div(div_val);
#endif

#ifdef MISC_HAS_ADVANCED_TIMER10_CLK_DIV
 advanced_timer10_clk_div(div_val);
#endif

#ifdef MISC_HAS_ADVANCED_TIMER11_CLK_DIV
 advanced_timer11_clk_div(div_val);
#endif

#ifdef MISC_HAS_ADVANCED_TIMER12_CLK_DIV
 advanced_timer12_clk_div(div_val);
#endif

#ifdef MISC_HAS_ADVANCED_TIMER13_CLK_DIV
 advanced_timer13_clk_div(div_val);
#endif

#ifdef MISC_HAS_ADVANCED_TIMER14_CLK_DIV
 advanced_timer14_clk_div(div_val);
#endif

#ifdef MISC_HAS_ADVANCED_TIMER15_CLK_DIV
 advanced_timer15_clk_div(div_val);
#endif

#ifdef MISC_HAS_PCRC0_CLK_DIV
 pcrc0_clk_div(div_val);
#endif

#ifdef MISC_HAS_DISP0_CLK_DIV
 disp0_clk_div(div_val);
#endif

#ifdef MISC_HAS_DISP0_INTF_CLK_DIV
 disp0_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_DCMI0_CLK_DIV
 dcmi0_clk_div(div_val);
#endif

#ifdef MISC_HAS_DCMI0_INTF_CLK_DIV
 dcmi0_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_GMC0_CLK_DIV
 gmc0_clk_div(div_val);
#endif

#ifdef MISC_HAS_XEC_GEN20_SYS_CLK_DIV
 xec_gen20_sys_clk_div(div_val);
#endif

#ifdef MISC_HAS_XEC_GEN2_SYS_CLK_DIV
 xec_gen2_sys_clk_div(div_val);
#endif

#ifdef MISC_HAS_RMII_CLK_REF_DIV
 rmii_clk_ref_div(div_val);
#endif

#ifdef MISC_HAS_PTP_REF_CLK_DIV
 ptp_ref_clk_div(div_val);
#endif

#ifdef MISC_HAS_XUC0_CLK_DIV
 xuc0_clk_div(div_val);
#endif

#ifdef MISC_HAS_XUC_CLK_PHY_DIV
 xuc_clk_phy_div(div_val);
#endif

#ifdef MISC_HAS_USB_TOP0_CLK_DIV
 usb_top0_clk_div(div_val);
#endif

#ifdef MISC_HAS_USB_TOP0_SCAN_CLK_480_DIV
 usb_top0_scan_clk_480_div(div_val);
#endif

#ifdef MISC_HAS_SDIO0_CLK_DIV
 sdio0_clk_div(div_val);
#endif

#ifdef MISC_HAS_SDIO0_INTF_CLK_DIV
 sdio0_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_HS_SDIO0_CLK_DIV
 hs_sdio0_clk_div(div_val);
#endif

#ifdef MISC_HAS_HS_SDIO0_INTF_CLK_DIV
 hs_sdio0_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_MDIOS0_CLK_DIV
 mdios0_clk_div(div_val);
#endif

#ifdef MISC_HAS_CORDIC0_CLK_DIV
 cordic0_clk_div(div_val);
#endif

#ifdef MISC_HAS_SPDIFRX0_CLK_DIV
 spdifrx0_clk_div(div_val);
#endif

#ifdef MISC_HAS_SPDIFRX0_INTF_CLK_DIV
 spdifrx0_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_SWPMI0_CLK_DIV
 swpmi0_clk_div(div_val);
#endif

#ifdef MISC_HAS_SWPMI0_INTF_CLK_DIV
 swpmi0_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_CEC0_CLK_DIV
 cec0_clk_div(div_val);
#endif

#ifdef MISC_HAS_CEC0_INTF_CLK_DIV
 cec0_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_DFSDM0_CLK_DIV
 dfsdm0_clk_div(div_val);
#endif

#ifdef MISC_HAS_DFSDM0_INTF_CLK_DIV
 dfsdm0_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_CAPC0_CLK_DIV
 capc0_clk_div(div_val);
#endif

#ifdef MISC_HAS_CAPC0_INTF_CLK_DIV
 capc0_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_BASIC_TIMER0_CLK_DIV
 basic_timer0_clk_div(div_val);
#endif

#ifdef MISC_HAS_ACRYP0_CLK_DIV
 acryp0_clk_div(div_val);
#endif

#ifdef MISC_HAS_CRYP0_CLK_DIV
 cryp0_clk_div(div_val);
#endif

#ifdef MISC_HAS_HASH0_CLK_DIV
 hash0_clk_div(div_val);
#endif

#ifdef MISC_HAS_TRNG0_CLK_DIV
 trng0_clk_div(div_val);
#endif

#ifdef MISC_HAS_TRNG0_CLK_SMP_DIV
 trng0_clk_smp_div(div_val);
#endif

#ifdef MISC_HAS_WWDG0_CLK_DIV
 wwdg0_clk_div(div_val);
#endif

#ifdef MISC_HAS_WWDG1_CLK_DIV
 wwdg1_clk_div(div_val);
#endif

#ifdef MISC_HAS_BROM_CLK_DIV
 brom_clk_div(div_val);
#endif

#ifdef MISC_HAS_TSENS_INTF_CLK_DIV
 tsens_intf_clk_div(div_val);
#endif

#ifdef MISC_HAS_ADC_CLK_DIV
 adc_clk_div(div_val);
#endif

#ifdef MISC_HAS_DAC_CLK_DIV
 dac_clk_div(div_val);
#endif

#ifdef MISC_HAS_VREF_CLK_DIV
 vref_clk_div(div_val);
#endif

#ifdef MISC_HAS_TSENS_CLK_DIV
 tsens_clk_div(div_val);
#endif

#ifdef MISC_HAS_PVD_CLK_DIV
 pvd_clk_div(div_val);
#endif

#ifdef MISC_HAS_COMP_CLK_DIV
 comp_clk_div(div_val);
#endif

#ifdef MISC_HAS_OPAMP_CLK_DIV
 opamp_clk_div(div_val);
#endif

#ifdef MISC_HAS_CTC0_CLK_DIV
 ctc0_clk_div(div_val);
#endif

#ifdef MISC_HAS_CTC0_REF_CLK_DIV
 ctc0_ref_clk_div(div_val);
#endif

#ifdef MISC_HAS_HSE_DIV_512_CLK_D_DIV
 hse_div_512_clk_d_div(div_val);
#endif

#ifdef MISC_HAS_AOND_SYS_CLK_DIV
 aond_sys_clk_div(div_val);
#endif

#ifdef MISC_HAS_CLK_TMR_TOGGLE_DIV
 clk_tmr_toggle_div(div_val);
#endif

}

/**
  * \brief  qspi_xip2_frtdec_abort_event configuration.
  * \param[in]  Status: new state of the misc_ctrl0.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi_xip2_frtdec_abort_event(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf89010000 + 0xc80) |= (1<<1);
     else
      REG32(0xf89010000 + 0xc80) &= ~(1<<1);
}

/**
  * \brief  qspi_xip0_frtdec_abort_event configuration.
  * \param[in]  Status: new state of the misc_ctrl0.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi_xip0_frtdec_abort_event(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf89010000 + 0xc80) |= (1<<0);
     else
      REG32(0xf89010000 + 0xc80) &= ~(1<<0);
}

/**
  * \brief      sys_pll_clk_s select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg SYS_PLL_CLK_S_MUX_SEL_HSI
  *     \arg SYS_PLL_CLK_S_MUX_SEL_HSE
  *     \arg SYS_PLL_CLK_S_MUX_SEL_CLK_IN1
  *     \arg SYS_PLL_CLK_S_MUX_SEL_CLK_IN2
  */

void sys_pll_clk_s_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c880000+0x100) = src_sel<<0;
}

/**
  * \brief      core1_pll_clk_s select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg CORE1_PLL_CLK_S_MUX_SEL_HSI
  *     \arg CORE1_PLL_CLK_S_MUX_SEL_HSE
  *     \arg CORE1_PLL_CLK_S_MUX_SEL_CLK_IN1
  *     \arg CORE1_PLL_CLK_S_MUX_SEL_CLK_IN2
  */

void core1_pll_clk_s_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c880000+0x108) = src_sel<<0;
}

/**
  * \brief      xuc_pll_clk_s select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg XUC_PLL_CLK_S_MUX_SEL_HSI
  *     \arg XUC_PLL_CLK_S_MUX_SEL_HSE
  *     \arg XUC_PLL_CLK_S_MUX_SEL_CLK_IN1
  *     \arg XUC_PLL_CLK_S_MUX_SEL_CLK_IN2
  */

void xuc_pll_clk_s_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c880000+0x10c) = src_sel<<0;
}

/**
  * \brief      sys_clk select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg SYS_CLK_MUX_SEL_HSI
  *     \arg SYS_CLK_MUX_SEL_HSE
  *     \arg SYS_CLK_MUX_SEL_SYS_PLL_CLK
  *     \arg SYS_CLK_MUX_SEL_SYS_PLL_CLK_DIV2
  *     \arg SYS_CLK_MUX_SEL_CORE1_PLL_CLK
  *     \arg SYS_CLK_MUX_SEL_XUC_PLL_CLK
  */

void sys_clk_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c880000+0x110) = src_sel<<0;
}

/**
  * \brief      sys_intf_clk select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg SYS_INTF_CLK_MUX_SEL_HSI
  *     \arg SYS_INTF_CLK_MUX_SEL_HSE
  *     \arg SYS_INTF_CLK_MUX_SEL_SYS_PLL_CLK
  *     \arg SYS_INTF_CLK_MUX_SEL_SYS_PLL_CLK_DIV2
  *     \arg SYS_INTF_CLK_MUX_SEL_CORE1_PLL_CLK
  *     \arg SYS_INTF_CLK_MUX_SEL_XUC_PLL_CLK
  */

void sys_intf_clk_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c880000+0x114) = src_sel<<0;
}

/**
  * \brief      cluster1_clk select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg CLUSTER1_CLK_MUX_SEL_HSI
  *     \arg CLUSTER1_CLK_MUX_SEL_HSE
  *     \arg CLUSTER1_CLK_MUX_SEL_SYS_PLL_CLK
  *     \arg CLUSTER1_CLK_MUX_SEL_CORE1_PLL_CLK
  *     \arg CLUSTER1_CLK_MUX_SEL_XUC_PLL_CLK
  */

void cluster1_clk_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c880000+0x118) = src_sel<<0;
}

/**
  * \brief      cluster2_clk select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg CLUSTER2_CLK_MUX_SEL_HSI
  *     \arg CLUSTER2_CLK_MUX_SEL_HSE
  *     \arg CLUSTER2_CLK_MUX_SEL_SYS_PLL_CLK
  *     \arg CLUSTER2_CLK_MUX_SEL_CORE1_PLL_CLK
  *     \arg CLUSTER2_CLK_MUX_SEL_XUC_PLL_CLK
  */

void cluster2_clk_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c880000+0x11c) = src_sel<<0;
}

/**
  * \brief      nacc0_clk_s select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg NACC0_CLK_S_MUX_SEL_HSI
  *     \arg NACC0_CLK_S_MUX_SEL_HSE
  *     \arg NACC0_CLK_S_MUX_SEL_SYS_PLL_CLK
  *     \arg NACC0_CLK_S_MUX_SEL_CORE1_PLL_CLK
  *     \arg NACC0_CLK_S_MUX_SEL_XUC_PLL_CLK
  */

void nacc0_clk_s_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c880000+0x120) = src_sel<<0;
}

/**
  * \brief      sai0_s0_clk_s select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg SAI0_S0_CLK_S_MUX_SEL_HSI
  *     \arg SAI0_S0_CLK_S_MUX_SEL_SYS_PLL_CLK
  *     \arg SAI0_S0_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2
  *     \arg SAI0_S0_CLK_S_MUX_SEL_CORE1_PLL_CLK
  *     \arg SAI0_S0_CLK_S_MUX_SEL_XUC_PLL_CLK
  *     \arg SAI0_S0_CLK_S_MUX_SEL_CLK_IN1
  *     \arg SAI0_S0_CLK_S_MUX_SEL_CLK_IN2
  *     \arg SAI0_S0_CLK_S_MUX_SEL_CLK_IN3
  *     \arg SAI0_S0_CLK_S_MUX_SEL_CLK_IN4
  */

void sai0_s0_clk_s_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c880000+0x124) = src_sel<<0;
}

/**
  * \brief      sai0_s1_clk_s select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg SAI0_S1_CLK_S_MUX_SEL_HSI
  *     \arg SAI0_S1_CLK_S_MUX_SEL_SYS_PLL_CLK
  *     \arg SAI0_S1_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2
  *     \arg SAI0_S1_CLK_S_MUX_SEL_CORE1_PLL_CLK
  *     \arg SAI0_S1_CLK_S_MUX_SEL_XUC_PLL_CLK
  *     \arg SAI0_S1_CLK_S_MUX_SEL_CLK_IN1
  *     \arg SAI0_S1_CLK_S_MUX_SEL_CLK_IN2
  *     \arg SAI0_S1_CLK_S_MUX_SEL_CLK_IN3
  *     \arg SAI0_S1_CLK_S_MUX_SEL_CLK_IN4
  */

void sai0_s1_clk_s_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c880000+0x128) = src_sel<<0;
}

/**
  * \brief      sai0_s2_clk_s select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg SAI0_S2_CLK_S_MUX_SEL_HSI
  *     \arg SAI0_S2_CLK_S_MUX_SEL_SYS_PLL_CLK
  *     \arg SAI0_S2_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2
  *     \arg SAI0_S2_CLK_S_MUX_SEL_CORE1_PLL_CLK
  *     \arg SAI0_S2_CLK_S_MUX_SEL_XUC_PLL_CLK
  *     \arg SAI0_S2_CLK_S_MUX_SEL_CLK_IN1
  *     \arg SAI0_S2_CLK_S_MUX_SEL_CLK_IN2
  *     \arg SAI0_S2_CLK_S_MUX_SEL_CLK_IN3
  *     \arg SAI0_S2_CLK_S_MUX_SEL_CLK_IN4
  */

void sai0_s2_clk_s_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c880000+0x12c) = src_sel<<0;
}

/**
  * \brief      sai0_s3_clk_s select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg SAI0_S3_CLK_S_MUX_SEL_HSI
  *     \arg SAI0_S3_CLK_S_MUX_SEL_SYS_PLL_CLK
  *     \arg SAI0_S3_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2
  *     \arg SAI0_S3_CLK_S_MUX_SEL_CORE1_PLL_CLK
  *     \arg SAI0_S3_CLK_S_MUX_SEL_XUC_PLL_CLK
  *     \arg SAI0_S3_CLK_S_MUX_SEL_CLK_IN1
  *     \arg SAI0_S3_CLK_S_MUX_SEL_CLK_IN2
  *     \arg SAI0_S3_CLK_S_MUX_SEL_CLK_IN3
  *     \arg SAI0_S3_CLK_S_MUX_SEL_CLK_IN4
  */

void sai0_s3_clk_s_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c880000+0x130) = src_sel<<0;
}

/**
  * \brief      spdifrx0_clk_s select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg SPDIFRX0_CLK_S_MUX_SEL_HSI
  *     \arg SPDIFRX0_CLK_S_MUX_SEL_SYS_PLL_CLK
  *     \arg SPDIFRX0_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2
  *     \arg SPDIFRX0_CLK_S_MUX_SEL_CORE1_PLL_CLK
  *     \arg SPDIFRX0_CLK_S_MUX_SEL_XUC_PLL_CLK
  *     \arg SPDIFRX0_CLK_S_MUX_SEL_CLK_IN1
  *     \arg SPDIFRX0_CLK_S_MUX_SEL_CLK_IN2
  *     \arg SPDIFRX0_CLK_S_MUX_SEL_CLK_IN3
  *     \arg SPDIFRX0_CLK_S_MUX_SEL_CLK_IN4
  */

void spdifrx0_clk_s_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c880000+0x134) = src_sel<<0;
}

/**
  * \brief      disp_pixel_clk_s select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg DISP_PIXEL_CLK_S_MUX_SEL_HSI
  *     \arg DISP_PIXEL_CLK_S_MUX_SEL_SYS_PLL_CLK
  *     \arg DISP_PIXEL_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2
  *     \arg DISP_PIXEL_CLK_S_MUX_SEL_CORE1_PLL_CLK
  *     \arg DISP_PIXEL_CLK_S_MUX_SEL_XUC_PLL_CLK
  *     \arg DISP_PIXEL_CLK_S_MUX_SEL_CLK_IN1
  *     \arg DISP_PIXEL_CLK_S_MUX_SEL_CLK_IN2
  */

void disp_pixel_clk_s_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c880000+0x138) = src_sel<<0;
}

/**
  * \brief      dcmi_pixel_clk_s select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg DCMI_PIXEL_CLK_S_MUX_SEL_HSI
  *     \arg DCMI_PIXEL_CLK_S_MUX_SEL_SYS_PLL_CLK
  *     \arg DCMI_PIXEL_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2
  *     \arg DCMI_PIXEL_CLK_S_MUX_SEL_CORE1_PLL_CLK
  *     \arg DCMI_PIXEL_CLK_S_MUX_SEL_XUC_PLL_CLK
  *     \arg DCMI_PIXEL_CLK_S_MUX_SEL_CLK_IN1
  *     \arg DCMI_PIXEL_CLK_S_MUX_SEL_CLK_IN2
  */

void dcmi_pixel_clk_s_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c880000+0x13c) = src_sel<<0;
}

/**
  * \brief      xec_sys_clk_s select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg XEC_SYS_CLK_S_MUX_SEL_HSI
  *     \arg XEC_SYS_CLK_S_MUX_SEL_SYS_PLL_CLK
  *     \arg XEC_SYS_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2
  *     \arg XEC_SYS_CLK_S_MUX_SEL_CORE1_PLL_CLK
  *     \arg XEC_SYS_CLK_S_MUX_SEL_XUC_PLL_CLK
  *     \arg XEC_SYS_CLK_S_MUX_SEL_CLK_IN1
  *     \arg XEC_SYS_CLK_S_MUX_SEL_CLK_IN2
  */

void xec_sys_clk_s_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c880000+0x140) = src_sel<<0;
}

/**
  * \brief      xec_rmii_clk_s select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg XEC_RMII_CLK_S_MUX_SEL_HSI
  *     \arg XEC_RMII_CLK_S_MUX_SEL_SYS_PLL_CLK
  *     \arg XEC_RMII_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2
  *     \arg XEC_RMII_CLK_S_MUX_SEL_CORE1_PLL_CLK
  *     \arg XEC_RMII_CLK_S_MUX_SEL_XUC_PLL_CLK
  *     \arg XEC_RMII_CLK_S_MUX_SEL_CLK_IN1
  *     \arg XEC_RMII_CLK_S_MUX_SEL_CLK_IN2
  */

void xec_rmii_clk_s_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c880000+0x144) = src_sel<<0;
}

/**
  * \brief      xuc_clk_s select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg XUC_CLK_S_MUX_SEL_HSI
  *     \arg XUC_CLK_S_MUX_SEL_SYS_PLL_CLK
  *     \arg XUC_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2
  *     \arg XUC_CLK_S_MUX_SEL_CORE1_PLL_CLK
  *     \arg XUC_CLK_S_MUX_SEL_XUC_PLL_CLK
  *     \arg XUC_CLK_S_MUX_SEL_CLK_IN1
  *     \arg XUC_CLK_S_MUX_SEL_CLK_IN2
  */

void xuc_clk_s_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c880000+0x148) = src_sel<<0;
}

/**
  * \brief      bkdr_efuse_clk_s select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg BKDR_EFUSE_CLK_S_MUX_SEL_HSI
  *     \arg BKDR_EFUSE_CLK_S_MUX_SEL_HSE
  *     \arg BKDR_EFUSE_CLK_S_MUX_SEL_CLK_IN1
  *     \arg BKDR_EFUSE_CLK_S_MUX_SEL_CLK_IN2
  */

void bkdr_efuse_clk_s_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c880000+0x14c) = src_sel<<0;
}

/**
  * \brief      ctc0_clk_s select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg CTC0_CLK_S_MUX_SEL_LSI
  *     \arg CTC0_CLK_S_MUX_SEL_LSE
  *     \arg CTC0_CLK_S_MUX_SEL_HSI
  *     \arg CTC0_CLK_S_MUX_SEL_HSE
  *     \arg CTC0_CLK_S_MUX_SEL_SYS_PLL_CLK
  *     \arg CTC0_CLK_S_MUX_SEL_CORE1_PLL_CLK
  *     \arg CTC0_CLK_S_MUX_SEL_XUC_PLL_CLK
  *     \arg CTC0_CLK_S_MUX_SEL_CLK_IN1
  *     \arg CTC0_CLK_S_MUX_SEL_CLK_IN2
  *     \arg CTC0_CLK_S_MUX_SEL_CLK_IN3
  *     \arg CTC0_CLK_S_MUX_SEL_CLK_IN4
  */

void ctc0_clk_s_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c880000+0x150) = src_sel<<0;
}

/**
  * \brief      usb_top_extrefclk_i select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg USB_TOP_EXTREFCLK_I_MUX_SEL_HSE
  *     \arg USB_TOP_EXTREFCLK_I_MUX_SEL_XUC_PLL_CLK
  *     \arg USB_TOP_EXTREFCLK_I_MUX_SEL_CLK_IN1
  *     \arg USB_TOP_EXTREFCLK_I_MUX_SEL_CLK_IN2
  *     \arg USB_TOP_EXTREFCLK_I_MUX_SEL_CLK_IN3
  *     \arg USB_TOP_EXTREFCLK_I_MUX_SEL_CLK_IN4
  */

void usb_top_extrefclk_i_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c880000+0x318) = src_sel<<0;
}

/**
  * \brief      Enables or disables pll_ctrl0_sys_pll_clk.
  * \param[in]  Status: new state of the pll_ctrl0_sys_pll_clk.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void pll_ctrl0_sys_pll_clk_bp(ControlStatus Status)
{
    if(Status == ENABLE)
    REG32(0xf9c880000 + 0x78) |= (1<<24);
    else
    REG32(0xf9c880000 + 0x78) &= ~(1<<24);
}

/**
  * \brief    Get pll_ctrl0_sys_pll_clk lock status.
  * \retval SET: the specified PLL is LOCK.
  * \retval RESET: the specified PLL is UNLOCK.
  */

uint32_t pll_ctrl0_sys_pll_clk_lock(void)
{
    return REG32(0xf9c880000 + 0x78) & (1<<25);
}

/**
  * \brief      Enables or disables pll_ctrl1_core1_pll_clk.
  * \param[in]  Status: new state of the pll_ctrl1_core1_pll_clk.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void pll_ctrl1_core1_pll_clk_bp(ControlStatus Status)
{
    if(Status == ENABLE)
    REG32(0xf9c880000 + 0x7c) |= (1<<24);
    else
    REG32(0xf9c880000 + 0x7c) &= ~(1<<24);
}

/**
  * \brief    Get pll_ctrl1_core1_pll_clk lock status.
  * \retval SET: the specified PLL is LOCK.
  * \retval RESET: the specified PLL is UNLOCK.
  */

uint32_t pll_ctrl1_core1_pll_clk_lock(void)
{
    return REG32(0xf9c880000 + 0x7c) & (1<<25);
}

/**
  * \brief      Enables or disables pll_ctrl2_xuc_pll_clk.
  * \param[in]  Status: new state of the pll_ctrl2_xuc_pll_clk.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void pll_ctrl2_xuc_pll_clk_bp(ControlStatus Status)
{
    if(Status == ENABLE)
    REG32(0xf9c880000 + 0x80) |= (1<<24);
    else
    REG32(0xf9c880000 + 0x80) &= ~(1<<24);
}

/**
  * \brief    Get pll_ctrl2_xuc_pll_clk lock status.
  * \retval SET: the specified PLL is LOCK.
  * \retval RESET: the specified PLL is UNLOCK.
  */

uint32_t pll_ctrl2_xuc_pll_clk_lock(void)
{
    return REG32(0xf9c880000 + 0x80) & (1<<25);
}

/**
  * \brief  dbg_bk_en configuration.
  * \param[in]  Status: new state of the misc_ctrl0.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void dbg_bk_en(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc80) |= (1<<2);
     else
      REG32(0xf9c880000 + 0xc80) &= ~(1<<2);
}

/**
  * \brief  dbg_jtag_dwbypass configuration.
  * \param[in]  Status: new state of the misc_ctrl0.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void dbg_jtag_dwbypass(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc80) |= (1<<1);
     else
      REG32(0xf9c880000 + 0xc80) &= ~(1<<1);
}

/**
  * \brief Get flag bit of dbg_jtag_dwen.
  */
uint32_t dbg_jtag_dwen(void)
{
    return REG32(0xf9c880000 + 0xc80) & BIT(0);
}

/**
  * \brief  core0_dcache_disable_init configuration.
  * \param[in]  Status: new state of the misc_ctrl1.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void core0_dcache_disable_init(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc84) |= (1<<2);
     else
      REG32(0xf9c880000 + 0xc84) &= ~(1<<2);
}

/**
  * \brief  core0_icache_disable_init configuration.
  * \param[in]  Status: new state of the misc_ctrl1.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void core0_icache_disable_init(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc84) |= (1<<1);
     else
      REG32(0xf9c880000 + 0xc84) &= ~(1<<1);
}

/**
  * \brief  core0_override_dm_sleep configuration.
  * \param[in]  Status: new state of the misc_ctrl1.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void core0_override_dm_sleep(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc84) |= (1<<0);
     else
      REG32(0xf9c880000 + 0xc84) &= ~(1<<0);
}

/**
  * \brief   hse_ds configuration.
  * \param[in]  val: this is the value of hse_ds .
  */
void hse_ds(uint32_t val)
{
    REG32(0xf9c880000 + 0xc88) &= ~(BITS(0,3));
    REG32(0xf9c880000 + 0xc88) |= (val<<0);
}

/**
  * \brief   testmux_d_test_sel configuration.
  * \param[in]  val: this is the value of testmux_d_test_sel .
  */
void testmux_d_test_sel(uint32_t val)
{
    REG32(0xf9c880000 + 0xc8c) &= ~(BITS(2,6));
    REG32(0xf9c880000 + 0xc8c) |= (val<<2);
}

/**
  * \brief  testmux_d_testmux_bypass_mode configuration.
  * \param[in]  Status: new state of the misc_ctrl3.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void testmux_d_testmux_bypass_mode(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc8c) |= (1<<1);
     else
      REG32(0xf9c880000 + 0xc8c) &= ~(1<<1);
}

/**
  * \brief  testmux_d_test_en configuration.
  * \param[in]  Status: new state of the misc_ctrl3.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void testmux_d_test_en(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc8c) |= (1<<0);
     else
      REG32(0xf9c880000 + 0xc8c) &= ~(1<<0);
}

/**
  * \brief  qspi6_flash_spare_sel configuration.
  * \param[in]  Status: new state of the misc_ctrl4.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi6_flash_spare_sel(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc90) |= (1<<13);
     else
      REG32(0xf9c880000 + 0xc90) &= ~(1<<13);
}

/**
  * \brief  qspi6_flash_dw32_sel configuration.
  * \param[in]  Status: new state of the misc_ctrl4.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi6_flash_dw32_sel(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc90) |= (1<<12);
     else
      REG32(0xf9c880000 + 0xc90) &= ~(1<<12);
}

/**
  * \brief  qspi5_flash_spare_sel configuration.
  * \param[in]  Status: new state of the misc_ctrl4.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi5_flash_spare_sel(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc90) |= (1<<11);
     else
      REG32(0xf9c880000 + 0xc90) &= ~(1<<11);
}

/**
  * \brief  qspi5_flash_dw32_sel configuration.
  * \param[in]  Status: new state of the misc_ctrl4.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi5_flash_dw32_sel(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc90) |= (1<<10);
     else
      REG32(0xf9c880000 + 0xc90) &= ~(1<<10);
}

/**
  * \brief  qspi4_flash_spare_sel configuration.
  * \param[in]  Status: new state of the misc_ctrl4.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi4_flash_spare_sel(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc90) |= (1<<9);
     else
      REG32(0xf9c880000 + 0xc90) &= ~(1<<9);
}

/**
  * \brief  qspi4_flash_dw32_sel configuration.
  * \param[in]  Status: new state of the misc_ctrl4.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi4_flash_dw32_sel(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc90) |= (1<<8);
     else
      REG32(0xf9c880000 + 0xc90) &= ~(1<<8);
}

/**
  * \brief  qspi3_flash_spare_sel configuration.
  * \param[in]  Status: new state of the misc_ctrl4.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi3_flash_spare_sel(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc90) |= (1<<7);
     else
      REG32(0xf9c880000 + 0xc90) &= ~(1<<7);
}

/**
  * \brief  qspi3_flash_dw32_sel configuration.
  * \param[in]  Status: new state of the misc_ctrl4.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi3_flash_dw32_sel(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc90) |= (1<<6);
     else
      REG32(0xf9c880000 + 0xc90) &= ~(1<<6);
}

/**
  * \brief  qspi_xip2_flash_spare_sel configuration.
  * \param[in]  Status: new state of the misc_ctrl4.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi_xip2_flash_spare_sel(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc90) |= (1<<5);
     else
      REG32(0xf9c880000 + 0xc90) &= ~(1<<5);
}

/**
  * \brief  qspi_xip2_flash_dw32_sel configuration.
  * \param[in]  Status: new state of the misc_ctrl4.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi_xip2_flash_dw32_sel(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc90) |= (1<<4);
     else
      REG32(0xf9c880000 + 0xc90) &= ~(1<<4);
}

/**
  * \brief  qspi_xip1_flash_spare_sel configuration.
  * \param[in]  Status: new state of the misc_ctrl4.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi_xip1_flash_spare_sel(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc90) |= (1<<3);
     else
      REG32(0xf9c880000 + 0xc90) &= ~(1<<3);
}

/**
  * \brief  qspi_xip1_flash_dw32_sel configuration.
  * \param[in]  Status: new state of the misc_ctrl4.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi_xip1_flash_dw32_sel(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc90) |= (1<<2);
     else
      REG32(0xf9c880000 + 0xc90) &= ~(1<<2);
}

/**
  * \brief  qspi_xip0_flash_spare_sel configuration.
  * \param[in]  Status: new state of the misc_ctrl4.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi_xip0_flash_spare_sel(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc90) |= (1<<1);
     else
      REG32(0xf9c880000 + 0xc90) &= ~(1<<1);
}

/**
  * \brief  qspi_xip0_flash_dw32_sel configuration.
  * \param[in]  Status: new state of the misc_ctrl4.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi_xip0_flash_dw32_sel(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc90) |= (1<<0);
     else
      REG32(0xf9c880000 + 0xc90) &= ~(1<<0);
}

/**
  * \brief Get flag bit of soc_clk_cluster1_core0_hart_halted.
  */
uint32_t soc_clk_cluster1_core0_hart_halted(void)
{
    return REG32(0xf9c880000 + 0xc9c) & BIT(7);
}

/**
  * \brief Get flag bit of soc_clk_cluster1_core0_core_sleep_value.
  */
uint32_t soc_clk_cluster1_core0_core_sleep_value(void)
{
    return REG32(0xf9c880000 + 0xc9c) & BIT(6);
}

/**
  * \brief  soc_clk_cluster1_core0_stop_on_reset configuration.
  * \param[in]  Status: new state of the misc_ctrl7.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_clk_cluster1_core0_stop_on_reset(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc9c) |= (1<<5);
     else
      REG32(0xf9c880000 + 0xc9c) &= ~(1<<5);
}

/**
  * \brief  soc_clk_cluster1_override_dm_sleep configuration.
  * \param[in]  Status: new state of the misc_ctrl7.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_clk_cluster1_override_dm_sleep(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc9c) |= (1<<4);
     else
      REG32(0xf9c880000 + 0xc9c) &= ~(1<<4);
}

/**
  * \brief  soc_clk_cluster1_core0_bpu_disable_init configuration.
  * \param[in]  Status: new state of the misc_ctrl7.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_clk_cluster1_core0_bpu_disable_init(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc9c) |= (1<<3);
     else
      REG32(0xf9c880000 + 0xc9c) &= ~(1<<3);
}

/**
  * \brief  soc_clk_cluster1_core0_mmu_tlb_disable_init configuration.
  * \param[in]  Status: new state of the misc_ctrl7.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_clk_cluster1_core0_mmu_tlb_disable_init(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc9c) |= (1<<2);
     else
      REG32(0xf9c880000 + 0xc9c) &= ~(1<<2);
}

/**
  * \brief  soc_clk_cluster1_core0_icache_disable_init configuration.
  * \param[in]  Status: new state of the misc_ctrl7.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_clk_cluster1_core0_icache_disable_init(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc9c) |= (1<<1);
     else
      REG32(0xf9c880000 + 0xc9c) &= ~(1<<1);
}

/**
  * \brief  soc_clk_cluster1_core0_dcache_disable_init configuration.
  * \param[in]  Status: new state of the misc_ctrl7.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_clk_cluster1_core0_dcache_disable_init(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xc9c) |= (1<<0);
     else
      REG32(0xf9c880000 + 0xc9c) &= ~(1<<0);
}

/**
  * \brief Get flag bit of soc_clk_cluster1_core1_hart_halted.
  */
uint32_t soc_clk_cluster1_core1_hart_halted(void)
{
    return REG32(0xf9c880000 + 0xca0) & BIT(6);
}

/**
  * \brief Get flag bit of soc_clk_cluster1_core1_core_sleep_value.
  */
uint32_t soc_clk_cluster1_core1_core_sleep_value(void)
{
    return REG32(0xf9c880000 + 0xca0) & BIT(5);
}

/**
  * \brief  soc_clk_cluster1_core1_stop_on_reset configuration.
  * \param[in]  Status: new state of the misc_ctrl8.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_clk_cluster1_core1_stop_on_reset(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xca0) |= (1<<4);
     else
      REG32(0xf9c880000 + 0xca0) &= ~(1<<4);
}

/**
  * \brief  soc_clk_cluster1_core1_bpu_disable_init configuration.
  * \param[in]  Status: new state of the misc_ctrl8.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_clk_cluster1_core1_bpu_disable_init(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xca0) |= (1<<3);
     else
      REG32(0xf9c880000 + 0xca0) &= ~(1<<3);
}

/**
  * \brief  soc_clk_cluster1_core1_mmu_tlb_disable_init configuration.
  * \param[in]  Status: new state of the misc_ctrl8.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_clk_cluster1_core1_mmu_tlb_disable_init(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xca0) |= (1<<2);
     else
      REG32(0xf9c880000 + 0xca0) &= ~(1<<2);
}

/**
  * \brief  soc_clk_cluster1_core1_icache_disable_init configuration.
  * \param[in]  Status: new state of the misc_ctrl8.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_clk_cluster1_core1_icache_disable_init(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xca0) |= (1<<1);
     else
      REG32(0xf9c880000 + 0xca0) &= ~(1<<1);
}

/**
  * \brief  soc_clk_cluster1_core1_dcache_disable_init configuration.
  * \param[in]  Status: new state of the misc_ctrl8.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_clk_cluster1_core1_dcache_disable_init(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xca0) |= (1<<0);
     else
      REG32(0xf9c880000 + 0xca0) &= ~(1<<0);
}

/**
  * \brief Get flag bit of soc_clk_cluster2_core0_core_sleep_value.
  */
uint32_t soc_clk_cluster2_core0_core_sleep_value(void)
{
    return REG32(0xf9c880000 + 0xca4) & BIT(6);
}

/**
  * \brief  soc_clk_cluster2_core0_stop_on_reset configuration.
  * \param[in]  Status: new state of the misc_ctrl9.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_clk_cluster2_core0_stop_on_reset(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xca4) |= (1<<5);
     else
      REG32(0xf9c880000 + 0xca4) &= ~(1<<5);
}

/**
  * \brief  soc_clk_cluster2_override_dm_sleep configuration.
  * \param[in]  Status: new state of the misc_ctrl9.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_clk_cluster2_override_dm_sleep(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xca4) |= (1<<4);
     else
      REG32(0xf9c880000 + 0xca4) &= ~(1<<4);
}

/**
  * \brief  soc_clk_cluster2_core0_bpu_disable_init configuration.
  * \param[in]  Status: new state of the misc_ctrl9.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_clk_cluster2_core0_bpu_disable_init(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xca4) |= (1<<3);
     else
      REG32(0xf9c880000 + 0xca4) &= ~(1<<3);
}

/**
  * \brief  soc_clk_cluster2_core0_mmu_tlb_disable_init configuration.
  * \param[in]  Status: new state of the misc_ctrl9.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_clk_cluster2_core0_mmu_tlb_disable_init(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xca4) |= (1<<2);
     else
      REG32(0xf9c880000 + 0xca4) &= ~(1<<2);
}

/**
  * \brief  soc_clk_cluster2_core0_icache_disable_init configuration.
  * \param[in]  Status: new state of the misc_ctrl9.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_clk_cluster2_core0_icache_disable_init(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xca4) |= (1<<1);
     else
      REG32(0xf9c880000 + 0xca4) &= ~(1<<1);
}

/**
  * \brief  soc_clk_cluster2_core0_dcache_disable_init configuration.
  * \param[in]  Status: new state of the misc_ctrl9.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_clk_cluster2_core0_dcache_disable_init(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xca4) |= (1<<0);
     else
      REG32(0xf9c880000 + 0xca4) &= ~(1<<0);
}

/**
  * \brief Get flag bit of soc_clk_cluster2_core1_core_sleep_value.
  */
uint32_t soc_clk_cluster2_core1_core_sleep_value(void)
{
    return REG32(0xf9c880000 + 0xca8) & BIT(5);
}

/**
  * \brief  soc_clk_cluster2_core1_stop_on_reset configuration.
  * \param[in]  Status: new state of the misc_ctrl10.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_clk_cluster2_core1_stop_on_reset(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xca8) |= (1<<4);
     else
      REG32(0xf9c880000 + 0xca8) &= ~(1<<4);
}

/**
  * \brief  soc_clk_cluster2_core1_bpu_disable_init configuration.
  * \param[in]  Status: new state of the misc_ctrl10.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_clk_cluster2_core1_bpu_disable_init(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xca8) |= (1<<3);
     else
      REG32(0xf9c880000 + 0xca8) &= ~(1<<3);
}

/**
  * \brief  soc_clk_cluster2_core1_mmu_tlb_disable_init configuration.
  * \param[in]  Status: new state of the misc_ctrl10.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_clk_cluster2_core1_mmu_tlb_disable_init(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xca8) |= (1<<2);
     else
      REG32(0xf9c880000 + 0xca8) &= ~(1<<2);
}

/**
  * \brief  soc_clk_cluster2_core1_icache_disable_init configuration.
  * \param[in]  Status: new state of the misc_ctrl10.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_clk_cluster2_core1_icache_disable_init(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xca8) |= (1<<1);
     else
      REG32(0xf9c880000 + 0xca8) &= ~(1<<1);
}

/**
  * \brief  soc_clk_cluster2_core1_dcache_disable_init configuration.
  * \param[in]  Status: new state of the misc_ctrl10.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_clk_cluster2_core1_dcache_disable_init(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xca8) |= (1<<0);
     else
      REG32(0xf9c880000 + 0xca8) &= ~(1<<0);
}

/**
  * \brief  hse_restart configuration.
  * \param[in]  Status: new state of the misc_ctrl11.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void hse_restart(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xcac) |= (1<<14);
     else
      REG32(0xf9c880000 + 0xcac) &= ~(1<<14);
}

/**
  * \brief  d_hsi_ldo_vout_test_en configuration.
  * \param[in]  Status: new state of the misc_ctrl11.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void d_hsi_ldo_vout_test_en(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xcac) |= (1<<13);
     else
      REG32(0xf9c880000 + 0xcac) &= ~(1<<13);
}

/**
  * \brief   d_hsi_drft_ctrl configuration.
  * \param[in]  val: this is the value of d_hsi_drft_ctrl .
  */
void d_hsi_drft_ctrl(uint32_t val)
{
    REG32(0xf9c880000 + 0xcac) &= ~(BITS(9,13));
    REG32(0xf9c880000 + 0xcac) |= (val<<9);
}

/**
  * \brief   d_hsi_freq_ctrl configuration.
  * \param[in]  val: this is the value of d_hsi_freq_ctrl .
  */
void d_hsi_freq_ctrl(uint32_t val)
{
    REG32(0xf9c880000 + 0xcac) &= ~(BITS(3,9));
    REG32(0xf9c880000 + 0xcac) |= (val<<3);
}

/**
  * \brief   d_hsi_ldo_vset configuration.
  * \param[in]  val: this is the value of d_hsi_ldo_vset .
  */
void d_hsi_ldo_vset(uint32_t val)
{
    REG32(0xf9c880000 + 0xcac) &= ~(BITS(0,3));
    REG32(0xf9c880000 + 0xcac) |= (val<<0);
}

/**
  * \brief  xuc_pll_clk_d_pll_force_lock configuration.
  * \param[in]  Status: new state of the misc_ctrl12.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void xuc_pll_clk_d_pll_force_lock(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xcb0) |= (1<<18);
     else
      REG32(0xf9c880000 + 0xcb0) &= ~(1<<18);
}

/**
  * \brief  core1_pll_clk_d_pll_force_lock configuration.
  * \param[in]  Status: new state of the misc_ctrl12.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void core1_pll_clk_d_pll_force_lock(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xcb0) |= (1<<17);
     else
      REG32(0xf9c880000 + 0xcb0) &= ~(1<<17);
}

/**
  * \brief  sys_pll_clk_d_pll_force_lock configuration.
  * \param[in]  Status: new state of the misc_ctrl12.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sys_pll_clk_d_pll_force_lock(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xcb0) |= (1<<16);
     else
      REG32(0xf9c880000 + 0xcb0) &= ~(1<<16);
}

/**
  * \brief   pll_xuc_pll_clk_o_pll_vset configuration.
  * \param[in]  val: this is the value of pll_xuc_pll_clk_o_pll_vset .
  */
void pll_xuc_pll_clk_o_pll_vset(uint32_t val)
{
    REG32(0xf9c880000 + 0xcb0) &= ~(BITS(6,9));
    REG32(0xf9c880000 + 0xcb0) |= (val<<6);
}

/**
  * \brief   pll_core1_pll_clk_o_pll_vset configuration.
  * \param[in]  val: this is the value of pll_core1_pll_clk_o_pll_vset .
  */
void pll_core1_pll_clk_o_pll_vset(uint32_t val)
{
    REG32(0xf9c880000 + 0xcb0) &= ~(BITS(3,6));
    REG32(0xf9c880000 + 0xcb0) |= (val<<3);
}

/**
  * \brief   pll_sys_pll_clk_o_pll_vset configuration.
  * \param[in]  val: this is the value of pll_sys_pll_clk_o_pll_vset .
  */
void pll_sys_pll_clk_o_pll_vset(uint32_t val)
{
    REG32(0xf9c880000 + 0xcb0) &= ~(BITS(0,3));
    REG32(0xf9c880000 + 0xcb0) |= (val<<0);
}

/**
  * \brief  d_bgr_vref_test_en configuration.
  * \param[in]  Status: new state of the misc_ctrl13.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void d_bgr_vref_test_en(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xcb4) |= (1<<5);
     else
      REG32(0xf9c880000 + 0xcb4) &= ~(1<<5);
}

/**
  * \brief  d_bgr_vbg_test_en configuration.
  * \param[in]  Status: new state of the misc_ctrl13.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void d_bgr_vbg_test_en(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xcb4) |= (1<<4);
     else
      REG32(0xf9c880000 + 0xcb4) &= ~(1<<4);
}

/**
  * \brief   d_bgr_vset configuration.
  * \param[in]  val: this is the value of d_bgr_vset .
  */
void d_bgr_vset(uint32_t val)
{
    REG32(0xf9c880000 + 0xcb4) &= ~(BITS(0,4));
    REG32(0xf9c880000 + 0xcb4) |= (val<<0);
}

/**
  * \brief  ddr_top0_ddr_data_ret configuration.
  * \param[in]  Status: new state of the misc_ctrl14.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void ddr_top0_ddr_data_ret(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c880000 + 0xcb8) |= (1<<0);
     else
      REG32(0xf9c880000 + 0xcb8) &= ~(1<<0);
}

/**
  * \brief      aond_sys_clk_s select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg AOND_SYS_CLK_S_MUX_SEL_HSI
  *     \arg AOND_SYS_CLK_S_MUX_SEL_HSE
  *     \arg AOND_SYS_CLK_S_MUX_SEL_SYS_PLL_CLK
  *     \arg AOND_SYS_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2
  *     \arg AOND_SYS_CLK_S_MUX_SEL_CORE1_PLL_CLK
  *     \arg AOND_SYS_CLK_S_MUX_SEL_XUC_PLL_CLK
  */

void aond_sys_clk_s_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c100000+0x104) = src_sel<<0;
}

/**
  * \brief      rtc_clk_s select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg RTC_CLK_S_MUX_SEL_LSI
  *     \arg RTC_CLK_S_MUX_SEL_LSE
  *     \arg RTC_CLK_S_MUX_SEL_HSE_DIV_512_CLK_D
  */

void rtc_clk_s_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c100000+0x10c) = src_sel<<0;
}

/**
  * \brief      clk_tmr_toggle_s select clock source.
  * \param[in]  src_sel: specifies the clock source to select.
  *  This parameter can be one of the following values:
  *     \arg CLK_TMR_TOGGLE_S_MUX_SEL_LSI
  *     \arg CLK_TMR_TOGGLE_S_MUX_SEL_LSE
  *     \arg CLK_TMR_TOGGLE_S_MUX_SEL_AOND_SYS_CLK
  */

void clk_tmr_toggle_s_mux_sel(uint32_t src_sel)
{
    REG32(0xf9c100000+0x110) = src_sel<<0;
}

/**
  * \brief  bkp_ram_ds_n configuration.
  * \param[in]  Status: new state of the misc_ctrl0.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void bkp_ram_ds_n(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c100000 + 0xc80) |= (1<<15);
     else
      REG32(0xf9c100000 + 0xc80) &= ~(1<<15);
}

/**
  * \brief  bkp_ram_pd_n configuration.
  * \param[in]  Status: new state of the misc_ctrl0.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void bkp_ram_pd_n(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c100000 + 0xc80) |= (1<<14);
     else
      REG32(0xf9c100000 + 0xc80) &= ~(1<<14);
}

/**
  * \brief  cluster2_sysrstreq_en configuration.
  * \param[in]  Status: new state of the misc_ctrl0.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void cluster2_sysrstreq_en(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c100000 + 0xc80) |= (1<<13);
     else
      REG32(0xf9c100000 + 0xc80) &= ~(1<<13);
}

/**
  * \brief  cluster1_sysrstreq_en configuration.
  * \param[in]  Status: new state of the misc_ctrl0.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void cluster1_sysrstreq_en(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c100000 + 0xc80) |= (1<<12);
     else
      REG32(0xf9c100000 + 0xc80) &= ~(1<<12);
}

/**
  * \brief  core0_sysrstreq_en configuration.
  * \param[in]  Status: new state of the misc_ctrl0.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void core0_sysrstreq_en(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c100000 + 0xc80) |= (1<<11);
     else
      REG32(0xf9c100000 + 0xc80) &= ~(1<<11);
}

/**
  * \brief   lse_ds configuration.
  * \param[in]  val: this is the value of lse_ds .
  */
void lse_ds(uint32_t val)
{
    REG32(0xf9c100000 + 0xc80) &= ~(BITS(8,11));
    REG32(0xf9c100000 + 0xc80) |= (val<<8);
}

/**
  * \brief  lse_restart configuration.
  * \param[in]  Status: new state of the misc_ctrl0.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void lse_restart(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c100000 + 0xc80) |= (1<<7);
     else
      REG32(0xf9c100000 + 0xc80) &= ~(1<<7);
}

/**
  * \brief  lse_on configuration.
  * \param[in]  Status: new state of the misc_ctrl0.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void lse_on(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c100000 + 0xc80) |= (1<<6);
     else
      REG32(0xf9c100000 + 0xc80) &= ~(1<<6);
}

/**
  * \brief  soc_rcc_core2_rst_n configuration.
  * \param[in]  Status: new state of the misc_ctrl0.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_rcc_core2_rst_n(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c100000 + 0xc80) |= (1<<3);
     else
      REG32(0xf9c100000 + 0xc80) &= ~(1<<3);
}

/**
  * \brief  soc_rcc_core1_rst_n configuration.
  * \param[in]  Status: new state of the misc_ctrl0.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_rcc_core1_rst_n(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c100000 + 0xc80) |= (1<<2);
     else
      REG32(0xf9c100000 + 0xc80) &= ~(1<<2);
}

/**
  * \brief  soc_rcc_core0_rst_n configuration.
  * \param[in]  Status: new state of the misc_ctrl0.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_rcc_core0_rst_n(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c100000 + 0xc80) |= (1<<1);
     else
      REG32(0xf9c100000 + 0xc80) &= ~(1<<1);
}

/**
  * \brief  soc_rcc_bdrst_n configuration.
  * \param[in]  Status: new state of the misc_ctrl0.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_rcc_bdrst_n(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c100000 + 0xc80) |= (1<<0);
     else
      REG32(0xf9c100000 + 0xc80) &= ~(1<<0);
}

/**
  * \brief   ddr_osc_ds configuration.
  * \param[in]  val: this is the value of ddr_osc_ds .
  */
void ddr_osc_ds(uint32_t val)
{
    REG32(0xf9c4a0000 + 0xc80) &= ~(BITS(2,5));
    REG32(0xf9c4a0000 + 0xc80) |= (val<<2);
}

/**
  * \brief  ddr_osc_on configuration.
  * \param[in]  Status: new state of the misc_ctrl0.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void ddr_osc_on(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c4a0000 + 0xc80) |= (1<<1);
     else
      REG32(0xf9c4a0000 + 0xc80) &= ~(1<<1);
}

/**
  * \brief  ddr_osc_restart configuration.
  * \param[in]  Status: new state of the misc_ctrl0.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void ddr_osc_restart(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0xf9c4a0000 + 0xc80) |= (1<<0);
     else
      REG32(0xf9c4a0000 + 0xc80) &= ~(1<<0);
}
