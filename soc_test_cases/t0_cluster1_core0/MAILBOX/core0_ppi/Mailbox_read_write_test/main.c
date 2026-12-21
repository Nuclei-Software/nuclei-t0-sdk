#include <stdio.h>
#include "nuclei_sdk_hal.h"

#define TIMEOUT_CYCLE           0x1fffffff
/* the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1) */
#define MAILBOX_NUM             0

MAILBOX_TypeDef *CORE0_MAILBOX_ICOCP = ((MAILBOX_TypeDef *) (__PPI_BASE_ADDR));
#define CORE0_MAILBOX_ICOCP_BASE         __PPI_BASE_ADDR

volatile uint32_t lock_ready = 0;

/**
  * \brief memory compare function
  *
  * \param src: source data pointer
  * \param dst: destination data pointer
  * \param length: the compare data length
  *
  * \retval ErrStatus: ERROR or SUCCESS
  */
ErrStatus MemoryCompare(uint32_t* src, uint32_t* dst, uint32_t length)
{
    uint32_t srcTemp, dstTemp;

    while (length--) {
        srcTemp = *src++;
        dstTemp = *dst++;
        if (srcTemp != dstTemp) {
            printf("len: %d, src: %x, dst: %x\r\n", length, srcTemp, dstTemp);
            return ERROR;
        }
    }
    return SUCCESS;
}

