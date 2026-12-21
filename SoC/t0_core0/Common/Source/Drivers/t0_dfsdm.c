/*
 * Copyright (c) 2022 Nuclei Limited. All rights reserved.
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
#include "t0_dfsdm.h"
#include "t0_conf.h"
#include <string.h>

#define DFSDM_FLTCR1_MSB_RCH_OFFSET     8
#define DFSDM_MSB_MASK               0xFFFF0000U
#define DFSDM_LSB_MASK               0x0000FFFFU
#define DFSDM_CKAB_TIMEOUT           5000U

#define DFSDM0_CHANNEL_NUMBER           8U

__IO uint32_t                v_dfsdm0ChannelCounter = 0;
DFSDM_Channel_HandleTypeDef* a_dfsdm0ChannelHandle[DFSDM0_CHANNEL_NUMBER] = {NULL};

#define MIC_CHANNEL_NUM     (8/2U)
#define MONO_FRAME_SIZE     (160)
#define STEREO_FRAME_SIZE   (MONO_FRAME_SIZE*2)
#define PCM_ONE_SAMPLE_NUM  STEREO_FRAME_SIZE
#define PCM_TWO_SAMPLE_NUM  (PCM_ONE_SAMPLE_NUM*2)
#define PDM_ONE_SAMPLE_NUM  (PCM_ONE_SAMPLE_NUM*4)
#define PDM_TWO_SAMPLE_NUM  (PDM_ONE_SAMPLE_NUM*2)

typedef struct
{
  uint16_t PDM_RX_Buf[PDM_TWO_SAMPLE_NUM*2];
  uint16_t PDM_One_Sample_Buf[PDM_ONE_SAMPLE_NUM];
  int16_t  PCM_Buf[PCM_TWO_SAMPLE_NUM];
  int16_t  PCM_One_Sample_Buf[PCM_ONE_SAMPLE_NUM];
}PDM2PCM_BUF_Typedef_t;

#define ENABLE_DFSDM_PERIPHERAL   1

#if ENABLE_DFSDM_PERIPHERAL
  #ifdef PCM_ONE_SAMPLE_NUM
    #undef PCM_ONE_SAMPLE_NUM
    #define PCM_ONE_SAMPLE_NUM    MONO_FRAME_SIZE
    #undef PCM_TWO_SAMPLE_NUM
    #define PCM_TWO_SAMPLE_NUM    (PCM_ONE_SAMPLE_NUM*2)
  #endif
#endif

#if ENABLE_DFSDM_PERIPHERAL
extern DFSDM_Filter_HandleTypeDef hdfsdm0_filter0;
extern DFSDM_Filter_HandleTypeDef hdfsdm0_filter1;
extern DFSDM_Filter_HandleTypeDef hdfsdm0_filter2;
extern DFSDM_Filter_HandleTypeDef hdfsdm0_filter3;
extern PDM2PCM_BUF_Typedef_t Pdm2Pcm_ChannelBuf[MIC_CHANNEL_NUM];
#endif

static int16_t *PCM_Data_Ptr[MIC_CHANNEL_NUM]   = {NULL};
static int16_t MIC1_Audio_Buf[PCM_ONE_SAMPLE_NUM] = {0};
static int16_t MIC2_Audio_Buf[PCM_ONE_SAMPLE_NUM] = {0};
static int16_t MIC3_Audio_Buf[PCM_ONE_SAMPLE_NUM] = {0};
static int16_t MIC4_Audio_Buf[PCM_ONE_SAMPLE_NUM] = {0};

#if ENABLE_DFSDM_PERIPHERAL

void dfsdm_filter_reg_conv_half_cplt_callback(DFSDM_Filter_HandleTypeDef *hdfsdm_filter)
{

  PCM_Data_Ptr[0] = (int16_t*)Pdm2Pcm_ChannelBuf[0].PCM_Buf;
  PCM_Data_Ptr[1] = (int16_t*)Pdm2Pcm_ChannelBuf[1].PCM_Buf;
  PCM_Data_Ptr[2] = (int16_t*)Pdm2Pcm_ChannelBuf[2].PCM_Buf;
  PCM_Data_Ptr[3] = (int16_t*)Pdm2Pcm_ChannelBuf[3].PCM_Buf;
}

void dfsdm_filter_reg_conv_cplt_callback(DFSDM_Filter_HandleTypeDef *hdfsdm_filter)
{

  PCM_Data_Ptr[0] = (int16_t*)&Pdm2Pcm_ChannelBuf[0].PCM_Buf[PCM_ONE_SAMPLE_NUM];
  PCM_Data_Ptr[1] = (int16_t*)&Pdm2Pcm_ChannelBuf[1].PCM_Buf[PCM_ONE_SAMPLE_NUM];
  PCM_Data_Ptr[2] = (int16_t*)&Pdm2Pcm_ChannelBuf[2].PCM_Buf[PCM_ONE_SAMPLE_NUM];
  PCM_Data_Ptr[3] = (int16_t*)&Pdm2Pcm_ChannelBuf[3].PCM_Buf[PCM_ONE_SAMPLE_NUM];
}
#endif

static void dfsdm_port_start(void)
{

  memmove((void *)MIC1_Audio_Buf, (void *)PCM_Data_Ptr[0], sizeof(int16_t)*PCM_ONE_SAMPLE_NUM);
  memmove((void *)MIC2_Audio_Buf, (void *)PCM_Data_Ptr[1], sizeof(int16_t)*PCM_ONE_SAMPLE_NUM);
  memmove((void *)MIC3_Audio_Buf, (void *)PCM_Data_Ptr[2], sizeof(int16_t)*PCM_ONE_SAMPLE_NUM);
  memmove((void *)MIC4_Audio_Buf, (void *)PCM_Data_Ptr[3], sizeof(int16_t)*PCM_ONE_SAMPLE_NUM);

}

void dfsdm_channel_init(DFSDM_Channel_HandleTypeDef *hdfsdm_channel)
{
  /* Check that channel has not been already initialized */
  a_dfsdm0ChannelHandle[dfsdm_get_channel_from_instance(hdfsdm_channel->Instance)] ;

  /* Update the channel counter */
  v_dfsdm0ChannelCounter++;

  /* Configure output serial clock and enable global DFSDM interface only for first channel */
  if (v_dfsdm0ChannelCounter == 1)
  {

    /* Set the output serial clock source */
    DFSDM0_Channel0->CH0CFGR1 &= ~(DFSDM_CH0CFGR1_CKOUTSRC_ENABLED);
    DFSDM0_Channel0->CH0CFGR1 |= hdfsdm_channel->Init.OutputClock.Selection;

    /* Reset clock divider */
    DFSDM0_Channel0->CH0CFGR1 &= ~(DFSDM_CH0CFGR1_CKOUTDIV(0xFF) );
    if (hdfsdm_channel->Init.OutputClock.Activation == ENABLE)
    {

      /* Set the output clock divider */
      DFSDM0_Channel0->CH0CFGR1 |= (uint32_t) ((hdfsdm_channel->Init.OutputClock.Divider - 1) <<
                                             DFSDM_CH0CFGR1_CKOUTDIV_OFS);
    }

    /* enable the DFSDM global interface */
    DFSDM0_Channel0->CH0CFGR1 |= DFSDM_CH0CFGR1_DFSDMEN_ENABLED;
  }

  /* Set channel input parameters */
  hdfsdm_channel->Instance->CH0CFGR1 &= ~(DFSDM_CH0CFGR1_DATPACK_RESERVED | DFSDM_CH0CFGR1_DATMPX_RESERVED |
                                         DFSDM_CH0CFGR1_CHINSEL_ENABLED);
  hdfsdm_channel->Instance->CH0CFGR1 |= (hdfsdm_channel->Init.Input.Multiplexer |
                                        hdfsdm_channel->Init.Input.DataPacking |
                                        hdfsdm_channel->Init.Input.Pins);

  /* Set serial interface parameters */
  hdfsdm_channel->Instance->CH0CFGR1 &= ~(DFSDM_CH0CFGR1_SITP_R1F0 | DFSDM_CH0CFGR1_SPICKSEL_RISING);
  hdfsdm_channel->Instance->CH0CFGR1 |= (hdfsdm_channel->Init.SerialInterface.Type |
                                        hdfsdm_channel->Init.SerialInterface.SpiClock);

  /* Set analog watchdog parameters */
  hdfsdm_channel->Instance->CH0AWSCDR &= ~(DFSDM_CH0AWSCDR_AWFORD(3) | DFSDM_CH0AWSCDR_AWFOSR(1) );
  hdfsdm_channel->Instance->CH0AWSCDR |= (hdfsdm_channel->Init.Awd.FilterOrder |
                                       ((hdfsdm_channel->Init.Awd.Oversampling - 1) << DFSDM_CH0AWSCDR_AWFOSR_OFS));

  /* Set channel offset and right bit shift */
  hdfsdm_channel->Instance->CH0CFGR2 &= ~(DFSDM_CH0CFGR2_OF_ST(0xFFFFFF) | DFSDM_CH0CFGR2_DTRBS(1));
  hdfsdm_channel->Instance->CH0CFGR2 |= (((uint32_t) hdfsdm_channel->Init.Offset << DFSDM_CH0CFGR2_OF_ST_OFS) |
                                        (hdfsdm_channel->Init.RightBitShift << DFSDM_CH0CFGR2_DTRBS_OFS));

  /* Enable DFSDM channel */
  hdfsdm_channel->Instance->CH0CFGR1 |= DFSDM_CH0CFGR1_CHEN_ENABLED;

  /* Set DFSDM Channel to ready state */
  hdfsdm_channel->State = HAL_DFSDM_CHANNEL_STATE_READY;

  /* Store channel handle in DFSDM channel handle table */
  a_dfsdm0ChannelHandle[dfsdm_get_channel_from_instance(hdfsdm_channel->Instance)] = hdfsdm_channel;

}

