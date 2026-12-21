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
#define   R2_EN          (0x7f)     /* 7bit valid, Ro Source Selecte of ro_grp1 */
#define   R3_EN          (0x7f)     /* 7bit valid, Ro Source Selecte of ro_grp1 */

#define   VNC_EN         (0x0)      /* 4bit valid, Von correction enable */
#define   SIMPFLIP_EN    (0x0)      /* 4bit valid, Simple flip enable */

#define   TIMES          100
uint32_t rng_data[TIMES];
/* Private function prototypes -----------------------------------------------*/
void TRNG0_Config(void);

uint32_t check_repeat(uint32_t arr[], uint32_t len)
{
	uint32_t i=0;
	uint32_t j=0;
 
	for (i = 0; i < len-1;i++) {
		for (j = i+1; j < len; j++) {
			if (arr[i] == arr[j])
				return 1;
		}
	}
	return 0;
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
    
	uint32_t run_times = 0;
    uint32_t cnt = 0;
	FlagStatus init_done_flag = SET;
	TRNG0_Config();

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
	/* Infinite loop */
    cnt = 0;
    while ((run_times < TIMES) && (cnt < 0x1fff)) {
        if (trng_get_data_valid_status(TRNG0, TRNG_DAT_V_DATA_READY)) {
            rng_data[run_times] = trng_get_random_number(TRNG0);
            run_times++;
            cnt = 0;  
        }
        if (trng_get_data_valid_status(TRNG0, TRNG_DAT_V_PRE_READ_ST)) {
        #ifndef CFG_SIMULATION
            printf("may be device fault!\r\n");
        #endif
            break;
        }
    }
    trng_cmd(TRNG0, TRNG_CTRL_EN, DISABLE);
    if ((run_times < TIMES) && (cnt >= 0x1fff)) {
    #ifndef CFG_SIMULATION
        printf("timeout! \r\n");
    #endif
        simulation_fail();
    } else if(check_repeat(rng_data, run_times)) {
        simulation_fail();
    } else {
        simulation_pass();
    }
    while(1);
}

/*******************************************************************************
* Function Name  : TRNG_Configuration
* Description    : Configure TRNG Work Parameters
* Input          : None
* Output         : None
* Return         : None
* Attention		 : None
*******************************************************************************/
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

    TRNG_InitStructure.TRNG_Cond_En      = 1;
    TRNG_InitStructure.TRNG_Dup_Chk_En   = 1;
    TRNG_InitStructure.TRNG_Cond_Keysize = 0;
    TRNG_InitStructure.TRNG_Cond_Blk_Len = 128;

    trng_init(TRNG0, &TRNG_InitStructure);
    trng_health_cmd(TRNG0, 0x7FF, DISABLE);
    trng_cmd(TRNG0, TRNG_CTRL_EN , ENABLE);

}