void main(void)
{
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    MFlushInvalDCache();
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif
    HartID_Info_Typedef core_id_info;
    core_id_info.d = __RV_CSR_READ(CSR_MHARTID);
    if (core_id_info.b.processor_id == 0) {
        printf("processid: %d, core%d\r\n", core_id_info.b.processor_id, core_id_info.b.core_id);
        #ifdef MISC_HAS_CORE0_PPI_HAS_CLK
        core0_ppi_clk_en(ENABLE);
        #endif
        
        /* Set id_val & id_mask to let host work */
    #ifdef SOC_CLK_CLUSTER1_CORE0_STOP_ON_RESET
        mailbox_kernel_init(CORE0_MAILBOX_ICOCP, 1, 0x4, 0x3ff);
    #else
        mailbox_kernel_init(CORE0_MAILBOX_ICOCP, 1, 0, 0);
    #endif
        /* Let core1 run */ 
        #ifdef SOC_CLK_CLUSTER1_CORE0_STOP_ON_RESET
        soc_clk_cluster1_core0_stop_on_reset(DISABLE);
        #else 
        #ifdef SOC_CLK_CORE1_STOP_ON_RESET
        soc_clk_core1_stop_on_reset(DISABLE);
        #else
        core1_stop_on_reset(DISABLE);
        #endif
        #endif
    } else {
    #ifdef SOC_CLK_CLUSTER1_CORE0_STOP_ON_RESET
        core_id_info.d = __RV_CSR_READ(CSR_MHARTID);
        if ((core_id_info.b.processor_id == 1) || (core_id_info.b.processor_id == 0x10)) {
    #else
        if ((hart_id.b.processor_id == 1 && (hart_id.b.core_id == 0))) {
    #endif
        /* simulation environment, to avoid host first running to access mailbox triggering the exception */
        #ifdef CFG_SIMULATION
            delay_1ms(10);
        #endif
        } else {
            simulation_pass();
            while (1);
        }
    }
    uint64_t mailbox_addr = 0;
    uint32_t wBuf[MAILBOX_SIZE_IN_BYTE/4] = {0};
    uint32_t rBuf[MAILBOX_SIZE_IN_BYTE/4] = {0};
    uint32_t timeout = 0;
    int8_t mailbox_num = -1;

    core_id_info.d = __RV_CSR_READ(CSR_MHARTID);
    if (core_id_info.b.processor_id == 0) {
        uint8_t cycle_cnt = MAILBOX_AVALIABLE_MAX_NUM;
        mailbox_num = 0;
        while (cycle_cnt--) {
            
            mailbox_addr = (CORE0_MAILBOX_ICOCP_BASE + MAILBOX_BASE_ADDR_OFFSET + mailbox_num*MAILBOX_SPACE_OFFSET);
            /* Ensure the host has linked to mailbox */
            while ((mailbox_get_mbx_link_status(CORE0_MAILBOX_ICOCP, mailbox_num) == RESET) && (timeout++ < TIMEOUT_CYCLE));
            if (timeout >= TIMEOUT_CYCLE) {
                printf("wait host to link mailbox timeout!\r\n"); 
                simulation_fail();
                while (1) {}     
            }
            timeout = 0;
            
            /* Wait host write command to mailbox */
            while ((mailbox_get_mbx_in_full_status(CORE0_MAILBOX_ICOCP, mailbox_num) == RESET) && (timeout++ < TIMEOUT_CYCLE));
            if (timeout >= TIMEOUT_CYCLE) {
                printf("wait host write command timeout!\r\n"); 
                simulation_fail();
                while (1) {}     
            }
            timeout = 0;               
            /* Read out from mailbox */
            mailbox_kernel_read_data_from_mailbox_in(CORE0_MAILBOX_ICOCP, mailbox_num, (uint32_t*)(mailbox_addr), rBuf, MAILBOX_SIZE_IN_BYTE/4);
            /* Ensure read command done */
            while ((mailbox_get_mbx_in_full_status(CORE0_MAILBOX_ICOCP, mailbox_num) == SET) && (timeout++ < TIMEOUT_CYCLE));
            if (timeout >= TIMEOUT_CYCLE) {
                printf("kernel read command fail!\r\n"); 
                simulation_fail();
                while (1) {}     
            }

            for (int i = 0; i < MAILBOX_SIZE_IN_BYTE/4; i++) {
                wBuf[i] = (i | (i << 8) | (i << 16) | (cycle_cnt << 24));
            }
            if (ERROR == MemoryCompare(wBuf, rBuf, MAILBOX_SIZE_IN_BYTE/4)) {
                printf("kernel read data error!\r\n");
                simulation_fail();
                while (1) {}     
            }
        #ifndef CFG_SIMULATION
            printf("Kernel read pass!\r\n");
        #endif  

            /* Write to mailbox */
            for (int i = 0; i < MAILBOX_SIZE_IN_BYTE/4; i++) {
                wBuf[i] = 0x5a5a5a00 + cycle_cnt;
            }
            /* Write command to mailbox for host to read */
            mailbox_kernel_write_data_to_mailbox_out(CORE0_MAILBOX_ICOCP, mailbox_num, (uint32_t*)(mailbox_addr), wBuf, MAILBOX_SIZE_IN_BYTE/4);
            /* Wait host to read out */
            while ((SET == mailbox_get_mbx_out_full_status(CORE0_MAILBOX_ICOCP, mailbox_num)) && (timeout++ < TIMEOUT_CYCLE)) ;
            if (timeout >= TIMEOUT_CYCLE) {
                printf("wait host reading command timeout!\r\n"); 
                simulation_fail();   
                while (1) {}   
            } 
        #ifndef CFG_SIMULATION
            printf("Kernel write pass!\r\n");
        #endif
            mailbox_num++;
            
        }
        simulation_pass();
    } else {    /* host */
    #ifdef SOC_CLK_CLUSTER1_CORE0_STOP_ON_RESET
        core_id_info.d = __RV_CSR_READ(CSR_MHARTID);
        if (core_id_info.b.core_id) {
            while (lock_ready == 0);
            simulation_pass();
            while (1);
        }
    #endif
        uint8_t cycle_cnt = MAILBOX_AVALIABLE_MAX_NUM;
        mailbox_num = 0;
        while (cycle_cnt--) {     
            
            mailbox_addr = (CORE0_PPI_RAM_BASE + MAILBOX_BASE_ADDR_OFFSET + mailbox_num*MAILBOX_SPACE_OFFSET);
        
            /* Link to mailbox */
            if (ERROR == mailbox_host_link_to_mbx(CORE0_PPI_RAM, mailbox_num)) { 
                printf("host link to mailbox fail!\r\n");
                simulation_fail();
                while (1) {}   
            }

            /* host write to mailbox */
            for (int i = 0; i < MAILBOX_SIZE_IN_BYTE/4; i++) {
                wBuf[i] = (i | (i << 8) | (i << 16) | (cycle_cnt << 24));
            }
        
            /* Write command to mailbox for kernel to read */
            mailbox_host_write_data_to_mailbox_in(CORE0_PPI_RAM, mailbox_num, (uint32_t*)(mailbox_addr), wBuf, MAILBOX_SIZE_IN_BYTE/4);
            timeout = 0;
            while ((mailbox_get_mbx_in_full_status(CORE0_PPI_RAM, mailbox_num) == SET) && (timeout++ < TIMEOUT_CYCLE));
            if (timeout >= TIMEOUT_CYCLE) {
                printf("wait kernel reading command timeout!\r\n");
                mailbox_host_unlink_mbx(CORE0_PPI_RAM, mailbox_num);
                simulation_fail();
                while (1) {}     
            }
            timeout = 0;
            
        #ifndef CFG_SIMULATION
            delay_1ms(1000);
            printf("Host write pass!\r\n");
        #endif
        
            /* Wait kernel write command */
            while ((mailbox_get_mbx_out_full_status(CORE0_PPI_RAM, mailbox_num) == RESET) && (timeout++ < TIMEOUT_CYCLE));
            if (timeout >= TIMEOUT_CYCLE) {
                printf("wait kernel writing command timeout!\r\n");
                mailbox_host_unlink_mbx(CORE0_PPI_RAM, mailbox_num);
                simulation_fail();
                while (1) {}     
            }
            timeout = 0;
        
            mailbox_host_read_data_from_mailbox_out(CORE0_PPI_RAM, mailbox_num, (uint32_t*)(mailbox_addr), rBuf, MAILBOX_SIZE_IN_BYTE/4);
            /* Ensure read out */
            while ((mailbox_get_mbx_out_full_status(CORE0_PPI_RAM, mailbox_num) == SET) && (timeout++ < TIMEOUT_CYCLE));
            if (timeout >= TIMEOUT_CYCLE) {
                printf("host read command fail!\r\n");
                mailbox_host_unlink_mbx(CORE0_PPI_RAM, mailbox_num);
                simulation_fail();
                while (1) {}     
            }
            timeout = 0;

            /* unlink mailbox */
            mailbox_host_unlink_mbx(CORE0_PPI_RAM, mailbox_num);
            while ((mailbox_get_mbx_link_status(CORE0_PPI_RAM, mailbox_num) == SET) && (timeout++ < TIMEOUT_CYCLE));
            if (timeout >= TIMEOUT_CYCLE) {
                printf("host unlink mailbox fail!\r\n");
                simulation_fail();
                while (1) {}     
            }
            for (int i = 0; i < MAILBOX_SIZE_IN_BYTE/4; i++) {
                wBuf[i] = 0x5a5a5a00 + cycle_cnt;
            }
            if (ERROR == MemoryCompare(wBuf, rBuf, MAILBOX_SIZE_IN_BYTE/4)) {
                printf("Host read command data error!\r\n");
                simulation_fail();  
                while (1) {}    
            }
            mailbox_num++;
        }
    #ifndef CFG_SIMULATION
        delay_1ms(1000);
        printf("Host read pass!\r\n");
    #else
        lock_ready = 1;
        simulation_pass(); 
    #endif   
    }
    
    while (1) {}
}