/**
  * @brief  De-initialize the DFSDM channel.
  * @param  hdfsdm_channel : DFSDM channel handle.
  * @retval HAL status.
  */
void dfsdm_channel_de_init(DFSDM_Channel_HandleTypeDef *hdfsdm_channel)
{

  /* Check parameters */
  assert_param(IS_DFSDM_CHANNEL_ALL_INSTANCE(hdfsdm_channel->Instance));

  /* Check that channel has not been already deinitialized */
  a_dfsdm0ChannelHandle[dfsdm_get_channel_from_instance(hdfsdm_channel->Instance)];

  /* Disable the DFSDM channel */
  hdfsdm_channel->Instance->CH0CFGR1 &= ~(DFSDM_CH0CFGR1_CHEN_ENABLED);

  /* Update the channel counter */
  v_dfsdm0ChannelCounter--;

  /* Disable global DFSDM at deinit of last channel */
  if (v_dfsdm0ChannelCounter == 0)
  {
    DFSDM0_Channel0->CH0CFGR1 &= ~(DFSDM_CH0CFGR1_DFSDMEN_ENABLED);
  }

  /* Call MSP deinit function */
  dfsdm_channel_msp_de_init(hdfsdm_channel);

  /* Set DFSDM Channel in reset state */
  hdfsdm_channel->State = HAL_DFSDM_CHANNEL_STATE_RESET;

  /* Reset channel handle in DFSDM channel handle table */
  a_dfsdm0ChannelHandle[dfsdm_get_channel_from_instance(hdfsdm_channel->Instance)] = (DFSDM_Channel_HandleTypeDef *) NULL;

}

