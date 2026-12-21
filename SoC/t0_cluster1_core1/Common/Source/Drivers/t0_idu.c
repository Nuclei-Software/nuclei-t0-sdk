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
/**
 * @file     t0_idu.c
 * @brief    This file provides all the IDU firmware functions
 */

#include "t0_idu.h"

/**
  * @brief  Get the number of hardware harts reported by IDU.
  *
  * @param  base       IDU register base address
  * @return number of harts
  */
uint32_t idu_get_hart_num(unsigned long base)
{
    return REG32(base + IDU_HART_NUM_OFFSET);
}

/**
  * @brief  Get the number of processors reported by IDU.
  *
  * @param  base       IDU register base address
  * @return number of processors
  */
uint32_t idu_get_process_num(unsigned long base)
{
    return REG32(base + IDU_CPU_NUM_OFFSET);
}

/**
  * @brief  Get the number of semaphores reported by IDU.
  *
  * @param  base       IDU register base address
  * @return number of semaphores
  */
uint32_t idu_get_semaphore_num(unsigned long base)
{
    return REG32(base + IDU_SEMAPHORE_NUM_OFFSET);
}

/**
  * @brief  Get the inter-core interrupt info field of the given core.
  *
  * @param  base       IDU register base address
  * @param  receive_core_id target core id
  * @return ICI info value (bit 31:24 of the core register)
  */
uint32_t idu_get_processx_ici_info(unsigned long base, uint32_t receive_core_id)
{
    return ((REG32(base + receive_core_id*4) & BITS(24,31))>>24);
}

/**
  * @brief  Get the inter-core interrupt status field of the given core.
  *
  * @param  base       IDU register base address
  * @param  receive_core_id target core id
  * @return ICI status value (bit 24:0 of the core register)
  */
uint32_t idu_get_processx_ici_status(unsigned long base, uint32_t receive_core_id)
{
    return (REG32(base + receive_core_id*4) & BITS(0,24));
}

/**
  * @brief  Clear the inter-core interrupt of the given core by writing the register.
  *
  * @param  base       IDU register base address
  * @param  core_id    target core id
  * @param  val        value written to the core register
  */
void idu_processx_clear_ici(unsigned long base, uint32_t core_id, uint32_t val)
{
    REG32(base + core_id *4) = val;
}

/**
  * @brief  Send an inter-core interrupt from one core to another.
  *
  * @param  base       IDU register base address
  * @param  send_core_id source core id
  * @param  receive_core_id target core id
  */
void idu_send_ici(unsigned long base, uint32_t send_core_id, uint32_t receive_core_id)
{
    REG32(base + IDU_IRQ_SEND_RECEIVE_CORE_ID_OFFSET) = (send_core_id | receive_core_id);
}

/* int distribution fcfc mode*/
/**
  * @brief  Try to claim the interrupt as the first core in fcfc distribution mode.
  *
  * @param  base       IDU register base address
  * @param  int_id     interrupt id
  * @param  core_id    core id that tries to claim
  * @return 1 when this core won the claim, 0 otherwise
  */
uint32_t idu_is_first_claim(unsigned long base, uint32_t int_id, uint32_t core_id)
{
    uint32_t reg;
    REG32(base + IDU_SOC_INT_INDICATOR_OFFSET + (int_id) * 4) = BIT(core_id);
    if (BIT(core_id) != REG32(base + IDU_SOC_INT_INDICATOR_OFFSET + (int_id) * 4)) {
        return 0;
    }
    return 1;
}

/**
  * @brief  Get the claim register value of the given interrupt.
  *
  * @param  base       IDU register base address
  * @param  int_id     interrupt id
  * @return claim register value
  */
uint32_t idu_get_claim(unsigned long base, uint32_t int_id)
{
    return REG32(base + IDU_SOC_INT_INDICATOR_OFFSET + (int_id) * 4);
}

/**
  * @brief  Set the claim register of the given interrupt.
  *
  * @param  base       IDU register base address
  * @param  int_id     interrupt id
  * @param  val        value written to the claim register
  */
void idu_set_claim(unsigned long base, uint32_t int_id, uint32_t val)
{
    REG32(base + IDU_SOC_INT_INDICATOR_OFFSET + (int_id) * 4)= val;
}

/* event */
/**
  * @brief  Select the event routed to the given core.
  *
  * @param  base       IDU register base address
  * @param  core_id    target core id
  * @param  val        event selection value
  */
void idu_set_event_sel(unsigned long base,uint32_t core_id, uint32_t val)
{
    REG32(base + IDU_IRQ_HART0_EVENT_SEL + core_id *4) = val;
}

/**
  * @brief  Configure the given interrupt as an event source.
  *
  * @param  base       IDU register base address
  * @param  int_id     interrupt id to convert
  */
void idu_set_irq_as_event(unsigned long base, uint32_t int_id)
{
    REG32(base + IDU_SOC_IRQ_AS_EVENT_EN_GRP0 + (int_id/32)*4)=BIT(int_id%32);
}

/* semaphore */
/**
  * @brief  Set the semaphore register of the given id.
  *
  * @param  base       IDU register base address
  * @param  id         semaphore id
  * @param  val        value written to the semaphore register
  */
void idu_set_semaphore_status(unsigned long base, uint32_t id,uint32_t val)
{
    REG32(base + IDU_SEMAPHORE_STATUS_OFFSET + id * 4)=val;
}

/**
  * @brief  Get the semaphore register value of the given id.
  *
  * @param  base       IDU register base address
  * @param  id         semaphore id
  * @return semaphore register value
  */
uint32_t idu_get_semaphore_status(unsigned long base, uint32_t id)
{
    return REG32(base + IDU_SEMAPHORE_STATUS_OFFSET + id * 4);
}

/**
  * @brief  Write and read back the semaphore register to check the access.
  *
  * @param  base       IDU register base address
  * @param  id         semaphore id
  * @param  val        value written and verified
  * @return 1 when the read back value matches, 0 otherwise
  */
uint32_t idu_check_semaphore_status(unsigned long base, uint32_t id,uint32_t val)
{
    REG32(base + IDU_SEMAPHORE_STATUS_OFFSET + id * 4) = val;
    if (REG32(base + IDU_SEMAPHORE_STATUS_OFFSET + id * 4) == val) {
        return 1;
    }else{
        return 0;
    }
}

/* lock idu*/
/**
  * @brief  Lock the NMI configuration by writing the unlock sequence.
  *
  * @param  base       IDU register base address
  */
void idu_lock_nmi(unsigned long base)
{
    REG32(base + IDU_NMI_LOCK_OFFSET)=0x12345678;
    REG32(base + IDU_NMI_LOCK_OFFSET)=0x90CDEFAB;
}

/**
  * @brief  Select the NMI source of the given core.
  *
  * @param  base       IDU register base address
  * @param  core_id    target core id
  * @param  val        NMI selection value
  */
void idu_set_nmi_sel(unsigned long base,uint32_t core_id,uint32_t val)
{
    REG32(base + IDU_NMI_SEL_OFFSET + core_id * 4)=val;
}

/**
  * @brief  Get the NMI selection register value of the given core.
  *
  * @param  base       IDU register base address
  * @param  core_id    target core id
  * @return NMI selection register value
  */
uint32_t idu_get_lock_nmi(unsigned long base,uint32_t core_id)
{
    return REG32(base + IDU_NMI_SEL_OFFSET + core_id * 4);
}
