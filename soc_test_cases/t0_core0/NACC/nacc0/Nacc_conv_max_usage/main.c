#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "nuclei_sdk_hal.h"

// #define NACC_EXTRA_MEM_ENABLE

#if defined(NACC_EXTRA_MEM_ENABLE)

#include "simple_conv_bias_data_store.h"
#include "simple_conv_input_data_store.h"
#include "simple_conv_kernel_data_store.h"
#include "simple_conv_quant_mul_data_store.h"
#include "simple_conv_quant_shift_data_store.h"

#define NACC_EXTRA_MEM_ADDR       (0x000000)
#define NACC_EXTRA_MEM_LEN        (256 * 1024 * 1024)

#define STACK_SIZE                   (2048)
#define NACC_DATA_END_ADDR           (NACC_EXTRA_MEM_ADDR + NACC_EXTRA_MEM_LEN - STACK_SIZE)
#define NACC_INPUT_DATA_ADDR         (NACC_DATA_END_ADDR - BASIC_INPUT_SIZE)
#define NACC_KERNEL_DATA_ADDR        (NACC_INPUT_DATA_ADDR - BASIC_FILTER_SIZE)
#define NACC_OUTPUT_DATA_ADDR        (NACC_KERNEL_DATA_ADDR - BASIC_OUTPUT_SIZE)
#define NACC_BIAS_DATA_ADDR          (NACC_OUTPUT_DATA_ADDR - BASIC_OUT_CH * 4)
#define NACC_MULT_DATA_ADDR          (NACC_BIAS_DATA_ADDR - BASIC_OUT_CH * 4)
#define NACC_SHIFT_DATA_ADDR         (NACC_MULT_DATA_ADDR - BASIC_OUT_CH * 4)
NACC_HandleTypeDef nacc_hdl;
volatile uint8_t state0 = 1;

#ifdef NACC_USE_INTERRUPT_MODE
volatile uint8_t full_trans_done_flg = 0;
void NACC0_IRQHandler(void)
{
    /* NACC calculates finish interrupt */
#ifndef CFG_SIMULATION
    printf("Enter Interrupt\r\n");
#endif
    if (nacc_get_it_status(&nacc_hdl, NACC_REG_NACC_INT_STATUS_FULL_TRANS_DONE_INTR) == SET) {
        nacc_clear_it_pending_bit(&nacc_hdl, NACC_REG_NACC_INT_STATUS_FULL_TRANS_DONE_INTR);
        full_trans_done_flg = 1;
    } else if (nacc_get_it_status(&nacc_hdl, NACC_REG_NACC_INT_STATUS_BUS_WR_ERR_INTR) == SET) {
#ifndef CFG_SIMULATION
        printf("Error: BUS_WR_ERR happened!\r\n");
#endif
    } else if (nacc_get_it_status(&nacc_hdl, NACC_REG_NACC_INT_STATUS_BUS_RD_ERR_INTR) == SET) {
#ifndef CFG_SIMULATION
        printf("Error: BUS_RD_ERR happened!\r\n");
#endif
    }
}

/* register irq handler for nacc */
void register_nacc_irq(void)
{
    /* enable global interrupt */
    __enable_irq();
    /* register interrupt NACC_IRQn */
    ECLIC_Register_IRQ(NACC0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                        ECLIC_LEVEL_TRIGGER, 1, 1,
                                        NACC0_IRQHandler);
}
#endif

void nacc_waiting_full_trans_done(void)
{
#ifndef NACC_USE_INTERRUPT_MODE
    while(nacc_get_it_status(&nacc_hdl, NACC_REG_NACC_INT_STATUS_FULL_TRANS_DONE_INTR) == RESET);
#else
    while(!full_trans_done_flg);
    full_trans_done_flg = 0;
#endif
}

void generate_rand_uint8(uint8_t *src, int length)
{
    for (int i = 0; i < length; i++) {
        src[i] = (uint8_t)(rand() % UINT8_MAX - UINT8_MAX / 2);
    }
}

void generate_rand_uint32(uint32_t *src, int length)
{
    for (int i = 0; i < length; i++) {
        src[i] = (uint32_t)(rand() % UINT32_MAX - UINT32_MAX / 2);
    }
}

/* Note: output shift should be in [-31, 0) */
void generate_rand_shift_int32(int32_t *src, int length)
{
    for (int i = 0; i < length; i++) {
        src[i] = -(int32_t)(rand() % 32);
    }
}