/**
  * @brief  Initialize the DFSDM channel MSP.
  * @param  hdfsdm_channel : DFSDM channel handle.
  * @retval None
  */
  void dfsdm_channel_msp_init(DFSDM_Channel_HandleTypeDef *hdfsdm_channel)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdfsdm_channel);

  /* NOTE : This function should not be modified, when the function is needed,
            the HAL_DFSDM_ChannelMspInit could be implemented in the user file.
   */
}

/**
  * @brief  De-initialize the DFSDM channel MSP.
  * @param  hdfsdm_channel : DFSDM channel handle.
  * @retval None
  */
  void dfsdm_channel_msp_de_init(DFSDM_Channel_HandleTypeDef *hdfsdm_channel)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdfsdm_channel);

  /* NOTE : This function should not be modified, when the function is needed,
            the HAL_DFSDM_ChannelMspDeInit could be implemented in the user file.
   */
}

/**
  * @brief  This function allows to get channel analog watchdog value.
  * @param  hdfsdm_channel : DFSDM channel handle.
  * @retval Channel analog watchdog value.
  */
int16_t dfsdm_channel_get_awd_value(DFSDM_Channel_HandleTypeDef *hdfsdm_channel)
{
  return (int16_t) hdfsdm_channel->Instance->CH0WDATR;
}

/**
  * @brief  This function allows to modify channel offset value.
  * @param  hdfsdm_channel : DFSDM channel handle.
  * @param  Offset : DFSDM channel offset.
  *         This parameter must be a number between Min_Data = -8388608 and Max_Data = 8388607.
  * @retval HAL status.
  */
void dfsdm_channel_modify_offset(DFSDM_Channel_HandleTypeDef *hdfsdm_channel,
                                                int32_t Offset)
{

  /* Check parameters */
  assert_param(IS_DFSDM_CHANNEL_ALL_INSTANCE(hdfsdm_channel->Instance));
  assert_param(IS_DFSDM_CHANNEL_OFF_ST(Offset));

  /* Modify channel offset */
  hdfsdm_channel->Instance->CH0CFGR2 &= ~(DFSDM_CH0CFGR2_OF_ST(0xFFFFFF));
  hdfsdm_channel->Instance->CH0CFGR2 |= ((uint32_t) Offset << DFSDM_CH0CFGR2_OF_ST_OFS);

}

/**
  * @brief  Initialize the DFSDM filter according to the specified parameters
  *         in the DFSDM_FilterInitTypeDef structure and initialize the associated handle.
  * @param  hdfsdm_filter : DFSDM filter handle.
  * @retval HAL status.
  */
void dfsdm_filter_init(DFSDM_Filter_HandleTypeDef *hdfsdm_filter)
{

  /* Initialize DFSDM filter variables with default values */
  hdfsdm_filter->RegularContMode     = DFSDM_CONTINUOUS_CONV_OFF;
  hdfsdm_filter->InjectedChannelsNbr = 1;
  hdfsdm_filter->InjConvRemaining    = 1;
  hdfsdm_filter->ErrorCode           = DFSDM_FILTER_ERROR_NONE;

  /* Set regular parameters */
  hdfsdm_filter->Instance->FLT0CR1 &= ~(DFSDM_FLT0CR1_RSYNC);
  if (hdfsdm_filter->Init.RegularParam.FastMode == ENABLE)
  {
    hdfsdm_filter->Instance->FLT0CR1 |= DFSDM_FLT0CR1_FAST_ENABLED;
  }
  else
  {
    hdfsdm_filter->Instance->FLT0CR1 &= ~(DFSDM_FLT0CR1_FAST_ENABLED);
  }

  if (hdfsdm_filter->Init.RegularParam.DmaMode == ENABLE)
  {
    hdfsdm_filter->Instance->FLT0CR1 |= DFSDM_FLT0CR1_RDMAEN;
  }
  else
  {
    hdfsdm_filter->Instance->FLT0CR1 &= ~(DFSDM_FLT0CR1_RDMAEN);
  }

  /* Set injected parameters */
  hdfsdm_filter->Instance->FLT0CR1 &= ~(DFSDM_FLT0CR1_JSYNC | DFSDM_FLT0CR1_JEXTEN_BOTH | DFSDM_FLT0CR1_JEXTSEL(1));

  if (hdfsdm_filter->Init.InjectedParam.ScanMode == ENABLE)
  {
    hdfsdm_filter->Instance->FLT0CR1 |= DFSDM_FLT0CR1_JSCAN_ENABLED;
  }
  else
  {
    hdfsdm_filter->Instance->FLT0CR1 &= ~(DFSDM_FLT0CR1_JSCAN_ENABLED);
  }

  if (hdfsdm_filter->Init.InjectedParam.DmaMode == ENABLE)
  {
    hdfsdm_filter->Instance->FLT0CR1 |= DFSDM_FLT0CR1_JDMAEN_ENABLED;
  }
  else
  {
    hdfsdm_filter->Instance->FLT0CR1 &= ~(DFSDM_FLT0CR1_JDMAEN_ENABLED);
  }

  /* Set filter parameters */
  hdfsdm_filter->Instance->FLT0FCR &= ~(DFSDM_FLT0FCR_FORD(7) | DFSDM_FLT0FCR_IOSR(0x3FF) | DFSDM_FLT0FCR_IOSR(0xFF));
  hdfsdm_filter->Instance->FLT0FCR |= (hdfsdm_filter->Init.FilterParam.SincOrder |
                                    ((hdfsdm_filter->Init.FilterParam.Oversampling - 1) << DFSDM_FLT0FCR_FOSR_OFS) |
                                  (hdfsdm_filter->Init.FilterParam.IntOversampling - 1));

  /* Store regular and injected triggers and injected scan mode*/
  hdfsdm_filter->RegularTrigger   = hdfsdm_filter->Init.RegularParam.Trigger;
  hdfsdm_filter->InjectedTrigger  = hdfsdm_filter->Init.InjectedParam.Trigger;
  hdfsdm_filter->ExtTriggerEdge   = hdfsdm_filter->Init.InjectedParam.ExtTriggerEdge;
  hdfsdm_filter->InjectedScanMode = hdfsdm_filter->Init.InjectedParam.ScanMode;

  /* Enable DFSDM filter */
  hdfsdm_filter->Instance->FLT0CR1 |= DFSDM_FLT0CR1_DFEN;

  /* Set DFSDM filter to ready state */
  hdfsdm_filter->State = HAL_DFSDM_FILTER_STATE_READY;

}

