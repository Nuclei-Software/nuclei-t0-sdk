/* Includes ------------------------------------------------------------------*/
#include "nuclei_sdk_hal.h"
/* ------------ Define The Configuration Of the TRNG ------------*/
#define   TICK_SCALE     (0x2)     /* 3bit valid, Set the period of a tick,range: 0~~4 */
#define   INIT_TIME      (0x3)    /* 8bit valid, Set the time length of init process,Uint tick  */
#define   PP_RD_TH       (120)    /* 8bit valid, Timeout threshold,Unit tick */
#define   SLEEP_OPT      (0x1)     /* 2bit valid, Sleep option */

#define   SRC_EN         (0x0f)     /* 8bit valid, Select the trng oscillator source */
#define   R0_EN          (0x7f)     /* 7bit valid, Ro Source Selecte of ro_grp0 */
#define   R1_EN          (0x7f)     /* 7bit valid, Ro Source Selecte of ro_grp1 */
#define   R2_EN          (0x7f)     /* 7bit valid, Ro Source Selecte of ro_grp2 */
#define   R3_EN          (0x7f)     /* 7bit valid, Ro Source Selecte of ro_grp3 */

#define   VNC_EN         (0x0)      /* 4bit valid, Von correction enable */
#define   SIMPFLIP_EN    (0x0)      /* 4bit valid, Simple flip enable */

#define   TIMES          64
/* Private function prototypes -----------------------------------------------*/
void TRNG0_Config(void);

ErrStatus rand_num_seq_check(uint32_t arr[], uint32_t len)
{
	uint8_t index_bf = 0;
    uint8_t index_bh = 0;
    for (uint32_t i = 0; i < len - 1; i++) {
		index_bf = (uint8_t)(arr[i] & 0x0F);
        index_bh = (uint8_t)(arr[i + 1] & 0x0F);
        if (((index_bf + 1) & 0x0F) > index_bh) {
            return ERROR;
        }
	}
	return SUCCESS;
}

void main(void)
{
    #ifdef MISC_HAS_TRNG0_HAS_CLK
    trng0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_TRNG0_RST
    trng0_set_rst(DISABLE);
    trng0_set_rst(ENABLE);
    #endif
    #ifdef MISC_HAS_TRNG0_CLK_SMP_DIV
	trng0_clk_smp_div(80);
	#endif
    
    uint32_t run_times = 0;
    uint32_t rng_data[TIMES] = {0};
    uint32_t cnt = 0;
    FlagStatus init_done_flag = SET;       
	
    TRNG0_Config();

    /* Wait noise initialization done */
    do {
        init_done_flag = trng_get_init_done_status(TRNG0, TRNG_ST_INIT_DONE );
        cnt++;
    } while ((init_done_flag == RESET) && (cnt < 800));

    if (init_done_flag == RESET) {
    #ifndef CFG_SIMULATION
        printf("Init Trng Error \r\n");
    #endif
        simulation_fail();
        while (1);
    }
    while (run_times < TIMES) {	
	    /* Wait data is avaliable to read out */
        if (trng_get_debug_data_valid_status(TRNG0, TRNG_DBG_DAT_V_SRC_DAT_VLD)) {
            rng_data[run_times] = trng_get_dbg_number(TRNG0);
            run_times++;
        }
        if (trng_get_debug_data_valid_status(TRNG0, TRNG_DBG_DAT_V_PRE_READ_ST_SRC)) {
        #ifndef CFG_SIMULATION
            printf("may be device fault!\r\n");
        #endif
            break;
        }
    }
    if (trng_rcve_err_flag_status(TRNG0, TRNG_RCVE_OFIFO_OVERFLOW)) {
    #ifndef CFG_SIMULATION
        printf("lost of data, need to decrease trng clock or fast to read the data!\r\n");
    #endif
    }
    
    trng_cmd(TRNG0, TRNG_CTRL_EN | TRNG_CTRL_DBG_MODE_EN, DISABLE);
#ifndef CFG_SIMULATION
    for (int i = 0; i < TIMES; i++) {
        printf("%08x\r\n", rng_data[i]);
    }
#endif
    if (rand_num_seq_check(rng_data, run_times) == ERROR) {
        simulation_fail();
    } else {
        simulation_pass();
    }
    while(1);
}

/**
  * \brief  Configure TRNG Work Parameters.
  */
void TRNG0_Config(void)
{ 
    TRNG_InitTypeDef TRNG_InitStructure = {0};
    
    TRNG_InitStructure.TRNG_Tick_Scale         = TICK_SCALE;
    TRNG_InitStructure.TRNG_Init_Time          = INIT_TIME;
    TRNG_InitStructure.TRNG_Pp_Rd_Th           = PP_RD_TH;
    TRNG_InitStructure.TRNG_Sleep_Opt          = SLEEP_OPT;
    TRNG_InitStructure.TRNG_Data_Ready_Cnt_Th  = 1;

    TRNG_InitStructure.TRNG_Vnc_En      = VNC_EN ;
    TRNG_InitStructure.TRNG_SimpFlip_En = SIMPFLIP_EN;

    TRNG_InitStructure.TRNG_Src_En  = SRC_EN;
    TRNG_InitStructure.TRNG_Cb_Pp   = 0;
    TRNG_InitStructure.TRNG_Cb_Ht   = 0;
    TRNG_InitStructure.TRNG_R0_En   = R0_EN;
    TRNG_InitStructure.TRNG_R1_En   = R1_EN;
    TRNG_InitStructure.TRNG_R2_En   = R2_EN;
    TRNG_InitStructure.TRNG_R3_En   = R3_EN;

    TRNG_InitStructure.TRNG_Cond_En      = 0;
    TRNG_InitStructure.TRNG_Dup_Chk_En   = 1;
    TRNG_InitStructure.TRNG_Cond_Keysize = 0;
    TRNG_InitStructure.TRNG_Cond_Blk_Len = 128;

	trng_init(TRNG0, &TRNG_InitStructure);
    trng_health_cmd(TRNG0, 0x7FF, DISABLE);
    /* TRNG & debug mode enable */
    trng_cmd(TRNG0, TRNG_CTRL_EN | TRNG_CTRL_DBG_MODE_EN, ENABLE);
}
