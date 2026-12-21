/**
 * @file main.c
 * @brief USART lin send receive test.
 */

#include <stdio.h>
#include "t0_sdk_hal.h"
#define USART_ARR_SIZE                     8

uint8_t g_usart_receive_pid = 0;

uint8_t g_usart_frame_receive_over_flag = 0;
uint8_t g_usart_data_receive_flag = 0;
uint8_t g_usart_receive_checksum = 0;
uint8_t g_usart_lin_receive_data[8] = {0};
uint8_t g_usart_data_process = 0;
uint8_t g_usart_dtr_process = 0;
uint8_t g_usart_test_data[8] = {0x01, 0x02, 0x03, 0x04, 0x11, 0x12, 0x13, 0x14};
/**
 * @brief Compare two buffers element by element.
 *
 * @param src Source buffer containing at least length elements.
 * @param dst Comparison buffer containing at least length elements.
 * @param length Number of buffer elements to compare; zero compares no elements.
 *
 * @return SUCCESS if all compared elements match; ERROR on the first mismatch.
 */
ErrStatus usart_memory_compare(uint8_t *src, uint8_t *dst, uint16_t length)
{
    while (length--) {
        if (*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

/**
 * @brief Send the LIN break field through USART3.
 */
void usart_lin_send_break(void)
{
    usart_send_break(USART3);
}

/**
 * @brief Send the LIN synchronization byte through USART3.
 */
void usart_lin_send_sync_segment(void)
{
    usart_send_data(USART3, 0x55);
    while (usart_get_flag(USART3, USART_STATUS_TX_EOT) == SET) {
    }
}

/**
 * @brief Calculate the LIN protected identifier.
 *
 * @param id LIN identifier used by the test (six-bit identifier, 0 to 63).
 *
 * @return Protected LIN identifier including parity bits.
 */
uint8_t usart_lin_check_pid(uint8_t id)
{
    uint8_t returnpid = 0;
    uint8_t t0 = 0;
    uint8_t p1 = 0;

    t0 = (((id) ^ (id >> 1) ^ (id >> 2) ^ (id >> 4)) & 0x01) << 6;
    p1 = ((~((id >> 1) ^ (id >> 3) ^ (id >> 4) ^ (id >> 5))) & 0x01) << 7;

    returnpid = id | t0 | p1;

    return returnpid;
}

/**
 * @brief Send the LIN break, synchronization and protected identifier fields.
 *
 * @param id LIN identifier used by the test (six-bit identifier, 0 to 63).
 */
void usart_lin_send_head(uint8_t id)
{
    usart_lin_send_break();
    usart_lin_send_sync_segment();
    usart_send_data(USART3, usart_lin_check_pid(id));
    while (usart_get_flag(USART3, USART_STATUS_TX_EOT) == SET) {
    }
}

/**
 * @brief Calculate the LIN checksum for an eight-byte payload.
 *
 * @param id LIN identifier used by the test (six-bit identifier, 0 to 63).
 * @param data Payload buffer containing eight bytes.
 *
 * @return Calculated eight-bit LIN checksum.
 */
uint8_t usart_lin_checksum(uint8_t id, uint8_t data[])
{
    uint8_t t = 0;
    uint16_t sum = 0;

    sum = data[0];
    if (id == 0x3c) {
        for (t = 1; t < 8; t++) {
            sum += data[t];
            if (sum & 0xff00) {
                sum &= 0x00ff;
                sum += 1;
            }
        }
        sum = ~sum;

        return (uint8_t)sum;
    }

    for (t = 1; t < 8; t++) {
        sum += data[t];
        if (sum & 0xff00) {
            sum &= 0x00ff;
            sum += 1;
        }
    }
    sum += usart_lin_check_pid(id);

    if (sum & 0xff00) {
        sum &= 0x00ff;
        sum += 1;
    }
    sum = ~sum;
    return (uint8_t)sum;
}

/**
 * @brief Send eight LIN payload bytes through USART3.
 *
 * @param data Payload buffer containing eight bytes.
 */
void usart_lin_send_data(uint8_t data[])
{
    uint8_t t = 0;
    for (t = 0; t < 8; t++) {
        usart_send_data(USART3, data[t]);
        while (usart_get_flag(USART3, USART_STATUS_TX_EOT) == SET) {
        }
    }
}

/**
 * @brief Send the LIN payload and checksum through USART3.
 *
 * @param id LIN identifier used by the test (six-bit identifier, 0 to 63).
 * @param data Payload buffer containing eight bytes.
 */
void usart_lin_send_answer(uint8_t id, uint8_t data[])
{
    usart_lin_send_data(data);
    usart_send_data(USART3, usart_lin_checksum(id, data));
    while (usart_get_flag(USART3, USART_STATUS_TX_EOT) == SET) {
    }
}

/**
 * @brief Validate the received LIN frame and report the test result.
 */
void usart_lin_data_process(void)
{
    uint8_t receive_id = 0;
    uint8_t pid_checksum = 0;
    uint8_t sum_check = 0;
    uint8_t state0 = 0;
    if (g_usart_data_receive_flag == 1) {
        receive_id = g_usart_receive_pid & 0x3f;
        pid_checksum = usart_lin_check_pid(receive_id);
        if (pid_checksum != g_usart_receive_pid) {

        } else {
        }
        if (g_usart_frame_receive_over_flag == 1) {
            sum_check = usart_lin_checksum(receive_id, g_usart_lin_receive_data);
            if (g_usart_receive_checksum != sum_check) {
                simulation_fail();
                while (1) {
                }
                return;
            } else {
                state0 = usart_memory_compare((uint8_t *)g_usart_test_data, (uint8_t *)g_usart_lin_receive_data,
                                              USART_ARR_SIZE);
                if (state0) {
                    simulation_pass();
                    while (1) {
                    }
                } else {
                    simulation_fail();
                    while (1) {
                    }
                }
            }

            g_usart_frame_receive_over_flag = 0;
            g_usart_data_receive_flag = 0;
        }
    }
}

/**
 * @brief Handle the USART4 interrupt for the test.
 */
void usart4_irq_handler(void)
{
    uint8_t receive_data = 0;
    uint8_t receive_id = 0;
    uint8_t testdata[8] = {0x01, 0x02, 0x03, 0x04, 0x11, 0x22, 0x33, 0x44};
    if (usart_get_flag(USART4, USART_STATUS_RXIP) == SET) {
        receive_data = usart_receive_data(USART4);
        if (g_usart_data_process == 0) {
            if (receive_data != 0x55) {
                return;
            }
            if (receive_data == 0x55) {

                g_usart_data_process = 1;
                return;
            }
        } else if (g_usart_data_process == 1) {
            g_usart_receive_pid = receive_data;
            receive_id = g_usart_receive_pid & 0x3f;
            if (receive_id == 0x33) {
                usart_lin_send_data(testdata);
                usart_send_data(USART4, usart_lin_checksum(receive_id, testdata));
                while (usart_get_flag(USART4, USART_STATUS_TX_EOT) == SET) {
                }

                g_usart_data_process = 0;
                return;
            }
            g_usart_data_receive_flag = 1;
            g_usart_data_process = 2;
            return;
        } else if (g_usart_data_process == 2) {
            if (g_usart_dtr_process < 8) {
                g_usart_lin_receive_data[g_usart_dtr_process] = receive_data;
                g_usart_dtr_process++;
                if (g_usart_dtr_process == 8) {
                    g_usart_dtr_process = 0;
                    g_usart_data_process = 3;
                    return;
                }
            }

        } else if (g_usart_data_process == 3) {
            g_usart_receive_checksum = receive_data;
            g_usart_frame_receive_over_flag = 1;
            g_usart_data_process = 0;
        }
    }
}

/**
 * @brief Run the lin send receive test.
 */
void main(void)
{
#if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
#endif
#ifdef MISC_HAS_USART3_HAS_CLK
    usart3_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_USART3_RST
    usart3_set_rst(DISABLE);
    usart3_set_rst(ENABLE);
#endif

#ifdef MISC_HAS_USART4_HAS_CLK
    usart4_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_USART4_RST
    usart4_set_rst(DISABLE);
    usart4_set_rst(ENABLE);
#endif

    __enable_irq();
    ECLIC_Register_IRQ(USART4_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 2, usart4_irq_handler);
    board_usart3_usart4_init();

    USART_InitTypeDef usart_init_t = {0};
    usart_struct_init(&usart_init_t);
    /* USART_InitStruct members default value */
    usart_init_t.USART_BaudRate = 115200;
    usart_init_t.USART_WordLength = USART_SETUP_BIT_LENGTH_8;
    usart_init_t.USART_StopBits = USART_SETUP_CFG_STOP_BIT_2BIT;
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_ENABLE;
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_ENABLE;
    usart_init_t.USART_Parity = USART_SETUP_PARITY_EN_DISABLE;
    usart_init_t.USART_HardwareFlowControl = USART_SETUP_RTSE_DISABLE | USART_SETUP_CTSE_DISABLE;
    usart_init_t.USART_RX_IDLE_Timeout = 0xFF;
    usart_init_t.USART_RX_WM_Timeout = 0xFF;
    usart_init_t.USART_TX_Data_Size = USART_TX_DATASIZE_NUM_BYTE;
    usart_init_t.USART_RX_Data_Size = USART_RX_DATASIZE_NUM_BYTE;
    /* usart_struct_init(&usart_init_t) */
    usart_init(USART3, &usart_init_t);
    usart_init(USART4, &usart_init_t);

    usart_lin_break_detect_length_config(USART4, USART_ADVANCED_SETUP_LIN_LBDL_11);
    usart_lin_en(USART3, ENABLE);
    usart_lin_en(USART4, ENABLE);

    usart_it_config(USART4, USART_INT_EN_RXIE, ENABLE);

    /***************master*********************/
    usart_lin_send_head(22);
    usart_lin_send_answer(22, g_usart_test_data);

    while (g_usart_frame_receive_over_flag == 0) {
    }
    usart_lin_data_process();

    while (1) {
    }
}