/**
  * @brief  De-initializes the DFSDM filter.
  * @param  hdfsdm_filter : DFSDM filter handle.
  * @retval HAL status.
  */
void dfsdm_filter_de_init(DFSDM_Filter_HandleTypeDef *hdfsdm_filter)
{

  /* Check parameters */
  assert_param(IS_DFSDM_FILTER_ALL_INSTANCE(hdfsdm_filter->Instance));

  /* Disable the DFSDM filter */
  hdfsdm_filter->Instance->FLT0CR1 &= ~(DFSDM_FLT0CR1_DFEN);

  /* Call MSP deinit function */
  dfsdm_filter_msp_de_init(hdfsdm_filter);

  /* Set DFSDM filter in reset state */
  hdfsdm_filter->State = HAL_DFSDM_FILTER_STATE_RESET;

}

/**
  * @brief  Initializes the DFSDM filter MSP.
  * @param  hdfsdm_filter : DFSDM filter handle.
  * @retval None
  */
void dfsdm_filter_msp_init(DFSDM_Filter_HandleTypeDef *hdfsdm_filter)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdfsdm_filter);

  /* NOTE : This function should not be modified, when the function is needed,
            the HAL_DFSDM_FilterMspInit could be implemented in the user file.
   */
}

/**
  * @brief  De-initializes the DFSDM filter MSP.
  * @param  hdfsdm_filter : DFSDM filter handle.
  * @retval None
  */
void dfsdm_filter_msp_de_init(DFSDM_Filter_HandleTypeDef *hdfsdm_filter)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdfsdm_filter);

  /* NOTE : This function should not be modified, when the function is needed,
            the HAL_DFSDM_FilterMspDeInit could be implemented in the user file.
   */
}

/**
  * @brief  This function allows to select channel and to enable/disable
  *         continuous mode for regular conversion.
  * @param  hdfsdm_filter : DFSDM filter handle.
  * @param  Channel : Channel for regular conversion.
  *         This parameter can be a value of @ref DFSDM_Channel_Selection.
  * @param  ContinuousMode : Enable/disable continuous mode for regular conversion.
  *         This parameter can be a value of @ref DFSDM_ContinuousMode.
  * @retval HAL status
  */
void dfsdm_filter_config_reg_channel(DFSDM_Filter_HandleTypeDef *hdfsdm_filter,
                                                   uint32_t                    Channel,
                                                   uint32_t                    ContinuousMode)
{
    /* Configure channel and continuous mode for regular conversion */
    hdfsdm_filter->Instance->FLT0CR1 &= ~(DFSDM_FLT0CR1_RCH(0x7) | DFSDM_FLT0CR1_RCONT_ENABLED);
    if (ContinuousMode == DFSDM_CONTINUOUS_CONV_ON)
    {
      hdfsdm_filter->Instance->FLT0CR1 |= (uint32_t) (((Channel & DFSDM_MSB_MASK) << DFSDM_FLTCR1_MSB_RCH_OFFSET) |
                                                     DFSDM_FLT0CR1_RCONT_ENABLED);
    }
    else
    {
      hdfsdm_filter->Instance->FLT0CR1 |= (uint32_t) ((Channel & DFSDM_MSB_MASK) << DFSDM_FLTCR1_MSB_RCH_OFFSET);
    }
    /* Store continuous mode information */
    hdfsdm_filter->RegularContMode = ContinuousMode;

}

/**
  * @brief  This function allows to select channels for injected conversion.
  * @param  hdfsdm_filter : DFSDM filter handle.
  * @param  Channel : Channels for injected conversion.
  *         This parameter can be a values combination of @ref DFSDM_Channel_Selection.
  * @retval HAL status
  */
