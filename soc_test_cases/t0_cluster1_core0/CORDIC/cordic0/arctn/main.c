/**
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

#include <stdio.h>
#include <string.h>
#include "t0_sdk_hal.h"
#include <math.h>
#include <limits.h>
#include <stdint.h>


#include "dsp/support_functions.h"
#include "dsp/fast_math_functions.h"
/* Size of data array */
#define ARRAY_SIZE        15U

/* Reference values in q1.31 format */
#define DELTA_FLOAT  (float)(1.0f / pow(2.0f, 11))  /* Max residual error for Natural Logarithm, 
                                                       with 6 cycles precision: 2^-18 max residual error */

          
/* Initial Float values for arctangent test: x values for tan⁻<C2>?(x) */
/* Values chosen to keep atan(x) within [-1, 1] range for q1.31 format */
static float aRefX_float[ARRAY_SIZE] =
{
  0.0f, 0.1f, 0.2f, 0.3f, 0.4f,
  0.5f, 0.6f, 0.7f, 0.8f, 0.9f,
  1.0f, 0.5f, -0.5f, -1.0f, 0.0f
};

/* x values in q1.31 format */
int32_t aArctanArg_q1_31[ARRAY_SIZE] NOCACHE_RAM_SECTION;

/* Array of calculated arctangent in q1.31 format */
q31_t aCalculatedArctan[ARRAY_SIZE] NOCACHE_RAM_SECTION;

/* Array of calculated arctangent in float format with CMSIS-DSP function */
static float aRefArctan[ARRAY_SIZE];

/* Array of float conversion to q1.31 format of aRefArctan */
static q31_t aRefArctan_q1_31[ARRAY_SIZE];

static float aCalculatedArctan_float[ARRAY_SIZE];
uint32_t state = 0;
uint32_t calculate_complete = 0;
uint32_t i = 0;


void CORDIC0_IRQHandler(void){
    
    if (cordic_get_intr_status(CORDIC0) == SET) {
      aCalculatedArctan[i] = cordic_receive_data(CORDIC0);
      i++;

      if(i==ARRAY_SIZE)
      {

          calculate_complete = 1;
      }

    }

}





void main(void){

    #ifdef MISC_HAS_CORDIC0_HAS_CLK
    cordic0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_CORDIC0_RST
    cordic0_set_rst(DISABLE);
    cordic0_set_rst(ENABLE);
    #endif
    __enable_irq();
    ECLIC_Register_IRQ(CORDIC0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                 ECLIC_LEVEL_TRIGGER, 1, 1,
                                 CORDIC0_IRQHandler);
    




  riscv_float_to_q31(aRefX_float, aArctanArg_q1_31, ARRAY_SIZE);



    CORDIC_InitTypeDef sCordicConfig = {0};

    /*** Configure the CORDIC peripheral ***/
    sCordicConfig.Function         = CORDIC_CSR_FUNC_ATAN;     /* sine function */
    sCordicConfig.Precision        = (CORDIC_CSR_PRECISION_ITER12); /* max precision for q1.31 sine */
    sCordicConfig.Scale            = CORDIC_CSR_SCALE(0);            /* no scale */
    sCordicConfig.NbWrite          = CORDIC_CSR_NARGS_ONE ;          /* One input data: angle. Second input data (modulus) is 1 after cordic reset */
    sCordicConfig.NbRead           = CORDIC_CSR_NRES_ONE;          /* One output data: sine */
    sCordicConfig.InSize           = CORDIC_CSR_ARGSIZE_32BIT;     /* q1.31 format for input data */
    sCordicConfig.OutSize          = CORDIC_CSR_RESSIZE_32BIT;    /* q1.31 format for output data */



  cordic_intr_config(CORDIC0,ENABLE);

  cordic_init(CORDIC0,&sCordicConfig);
  /*## Start calculation of Phase in DMA mode #################################*/


    for(uint32_t Index = 0; Index < ARRAY_SIZE; Index++)
    {
        cordic_send_data(CORDIC0,aArctanArg_q1_31[Index]);

        delay_1ms(1);
    }


  /* Wait the end of CORDIC process */
  while (calculate_complete == 0)
  {
  }
  for (uint32_t index = 0; index < ARRAY_SIZE; index++)
  {
    float atan_val;
    atan_val = atanf(aRefX_float[index]);  /* atan(x) returns value in [-pi/2, pi/2] */
    /* Normalize atan result from [-pi/2, pi/2] to [-1, 1] for q1.31 format */
    aRefArctan[index] = atan_val / (PI );
  }
    // for(uint32_t Index = 0; Index < ARRAY_SIZE; Index++)
    // {
    //   // printf("%x\n", aCalculatedNaturalLog_q1_31[Index]);
    //   printf("%x,p0=%0.6f\r\n",Index,aRefArctan[Index]);
    // }
  /* Convert q1.31 Phase & Modulus results to float */
  riscv_q31_to_float(aCalculatedArctan,aCalculatedArctan_float , ARRAY_SIZE);

    // for(uint32_t Index = 0; Index < ARRAY_SIZE; Index++)
    // {
    //   // printf("%x\n", aCalculatedNaturalLog_q1_31[Index]);
    //   printf("%x,p=%0.6f\r\n",Index,aCalculatedArctan_float[Index]);
    // }
  for (uint32_t i = 0; i < ARRAY_SIZE; i++)
  {
    if (cordic_check_residual_float_error(aCalculatedArctan_float[i], aRefArctan[i], DELTA_FLOAT) == RESET)
    {
      simulation_fail();
    }
  }
  
    simulation_pass();
    while (1) {}

}