int main(void)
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

    #if defined(__CCM_PRESENT) && __CCM_PRESENT == 1
     MFlushInvalDCache();
    #endif

    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
     DisableDCache();
    #endif

    // generate rand data
    generate_rand_uint8(basic_input, BASIC_INPUT_SIZE);
    generate_rand_uint8(basic_weights, BASIC_FILTER_SIZE);

    generate_rand_uint32(basic_bias, BASIC_OUT_CH);
    generate_rand_uint32(basic_output_mult, BASIC_OUT_CH);
    /* Note: output shift should be in [-31, 0) */
    generate_rand_shift_int32(basic_output_shift, BASIC_OUT_CH);

    /* enable global interrupt */
#ifdef NACC_USE_INTERRUPT_MODE
    register_nacc_irq();
#endif

#ifndef CFG_SIMULATION
    int32_t hard_start =0;
    int32_t hard_end =0;
    int32_t hard_time =0;
    srand(__get_rv_cycle()  | __get_rv_instret() | __RV_CSR_READ(CSR_MCYCLE));
#endif

    uint32_t *u32data_bias = (uint32_t*)(CAL_ADDR(NACC_BIAS_DATA_ADDR));
    uint32_t *u32data_mult = (uint32_t*)(CAL_ADDR(NACC_MULT_DATA_ADDR));
    uint32_t *u32data_shift = (uint32_t*)(CAL_ADDR(NACC_SHIFT_DATA_ADDR));
    uint8_t *output = (uint8_t*)(CAL_ADDR(NACC_OUTPUT_DATA_ADDR));
    uint8_t *u8data = (uint8_t*)(CAL_ADDR(NACC_INPUT_DATA_ADDR));
    uint8_t *u8data_wt = (uint8_t*)(CAL_ADDR(NACC_KERNEL_DATA_ADDR));
    for (int i = 0; i < BASIC_INPUT_SIZE; i++) {
        u8data[i] = basic_input[i];
    }
    for (int i = 0; i < BASIC_FILTER_SIZE; i++) {
        u8data_wt[i] = basic_weights[i];
    }

    for (int i = 0; i < BASIC_OUT_CH; i++) {
        u32data_bias[i] = basic_bias[i];
        u32data_mult[i] = basic_output_mult[i];
        u32data_shift[i] = basic_output_shift[i];
    }
    if (hart_id.b.processor_id == 0) {
        memset((uint8_t*)(NACC0_RAM_BASE), 0, NACC0_RAM_SIZE);
    }
    /* Register base address */
    nacc_hdl.reg = NACC0;
    nacc_hdl.FcnOps = NACC_CONVOLUTION;
    /* Input feature image configuration */
    nacc_hdl.InFm.addrL = CAL_ADDR_LO(NACC_INPUT_DATA_ADDR);
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    nacc_hdl.InFm.addrH = CAL_ADDR_HI(NACC_INPUT_DATA_ADDR);
#endif
    nacc_hdl.InFm.dims.h = BASIC_INPUT_H;
    nacc_hdl.InFm.dims.w = BASIC_INPUT_W;
    nacc_hdl.InFm.dims.c = BASIC_IN_CH;
    /* Output feature image configuration */
    nacc_hdl.OutFm.addrL = CAL_ADDR_LO(NACC_OUTPUT_DATA_ADDR);
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    nacc_hdl.OutFm.addrH = CAL_ADDR_HI(NACC_OUTPUT_DATA_ADDR);
#endif
    nacc_hdl.OutFm.dims.h = BASIC_OUTPUT_H;
    nacc_hdl.OutFm.dims.w = BASIC_OUTPUT_W;
    nacc_hdl.OutFm.dims.c = BASIC_OUT_CH;
    /* Kernel configuration */
    nacc_hdl.Kernel.addrL = CAL_ADDR_LO(NACC_KERNEL_DATA_ADDR);
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    nacc_hdl.Kernel.addrH = CAL_ADDR_HI(NACC_KERNEL_DATA_ADDR);
#endif
    nacc_hdl.Kernel.dims.h = BASIC_FILTER_Y;
    nacc_hdl.Kernel.dims.w = BASIC_FILTER_X;
    nacc_hdl.Kernel.dims.c = BASIC_OUT_CH;

    nacc_hdl.Kernel.dilation.h = BASIC_DILATION_Y;
    nacc_hdl.Kernel.dilation.w = BASIC_DILATION_X;
    nacc_hdl.Kernel.stride.h = BASIC_STRIDE_Y;
    nacc_hdl.Kernel.stride.w = BASIC_STRIDE_X;

    /* Conv params configuration */
    nacc_hdl.ConParams.input_offset = BASIC_INPUT_OFFSET;
    nacc_hdl.ConParams.output_offset = BASIC_OUTPUT_OFFSET;
    nacc_hdl.ConParams.padding.h = BASIC_PAD_Y;
    nacc_hdl.ConParams.padding.w = BASIC_PAD_X;

    nacc_hdl.Broadcast.data_in_type = 0;
    nacc_hdl.Broadcast.data_out_type = 0;

    /* Broadcast configuration */
    nacc_hdl.Broadcast.nacc_num = BASIC_BROADCAST_NUM;
    if (nacc_hdl.Broadcast.nacc_num == 0) {
        nacc_hdl.Broadcast.nacc_mode = 0;
    } else {
        if (BASIC_OUT_CH > 64 && BASIC_IN_CH != 3) {
            nacc_hdl.Broadcast.nacc_mode = 1;  /* split kernel */
        } else if (BASIC_OUTPUT_H <= BASIC_BROADCAST_NUM) {
            nacc_hdl.Broadcast.nacc_mode  = 0; /* no split */
        } else {
            nacc_hdl.Broadcast.nacc_mode = 2;  /* split height */
        }
    }

    nacc_hdl.ConParams.out_act.min = BASIC_OUT_ACTIVATION_MIN;
    nacc_hdl.ConParams.out_act.max = BASIC_OUT_ACTIVATION_MAX;

    /* Convolution parameters configuration */
    nacc_hdl.ConParams.actmode.mode = ACT_MODE_NONE;
    nacc_hdl.ConParams.actmode.para = 0;
    nacc_hdl.Bias.addrL = CAL_ADDR_LO(NACC_BIAS_DATA_ADDR);
    nacc_hdl.QuantParams.mult_addrL = CAL_ADDR_LO(NACC_MULT_DATA_ADDR);
    nacc_hdl.QuantParams.shift_addrL  = CAL_ADDR_LO(NACC_SHIFT_DATA_ADDR);
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    nacc_hdl.Bias.addrH = CAL_ADDR_HI(NACC_BIAS_DATA_ADDR);
    nacc_hdl.QuantParams.mult_addrH = CAL_ADDR_HI(NACC_MULT_DATA_ADDR);
    nacc_hdl.QuantParams.shift_addrH  = CAL_ADDR_HI(NACC_SHIFT_DATA_ADDR);