void dfsdm_filter_config_inj_channel(DFSDM_Filter_HandleTypeDef *hdfsdm_filter,
                                                   uint32_t                    Channel)
{
    /* Check parameters */
    assert_param(IS_DFSDM_FILTER_ALL_INSTANCE(hdfsdm_filter->Instance));
    assert_param(IS_DFSDM_INJECTED_CHANNEL(Channel));

    /* Configure channel for injected conversion */
    hdfsdm_filter->Instance->FLT0JCHGR = (uint32_t) (Channel & DFSDM_LSB_MASK);
    /* Store number of injected channels */
    hdfsdm_filter->InjectedChannelsNbr = dfsdm_get_inj_channels_nbr(Channel);
    /* Update number of injected channels remaining */
    hdfsdm_filter->InjConvRemaining = (hdfsdm_filter->InjectedScanMode == ENABLE) ?hdfsdm_filter->InjectedChannelsNbr : 1;

}

void dfsdm_filter_inj_conv_cplt_callback(DFSDM_Filter_HandleTypeDef *hdfsdm_filter)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdfsdm_filter);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_DFSDM_FilterInjConvCpltCallback could be implemented in the user file.
   */
}

/**
  * @brief  Half injected conversion complete callback.
  * @param  hdfsdm_filter : DFSDM filter handle.
  * @retval None
  */
void dfsdm_filter_inj_conv_half_cplt_callback(DFSDM_Filter_HandleTypeDef *hdfsdm_filter)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdfsdm_filter);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_DFSDM_FilterInjConvHalfCpltCallback could be implemented in the user file.
   */
}

/**
  * @brief  Filter analog watchdog callback.
  * @param  hdfsdm_filter : DFSDM filter handle.
  * @param  Channel : Corresponding channel.
  * @param  Threshold : Low or high threshold has been reached.
  * @retval None
  */
void dfsdm_filter_awd_callback(DFSDM_Filter_HandleTypeDef *hdfsdm_filter,
                                        uint32_t Channel, uint32_t Threshold)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdfsdm_filter);
  UNUSED(Channel);
  UNUSED(Threshold);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_DFSDM_FilterAwdCallback could be implemented in the user file.
   */
}

/**
  * @brief  Error callback.
  * @param  hdfsdm_filter : DFSDM filter handle.
  * @retval None
  */
void dfsdm_filter_error_callback(DFSDM_Filter_HandleTypeDef *hdfsdm_filter)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdfsdm_filter);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_DFSDM_FilterErrorCallback could be implemented in the user file.
   */
}

/**
  * @brief  This function allows to get the number of injected channels.
  * @param  Channels : bitfield of injected channels.
  * @retval Number of injected channels.
  */
static uint32_t dfsdm_get_inj_channels_nbr(uint32_t Channels)
{
  uint32_t nbChannels = 0;
  uint32_t tmp;

  /* Get the number of channels from bitfield */
  tmp = (uint32_t) (Channels & DFSDM_LSB_MASK);
  while (tmp != 0)
  {
    if ((tmp & 1) != 0)
    {
      nbChannels++;
    }
    tmp = (uint32_t) (tmp >> 1);
  }
  return nbChannels;
}

/**
  * @brief  This function allows to get the channel number from channel instance.
  * @param  Instance : DFSDM channel instance.
  * @retval Channel number.
  */
static uint32_t dfsdm_get_channel_from_instance(DFSDM_TypeDef* Instance)
{
  uint32_t channel = 0xFF;

  /* Get channel from instance */
  if (Instance == DFSDM0_Channel0)
  {
    channel = 0;
  }
  else if (Instance == DFSDM0_Channel1)
  {
    channel = 1;
  }
  else if (Instance == DFSDM0_Channel2)
  {
    channel = 2;
  }
  else if (Instance == DFSDM0_Channel3)
  {
    channel = 3;
  }
  else if (Instance == DFSDM0_Channel4)
  {
    channel = 4;
  }
  else if (Instance == DFSDM0_Channel5)
  {
    channel = 5;
  }
  else if (Instance == DFSDM0_Channel6)
  {
    channel = 6;
  }
  else if (Instance == DFSDM0_Channel7)
  {
    channel = 7;
  }
  return channel;
}
/**
  * @brief  This function allows to really start regular conversion.
  * @param  hdfsdm_filter DFSDM filter handle.
  * @retval None
  */
void dfsdm_reg_conv_start(DFSDM_Filter_HandleTypeDef *hdfsdm_filter)
{
  /* Check regular trigger */
  if (hdfsdm_filter->RegularTrigger == DFSDM_FILTER_SW_TRIGGER)
  {
    /* Software start of regular conversion */
    hdfsdm_filter->Instance->FLT0CR1 |= DFSDM_FLT0CR1_RSWSTART;
  }
  else /* synchronous trigger */
  {
    /* Disable DFSDM filter */
    hdfsdm_filter->Instance->FLT0CR1 &= ~(DFSDM_FLT0CR1_DFEN);

    /* Set RSYNC bit in DFSDM_FLTCR1 register */
    hdfsdm_filter->Instance->FLT0CR1 |= DFSDM_FLT0CR1_RSYNC;

    /* Enable DFSDM  filter */
    hdfsdm_filter->Instance->FLT0CR1 |= DFSDM_FLT0CR1_DFEN;

    /* If injected conversion was in progress, restart it */
    if (hdfsdm_filter->State == HAL_DFSDM_FILTER_STATE_INJ)
    {
      if (hdfsdm_filter->InjectedTrigger == DFSDM_FILTER_SW_TRIGGER)
      {
        hdfsdm_filter->Instance->FLT0CR1 |= DFSDM_FLT0CR1_JSWSTART;
      }
      /* Update remaining injected conversions */

    }
  }

}


