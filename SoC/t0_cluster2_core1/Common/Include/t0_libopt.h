/*!
    \file  t0_libopt.h
    \brief library optional for t0

    \version 2019-6-5, V1.0.0, demo for t0
*/

/*
    Copyright (c) 2020, Nucleisys Technology  Inc.

    Redistribution and use in source and binary forms, with or without modification,
are permitted provided that the following conditions are met:

    1. Redistributions of source code must retain the above copyright notice, this
       list of conditions and the following disclaimer.
    2. Redistributions in binary form must reproduce the above copyright notice,
       this list of conditions and the following disclaimer in the documentation
       and/or other materials provided with the distribution.
    3. Neither the name of the copyright holder nor the names of its contributors
       may be used to endorse or promote products derived from this software without
       specific prior written permission.

    THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY
OF SUCH DAMAGE.
*/

#ifndef _T0_LIBOPT_H
#define _T0_LIBOPT_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#include "t0.h"
#include "t0_misc.h"
#include "t0_clock.h"
#include "t0_pwr.h"
#include "t0_acryp.h"
#include "t0_adc.h"
#include "t0_advanced_timer.h"
#include "t0_atb2axi.h"
#include "t0_basic_timer.h"
#include "t0_capc.h"
#include "t0_cec.h"
#include "t0_comp.h"
#include "t0_cordic.h"
#include "t0_cryp.h"
#include "t0_dac.h"
#include "t0_dcmi.h"
#include "t0_ddr_top.h"
#include "t0_dfsdm.h"
#include "t0_disp.h"
#include "t0_fft.h"
#include "t0_filter.h"
#include "t0_flt_macc.h"
#include "t0_frtdec.h"
#include "t0_g2d.h"
#include "t0_gmc.h"
#include "t0_hash.h"
#include "t0_hs_sdio.h"
#include "t0_i2c.h"
#include "t0_i3c.h"
#include "t0_idu.h"
#include "t0_iomux.h"
#include "t0_iomux_aond.h"
#include "t0_iwdg.h"
#include "t0_jpeg.h"
#include "t0_lgpio.h"
#include "t0_mailbox.h"
#include "t0_mdios.h"
#include "t0_nacc.h"
#include "t0_opamp.h"
#include "t0_p2m_udma.h"
#include "t0_pa2m_udma.h"
#include "t0_pcrc.h"
#include "t0_pwr.h"
#include "t0_qspi.h"
#include "t0_qspi_xip.h"
#include "t0_rtc.h"
#include "t0_sai.h"
#include "t0_sdio.h"
#include "t0_spdifrx.h"
#include "t0_trng.h"
#include "t0_udma.h"
#include "t0_usart.h"
#include "t0_usb_top.h"
#include "t0_wwdg.h"
#include "t0_xec_gen2.h"
#include "t0_xkan.h"
#include "t0_xuc.h"

#include "t0_cryp_algo.h"
#include "t0_hash_algo.h"

#ifdef __cplusplus
}
#endif

#endif /* t0_LIBOPT_H */