#endif
    nacc_hdl.Bias.addrL = ADDR32(basic_bias);
    nacc_hdl.Bias.bias_en = NACC_REG_NACC_CTRL_BIAS_EN_ENABLE;

    nacc_hdl.QuantParams.mult_addrL = ADDR32(basic_output_mult);
    nacc_hdl.QuantParams.shift_addrL = ADDR32(basic_output_shift);
    nacc_hdl.QuantParams.quant_en = NACC_REG_NACC_CTRL_QUANT_EN_ENABLE;

    nacc_init(&nacc_hdl);

    /* Enable calculation done interrupt */
    nacc_it_config(&nacc_hdl, ENABLE, NACC_REG_NACC_INT_EN_FULL_TRANS_DONE_INTR_EN);
#ifndef CFG_SIMULATION
    hard_start = __get_rv_cycle();
#endif
    /* Update kernel & feature imgae data, and enable NACC */
    nacc_fcn_start(&nacc_hdl);

    nacc_waiting_full_trans_done();

#ifndef CFG_SIMULATION    
    hard_end = __get_rv_cycle();
    hard_time = hard_end - hard_start;
    printf("hard_time is %d\r\n",hard_time);
#endif
#ifndef CFG_SIMULATION
    printf("Conv max usage complete!\r\n");

    float total_ops = 2 * (float)BASIC_OUTPUT_H * (float)BASIC_OUTPUT_W * (float)BASIC_OUT_CH * (float)BASIC_FILTER_X * (float)BASIC_FILTER_Y * (float)BASIC_IN_CH;
    float usage = total_ops / (float)hard_time / 128 / (BASIC_BROADCAST_NUM + 1); // 1nacc offer 64x2 ops @1Ghz

    printf("nacc[%d] usage is: %.2f %%\r\n", (BASIC_BROADCAST_NUM + 1), usage * 100);
	delay_1ms(1);
#endif

    if (state0) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {}
}

#else

int main(void)
{
    printf("need large mem to run the case!\r\n");
    while (1) {}   
}

#endif