void dfsdm_channel_scd_start_it(DFSDM_Channel_HandleTypeDef *hdfsdm_channel,
                                            uint32_t Threshold,
                                            uint32_t BreakSignal)
{


    /* Configure threshold and break signals */
    hdfsdm_channel->Instance->CH0AWSCDR &= ~(DFSDM_CH0AWSCDR_BKSCD_MASK | DFSDM_CH0AWSCDR_SCDT_MASK);
    hdfsdm_channel->Instance->CH0AWSCDR |= ((BreakSignal << DFSDM_CH0AWSCDR_BKSCD_OFS) | \
                                           Threshold);
    DFSDM0_Filter0->FLT0CR2 |= DFSDM_FLT0CR2_SCDIE;
    /* Start short circuit detection */
    hdfsdm_channel->Instance->CH0CFGR1 |= DFSDM_CH0CFGR1_SCDEN;

}



void dfsdm_channel_poll_for_scd(const DFSDM_Channel_HandleTypeDef *hdfsdm_channel,
                                              uint32_t Timeout)
{
  uint32_t tickstart;
  uint32_t channel;


  /* Check parameters */
  assert_param(IS_DFSDM_CHANNEL_ALL_INSTANCE(hdfsdm_channel->Instance));






    /* Get channel number from channel instance */
    channel = dfsdm_get_channel_from_instance(hdfsdm_channel->Instance);



    /* Wait short circuit detection */
    while (((DFSDM0_Filter0->FLT0ISR & DFSDM_FLT0ISR_SCDF) >> (24U + channel)) == 0U)
    {


        // if (Timeout -- == 0U) {
        //     return HAL_TIMEOUT;
        // }

    }

    /* Clear short circuit detection flag */
    DFSDM0_Filter0->FLT0ICR = (1UL << (DFSDM_FLT0ICR_CLRSCDF_OFS + channel));



}


void dfsdm_clear_channel_scd_it(DFSDM_Channel_HandleTypeDef *hdfsdm_channel)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t channel;

  /* Clear short circuit detection flag */
  channel = dfsdm_get_channel_from_instance(hdfsdm_channel->Instance);
  DFSDM0_Filter0->FLT0ICR = (1UL << (DFSDM_FLT0ICR_CLRSCDF_OFS + channel));


}

void dfsdm_channel_scd_stop_it(DFSDM_Channel_HandleTypeDef *hdfsdm_channel)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t channel;



    /* Stop short circuit detection */
    hdfsdm_channel->Instance->CH0CFGR1 &= ~(DFSDM_CH0CFGR1_SCDEN);

    /* Clear short circuit detection flag */
    channel = dfsdm_get_channel_from_instance(hdfsdm_channel->Instance);
    DFSDM0_Filter0->FLT0ICR = (1UL << (DFSDM_FLT0ICR_CLRSCDF_OFS + channel));

    /* Disable short circuit detection interrupt */
    DFSDM0_Filter0->FLT0CR2 &= ~(DFSDM_FLT0CR2_SCDIE);

}



 void dfsdm_reg_conv_stop(DFSDM_Filter_HandleTypeDef *hdfsdm_filter)
{
  /* Disable DFSDM filter */
  hdfsdm_filter->Instance->FLT0CR1 &= ~(DFSDM_FLT0CR1_DFEN);

  /* If regular trigger was synchronous, reset RSYNC bit in DFSDM_FLTCR1 register */
  if (hdfsdm_filter->RegularTrigger == DFSDM_FILTER_SYNC_TRIGGER)
  {
    hdfsdm_filter->Instance->FLT0CR1 &= ~(DFSDM_FLT0CR1_RSYNC);
  }

  /* Enable DFSDM filter */
  hdfsdm_filter->Instance->FLT0CR1 |= DFSDM_FLT0CR1_DFEN;

  /* If injected conversion was in progress, restart it */
  if (hdfsdm_filter->State == HAL_DFSDM_FILTER_STATE_REG_INJ)
  {
    if (hdfsdm_filter->InjectedTrigger == DFSDM_FILTER_SW_TRIGGER)
    {
      hdfsdm_filter->Instance->FLT0CR1 |= DFSDM_FLT0CR1_JSWSTART;
    }
    /* Update remaining injected conversions */
    hdfsdm_filter->InjConvRemaining = (hdfsdm_filter->InjectedScanMode == ENABLE) ? \
                                      hdfsdm_filter->InjectedChannelsNbr : 1U;
  }

  /* Update DFSDM filter state */
  hdfsdm_filter->State = (hdfsdm_filter->State == HAL_DFSDM_FILTER_STATE_REG) ? \
                         HAL_DFSDM_FILTER_STATE_READY : HAL_DFSDM_FILTER_STATE_INJ;
}

