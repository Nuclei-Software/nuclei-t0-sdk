#include <stdio.h>
#include "nuclei_sdk_soc.h"
#include <stdlib.h>

#define TWO_RANK_EN

extern void lpddr4_init(void);

void main(void)
{
    lpddr4_init();

    /******************************************/
    /************* ddr test start *************/
    /******************************************/
#ifndef INLN_ECC_EN
#ifdef DDRC_BIST_EN // inln_ecc must be disabled when run bist
    REG32(DDR_CTRL_BASE+XDC_ECC_SCRB_CTRL_OFFSET) =
            XDC_ECC_SCRB_CTRL_SCRB_EN_VAL(0x0);
    REG32(DDR_CTRL_BASE+XDC_ECC_SCRB_ADDR0_OFFSET) =
            XDC_ECC_SCRB_ADDR0_SCRB_ADDR_START_0(DDR_ADDR_OFST/DDR_PHY_DBYTE_NUM);
    REG32(DDR_CTRL_BASE+XDC_ECC_SCRB_ADDR1_OFFSET) =
            XDC_ECC_SCRB_ADDR1_SCRB_ADDR_START_1_VAL(0x0);
    REG32(DDR_CTRL_BASE+XDC_ECC_SCRB_ADDR2_OFFSET) =
#ifndef CFG_SIMULATION
#ifdef TWO_RANK_EN
            XDC_ECC_SCRB_ADDR2_SCRB_ADDR_END_0((LPDDR4_RANK_ADDR_SIZE-0x1)*2/DDR_PHY_DBYTE_NUM);
#else
            XDC_ECC_SCRB_ADDR2_SCRB_ADDR_END_0((LPDDR4_RANK_ADDR_SIZE-0x1)*1/DDR_PHY_DBYTE_NUM);
#endif
#else
            XDC_ECC_SCRB_ADDR2_SCRB_ADDR_END_0(16384);
#endif
    REG32(DDR_CTRL_BASE+XDC_ECC_SCRB_ADDR3_OFFSET) =
            XDC_ECC_SCRB_ADDR3_SCRB_ADDR_END_1_VAL(0x0);
#ifdef DDRC_BIST_PAT_0
    REG32(DDR_CTRL_BASE+XDC_ECC_SCRB_WDATA0_OFFSET) =
            XDC_ECC_SCRB_WDATA0_SCRB_WDATA_0(0x5aa55aa5);
    DDR_DBG_INFO("xdc bist start, wdata pattern=0x%x\n", 0x5aa55aa5);
#else
    REG32(DDR_CTRL_BASE+XDC_ECC_SCRB_WDATA0_OFFSET) =
            XDC_ECC_SCRB_WDATA0_SCRB_WDATA_0(0x00ff00ff);
    DDR_DBG_INFO("xdc bist start, wdata pattern=0x%x\n", 0x00ff00ff);
#endif
    REG32(DDR_CTRL_BASE+XDC_ECC_SCRB_CTRL_OFFSET) =
            XDC_ECC_SCRB_CTRL_SCRB_EN_VAL(0x0) |
            XDC_ECC_SCRB_CTRL_BIST_EN_VAL(0x1) |
            XDC_ECC_SCRB_CTRL_BIST_MODE(0x0) |
            XDC_ECC_SCRB_CTRL_BIST_4BEAT_INV_VAL(0x1) |
            XDC_ECC_SCRB_CTRL_BIST_BYTE_INV(0x0);
    REG32(DDR_CTRL_BASE+XDC_ECC_SCRB_CTRL_OFFSET) =
            REG32(DDR_CTRL_BASE+XDC_ECC_SCRB_CTRL_OFFSET) |
            XDC_ECC_SCRB_CTRL_SCRB_EN_VAL(0x1) ;
    while(1){
        DDR_DLY_1MS(1000);
        status = REG32(DDR_CTRL_BASE+XDC_ECC_SCRB_STATUS_OFFSET);
        DDR_DBG_INFO("scrb_status=0x%x, scrb_done=%x, scrb_pdi=%x, bist_err=%x, exp_data=%x, err_data=%x\n",
            status,
            status & XDC_ECC_SCRB_STATUS_SCRB_DONE,
            (status & XDC_ECC_SCRB_STATUS_SCRB_PDI) >> 1,
            (status & XDC_ECC_SCRB_STATUS_BIST_ERR) >> 4,
            REG32(DDR_CTRL_BASE+XDC_BIST_EXP_DATA_OFFSET),
            REG32(DDR_CTRL_BASE+XDC_BIST_ERR_DATA_OFFSET)
        );
        if (status & XDC_ECC_SCRB_STATUS_BIST_ERR)
        {
            return;
        }
    };
#endif
#endif

#if DDR_DBG_EN == 1
    ErrStatus dma_test_status;
    uint32_t dma_init_check_ddr_repeat_num = 128; // 128*8192 byte = 1MB
#ifdef INLN_ECC_EN
#ifdef TWO_RANK_EN
    uint32_t dma_ddr2ddr_repeat_num = 768;
#else
    uint32_t dma_ddr2ddr_repeat_num = 384;
#endif
#else
#ifdef TWO_RANK_EN
    uint32_t dma_ddr2ddr_repeat_num = 1024; // 1GB
#else
    uint32_t dma_ddr2ddr_repeat_num = 512;  // 512MB
#endif
#endif
    uint32_t test_cnt = 0;

//     #define RANK0_ONLY_DMA_TEST
//     #define RANK1_ONLY_DMA_TEST
#ifdef RANK0_ONLY_DMA_TEST
    uint64_t addr_ofst_0 = DDR_ADDR_OFST;
    uint64_t addr_ofst_1 = DDR_ADDR_OFST + LPDDR4_RANK_ADDR_SIZE/2;
#elifdef RANK1_ONLY_DMA_TEST
    uint64_t addr_ofst_0 = LPDDR4_RANK_ADDR_SIZE;
    uint64_t addr_ofst_1 = LPDDR4_RANK_ADDR_SIZE + LPDDR4_RANK_ADDR_SIZE/2;
#else
    uint64_t addr_ofst_0 = DDR_ADDR_OFST;
#ifdef TWO_RANK_EN
    uint64_t addr_ofst_1 = DDR_ADDR_OFST + LPDDR4_RANK_ADDR_SIZE;
#else
    uint64_t addr_ofst_1 = DDR_ADDR_OFST + LPDDR4_RANK_ADDR_SIZE/2;
#endif
#endif

    while (1)
    {
        DDR_DBG_INFO("test_cnt=%d\n", test_cnt);
        dma_init_ddr(addr_ofst_0, 8192, dma_init_check_ddr_repeat_num); // dma trans byte number = 8192byte, init 1MB in total
        dma_ddr2ddr(addr_ofst_0, addr_ofst_1, 8192*dma_init_check_ddr_repeat_num, dma_ddr2ddr_repeat_num); // trans 1MB each time
        dma_test_status = dma_check_ddr(addr_ofst_1+8192*dma_init_check_ddr_repeat_num*(dma_ddr2ddr_repeat_num-1), 8192, dma_init_check_ddr_repeat_num, TRUE); // dma trans byte number = 8192byte, check 1MB in total

        if (dma_test_status == ERROR)
        {
            DDR_DBG_INFO("abort test due to data error\n");
            break;
        }
#ifdef INLN_ECC_EN
        else if ((REG32(DDR_CTRL_BASE+XDC_ECC_STATUS_OFFSET) & (XDC_ECC_STATUS_UNCORR_ERR_INT | XDC_ECC_STATUS_CORR_ERR_INT)) != 0)
        {
            DDR_DBG_INFO("abort test due to ecc error\n");
            // check ecc err info
            parse_ecc_status();

            uint32_t read_addr;
            read_addr = (REG32(DDR_CTRL_BASE+XDC_ECC_CORR_ADDR1_OFFSET) & 0xf) // col[3:0]
                      | (((REG32(DDR_CTRL_BASE+XDC_ECC_CORR_ADDR0_OFFSET) >> 4) & 0x3) << 4) // bank[1:0]
                      | (((REG32(DDR_CTRL_BASE+XDC_ECC_CORR_ADDR1_OFFSET) >> 4) & 0x7) << 6) // col[6:4]
                      | ((REG32(DDR_CTRL_BASE+XDC_ECC_CORR_ADDR0_OFFSET) >> 12) << 9) // row[15:0]
                      | (((REG32(DDR_CTRL_BASE+XDC_ECC_CORR_ADDR0_OFFSET) >> 6) & 0x1) << 25) // bank[2]
                      | ((REG32(DDR_CTRL_BASE+XDC_ECC_CORR_ADDR0_OFFSET) & 0x1) << 26) // rank[0]
                      | ((REG32(DDR_CTRL_BASE+XDC_ECC_CORR_ADDR1_OFFSET) >> 7) << 27) // col[9:7]
                      ;
            read_addr = read_addr << 1;

            // clear ecc err info
            REG32(DDR_CTRL_BASE+XDC_ECC_RPT_CTRL_OFFSET) =
                XDC_ECC_RPT_CTRL_CORR_ERR_INT_CLR_VAL(1) |
                XDC_ECC_RPT_CTRL_UNCORR_ERR_INT_CLR_VAL(1) |
                XDC_ECC_RPT_CTRL_CORR_ERR_CNT_CLR_VAL(1) |
                XDC_ECC_RPT_CTRL_UNCORR_ERR_CNT_CLR_VAL(1) ;

            DDR_DBG_INFO("\nread addr 0x%08x, rdata63to32=0x%08x, rdata31to0=0x%08x\n", read_addr, (uint32_t)(REG64(read_addr) >> 32), (uint32_t)(REG64(read_addr) & 0xffffffff));
            DDR_DBG_INFO("\nread addr 0x%08x, rdata63to32=0x%08x, rdata31to0=0x%08x\n", read_addr, (uint32_t)(REG64(read_addr) >> 32), (uint32_t)(REG64(read_addr) & 0xffffffff));
            DDR_DBG_INFO("\nread addr 0x%08x, rdata63to32=0x%08x, rdata31to0=0x%08x\n", read_addr, (uint32_t)(REG64(read_addr) >> 32), (uint32_t)(REG64(read_addr) & 0xffffffff));
            DDR_DBG_INFO("\nread addr 0x%08x, rdata63to32=0x%08x, rdata31to0=0x%08x\n", read_addr, (uint32_t)(REG64(read_addr) >> 32), (uint32_t)(REG64(read_addr) & 0xffffffff));
            DDR_DBG_INFO("\nread addr 0x%08x, rdata63to32=0x%08x, rdata31to0=0x%08x\n", read_addr, (uint32_t)(REG64(read_addr) >> 32), (uint32_t)(REG64(read_addr) & 0xffffffff));

            // check ecc err info
            parse_ecc_status();

            break;
        }
#endif
        test_cnt++;
    }

    DDR_DBG_INFO("ddr_phy_dqs_err_intr =0x%x\n", REG32(DDR_PHY_BASE+TOP_GNRL_INTR_STATUS_OFFSET) & TOP_GNRL_INTR_STATUS_DQS_ERR_INT);
#ifdef INLN_ECC_EN
    parse_ecc_status();
#endif

#ifdef CFG_SIMULATION
    if (dma_test_status == SUCCESS)
        simulation_pass();
    else
        simulation_fail();
    while (1);
#endif
#endif

    return;
}