void dfsdm_inj_conv_start(DFSDM_Filter_HandleTypeDef *hdfsdm_filter)
{
  /* Check injected trigger */
  if (hdfsdm_filter->InjectedTrigger == DFSDM_FILTER_SW_TRIGGER)
  {
    /* Software start of injected conversion */
    hdfsdm_filter->Instance->FLT0CR1 |= DFSDM_FLT0CR1_JSWSTART;
  }
  else /* external or synchronous trigger */
  {
    /* Disable DFSDM filter */
    hdfsdm_filter->Instance->FLT0CR1 &= ~(DFSDM_FLT0CR1_DFEN);

    if (hdfsdm_filter->InjectedTrigger == DFSDM_FILTER_SYNC_TRIGGER)
    {
      /* Set JSYNC bit in DFSDM_FLTCR1 register */
      hdfsdm_filter->Instance->FLT0CR1 |= DFSDM_FLT0CR1_JSYNC;
    }
    else /* external trigger */
    {
      /* Set JEXTEN[1:0] bits in DFSDM_FLTCR1 register */
      hdfsdm_filter->Instance->FLT0CR1 |= hdfsdm_filter->ExtTriggerEdge;
    }

    /* Enable DFSDM filter */
    hdfsdm_filter->Instance->FLT0CR1 |= DFSDM_FLT0CR1_DFEN;

    /* If regular conversion was in progress, restart it */
    if ((hdfsdm_filter->State == HAL_DFSDM_FILTER_STATE_REG) && \
        (hdfsdm_filter->RegularTrigger == DFSDM_FILTER_SW_TRIGGER))
    {
      hdfsdm_filter->Instance->FLT0CR1 |= DFSDM_FLT0CR1_RSWSTART;
    }
  }
  /* Update DFSDM filter state */
  hdfsdm_filter->State = (hdfsdm_filter->State == HAL_DFSDM_FILTER_STATE_READY) ? \
                         HAL_DFSDM_FILTER_STATE_INJ : HAL_DFSDM_FILTER_STATE_REG_INJ;
}


 void dfsdm_inj_conv_stop(DFSDM_Filter_HandleTypeDef *hdfsdm_filter)
{
  /* Disable DFSDM filter */
  hdfsdm_filter->Instance->FLT0CR1 &= ~(DFSDM_FLT0CR1_DFEN);

  /* If injected trigger was synchronous, reset JSYNC bit in DFSDM_FLTCR1 register */
  if (hdfsdm_filter->InjectedTrigger == DFSDM_FILTER_SYNC_TRIGGER)
  {
    hdfsdm_filter->Instance->FLT0CR1 &= ~(DFSDM_FLT0CR1_JSYNC);
  }
  else if (hdfsdm_filter->InjectedTrigger == DFSDM_FILTER_EXT_TRIGGER)
  {
    /* Reset JEXTEN[1:0] bits in DFSDM_FLTCR1 register */
    hdfsdm_filter->Instance->FLT0CR1 &= ~(DFSDM_FLT0CR1_JEXTEN_MASK);
  }
  else
  {
    /* Nothing to do */
  }

  /* Enable DFSDM filter */
  hdfsdm_filter->Instance->FLT0CR1 |= DFSDM_FLT0CR1_DFEN;

  /* If regular conversion was in progress, restart it */
  if ((hdfsdm_filter->State == HAL_DFSDM_FILTER_STATE_REG_INJ) && \
      (hdfsdm_filter->RegularTrigger == DFSDM_FILTER_SW_TRIGGER))
  {
    hdfsdm_filter->Instance->FLT0CR1 |= DFSDM_FLT0CR1_RSWSTART;
  }

  /* Update remaining injected conversions */
  hdfsdm_filter->InjConvRemaining = (hdfsdm_filter->InjectedScanMode == ENABLE) ? \
                                    hdfsdm_filter->InjectedChannelsNbr : 1U;

  /* Update DFSDM filter state */
  hdfsdm_filter->State = (hdfsdm_filter->State == HAL_DFSDM_FILTER_STATE_INJ) ? \
                         HAL_DFSDM_FILTER_STATE_READY : HAL_DFSDM_FILTER_STATE_REG;
}

void dfsdm_channel_ckab_start_it(DFSDM_Channel_HandleTypeDef *hdfsdm_channel)
{

  uint32_t channel;



    /* Get channel number from channel instance */
    channel = dfsdm_get_channel_from_instance(hdfsdm_channel->Instance);



    /* Clear clock absence flag */
    while ((((DFSDM0_Filter0->FLT0ISR & DFSDM_FLT0ISR_CKABF) >> (16U + channel)) & 1U) != 0U)
    {
        DFSDM0_Filter0->FLT0ICR = (1UL << (DFSDM_FLT0ICR_CLRCKABF_OFS + channel));


    }

    DFSDM0_Filter0->FLT0CR2 |= DFSDM_FLT0CR2_CKABIE;
    /* Start clock absence detection */
    hdfsdm_channel->Instance->CH0CFGR1 |= DFSDM_CH0CFGR1_CKABEN;


}

void dfsdm_clear_channel_ckab_it(DFSDM_Channel_HandleTypeDef *hdfsdm_channel)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t channel;
  uint32_t tickstart;

  /* Get channel number from channel instance */
  channel = dfsdm_get_channel_from_instance(hdfsdm_channel->Instance);

  DFSDM0_Filter0->FLT0ICR = (1UL << (DFSDM_FLT0ICR_CLRCKABF_OFS + channel));

}


void dfsdm_channel_ckab_stop_it(DFSDM_Channel_HandleTypeDef *hdfsdm_channel)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t channel;


    /* Stop clock absence detection */
    hdfsdm_channel->Instance->CH0CFGR1 &= ~(DFSDM_CH0CFGR1_CKABEN);

    /* Clear clock absence flag */
    channel = dfsdm_get_channel_from_instance(hdfsdm_channel->Instance);
    DFSDM0_Filter0->FLT0ICR = (1UL << (DFSDM_FLT0ICR_CLRCKABF_OFS + channel));

    /* Disable clock absence detection interrupt */
    DFSDM0_Filter0->FLT0CR2 &= ~(DFSDM_FLT0CR2_CKABIE);

}


/**
  * @brief  This function allows to poll for the clock absence detection.
  * @param  hdfsdm_channel DFSDM channel handle.
  * @param  Timeout Timeout value in milliseconds.
  * @retval HAL status
  */
void dfsdm_channel_poll_for_ckab(const DFSDM_Channel_HandleTypeDef *hdfsdm_channel,
                                               uint32_t Timeout)
{
  uint32_t tickstart;
  uint32_t channel;



    /* Get channel number from channel instance */
    channel = dfsdm_get_channel_from_instance(hdfsdm_channel->Instance);



    /* Wait clock absence detection */
    while ((((DFSDM0_Filter0->FLT0ISR & DFSDM_FLT0ISR_CKABF) >> (16U + channel)) & 1U) == 0U)
    {
        if (Timeout -- == 0U) {
            // return HAL_TIMEOUT;
        }
    }

    /* Clear clock absence detection flag */
    DFSDM0_Filter0->FLT0ICR = (1UL << (DFSDM_FLT0ICR_CLRCKABF_OFS + channel));


}




/**
  * @brief  This function allows to start filter analog watchdog in interrupt mode.
  * @param  hdfsdm_filter DFSDM filter handle.
  * @param  awdParam DFSDM filter analog watchdog parameters.
  * @retval HAL status
  */
void dfsdm_filter_awd_start_it(DFSDM_Filter_HandleTypeDef   *hdfsdm_filter,
                                              const DFSDM_Filter_AwdParamTypeDef *awdParam)
{




    /* Set analog watchdog data source */
    hdfsdm_filter->Instance->FLT0CR1 &= ~(DFSDM_FLT0CR1_AWFSEL);
    hdfsdm_filter->Instance->FLT0CR1 |= awdParam->DataSource;

    /* Set thresholds and break signals */
    hdfsdm_filter->Instance->FLT0AWHTR &= ~(DFSDM_FLT0AWHTR_AWHT_MASK | DFSDM_FLT0AWHTR_BKAWH_MASK);
    hdfsdm_filter->Instance->FLT0AWHTR |= (((uint32_t) awdParam->HighThreshold << DFSDM_FLT0AWHTR_AWHT_OFS) | awdParam->HighBreakSignal);
    hdfsdm_filter->Instance->FLT0AWLTR &= ~(DFSDM_FLT0AWLTR_AWLT_MASK | DFSDM_FLT0AWLTR_BKAWL_MASK);
    hdfsdm_filter->Instance->FLT0AWLTR |= (((uint32_t) awdParam->LowThreshold << DFSDM_FLT0AWLTR_AWLT_OFS) | awdParam->LowBreakSignal);

    /* Set channels and interrupt for analog watchdog */
    hdfsdm_filter->Instance->FLT0CR2 &= ~(DFSDM_FLT0CR2_AWDCH_MASK);
    hdfsdm_filter->Instance->FLT0CR2 |= (((awdParam->Channel & DFSDM_LSB_MASK) << DFSDM_FLT0CR2_AWDCH_OFS) | DFSDM_FLT0CR2_AWDIE);

}

/**
  * @brief  This function allows to stop filter analog watchdog in interrupt mode.
  * @param  hdfsdm_filter DFSDM filter handle.
  * @retval HAL status
  */
void dfsdm_filter_awd_stop_it(DFSDM_Filter_HandleTypeDef *hdfsdm_filter)
{

    /* Reset channels for analog watchdog and deactivate interrupt */
    hdfsdm_filter->Instance->FLT0CR2 &= ~(DFSDM_FLT0CR2_AWDCH_MASK | DFSDM_FLT0CR2_AWDIE);

    /* Clear all analog watchdog flags */
    hdfsdm_filter->Instance->FLT0AWCFR = (DFSDM_FLT0AWCFR_CLRAWHTF_MASK | DFSDM_FLT0AWCFR_CLRAWLTF_MASK);

    /* Reset thresholds and break signals */
    hdfsdm_filter->Instance->FLT0AWHTR &= ~(DFSDM_FLT0AWHTR_AWHT_MASK | DFSDM_FLT0AWHTR_BKAWH_MASK);
    hdfsdm_filter->Instance->FLT0AWLTR &= ~(DFSDM_FLT0AWLTR_AWLT_MASK | DFSDM_FLT0AWLTR_BKAWL_MASK);

    /* Reset analog watchdog data source */
    hdfsdm_filter->Instance->FLT0CR1 &= ~(DFSDM_FLT0CR1_AWFSEL);

}

FlagStatus dfsdm_get_it_status(DFSDM_Filter_HandleTypeDef *hdfsdm_filter, uint32_t DFSDM_IT)
{
    if (hdfsdm_filter->Instance->FLT0ISR & DFSDM_IT) {
        return SET;
    } else {
        return RESET;
    }
}


uint32_t dfsdm_get_awtf_status(DFSDM_Filter_HandleTypeDef *hdfsdm_filter)
{

        return ((hdfsdm_filter->Instance->FLT0AWSR) );

}


uint32_t dfsdm_get_isr_status(DFSDM_Filter_HandleTypeDef *hdfsdm_filter)
{

    return ((hdfsdm_filter->Instance->FLT0ISR) );

}


void dfsdm_channel_data_inr(DFSDM_Channel_HandleTypeDef *hdfsdm_channel, uint32_t Data)
{

    uint32_t channel;

    hdfsdm_channel->Instance->CH0DATINR = Data;



}