#include <stdio.h>
#include "t0_sdk_hal.h"

/* Offset of the cluster1 boot address register from BROM_BASE in Boot ROM (low 32 bits) */
#define CLUSTER1_BOOT_ADDR_REG_OFS   0x110UL
/* Offset of the cluster2 boot address register from BROM_BASE in Boot ROM (low 32 bits) */
#define CLUSTER2_BOOT_ADDR_REG_OFS   0x120UL
/* Upper 4 bits of the cluster boot address (36-bit physical address) */
#define CLUSTER_BOOT_ADDR_HI         0xFU
/* cluster1 entry address, matching the start address 0xfb8040000 in the t0_cluster1_* flash2/flashxip2 linker scripts */
#define CLUSTER1_BOOT_ADDR           0x0B8040000UL
/* cluster2 entry address, matching the start address 0xfb8080000 in the t0_cluster2_* flash2/flashxip2 linker scripts */
#define CLUSTER2_BOOT_ADDR           0x0B8080000UL
/* Default configuration value of THP_PG_AVDD in EFUSE PG_TIM_CFG3 */
#define EFUSE_THP_PG_AVDD_DEFAULT    0xFU

/* LPDDR4 initialization, implemented in lpddr4_init.c */
extern void lpddr4_init(void);

/**
 * @brief  Set the boot entry address of the specified cluster
 * @param  reg_ofs    Offset of the boot address register in Boot ROM
 * @param  entry_addr Lower 32 bits of the boot entry address
 * @note   Write the lower 32 bits of the entry address first, then the upper 4 bits at offset +4.
 */
static void boot_set_cluster_addr(uintptr_t reg_ofs, uint32_t entry_addr)
{
    REG32(BROM_BASE + reg_ofs) = entry_addr;
    REG32(BROM_BASE + reg_ofs + sizeof(uint32_t)) = CLUSTER_BOOT_ADDR_HI;
}

/**
 * @brief  Board-level peripheral clock, reset, iomux and DDR initialization
 * @note   Configures SDIO0, LPDDR4, XUC0 and USB_TOP in order; board-level iomux is set up as well.
 */
static void boot_board_init(void)
{
    /* Enable the SDIO0 clock and issue one reset */
    sdio0_clk_en(ENABLE);
    sdio0_set_rst(DISABLE);
    sdio0_set_rst(ENABLE);

    /* Initialize LPDDR4 */
    lpddr4_init();

    /* Enable the XUC0 clock, reset it and configure the XUC clock */
    xuc0_clk_en(ENABLE);
    xuc0_set_rst(DISABLE);
    xuc0_set_rst(ENABLE);
    xuc_clk_phy_div(7);
    xuc_clk_init();

    /* Configure SDIO0 and XUC0 pin multiplexing */
    board_sdio0_init();
    board_xuc0_init();

    /* Enable the USB_TOP clock, reset it and configure the clock dividers */
    usb_top0_clk_en(ENABLE);
    usb_top0_set_rst(DISABLE);
    usb_top0_set_rst(ENABLE);
    usb_top0_clk_div(3);
    usb_top_clkcore_div(19);
}

int main(void)
{
    /* Board-level clock, reset, iomux and DDR initialization */
    boot_board_init();

    /* Write the cluster1/cluster2 boot entry addresses */
    boot_set_cluster_addr(CLUSTER1_BOOT_ADDR_REG_OFS, CLUSTER1_BOOT_ADDR);
    boot_set_cluster_addr(CLUSTER2_BOOT_ADDR_REG_OFS, CLUSTER2_BOOT_ADDR);
    printf("cluster1 boot addr is 0x%x%08x\r\n", (uint32_t)CLUSTER_BOOT_ADDR_HI, (uint32_t)CLUSTER1_BOOT_ADDR);
    printf("cluster2 boot addr is 0x%x%08x\r\n", (uint32_t)CLUSTER_BOOT_ADDR_HI, (uint32_t)CLUSTER2_BOOT_ADDR);

    /* Release cluster2 reset and clear its core stop-on-reset state so cluster2 can boot */
    soc_rcc_core2_rst_n(DISABLE);
    soc_rcc_core2_rst_n(ENABLE);
    soc_clk_cluster2_core0_stop_on_reset(DISABLE);
    soc_clk_cluster2_core1_stop_on_reset(DISABLE);

    soc_rcc_core1_rst_n(DISABLE);
    soc_rcc_core1_rst_n(ENABLE);
    soc_clk_cluster1_core0_stop_on_reset(DISABLE);
    soc_clk_cluster1_core1_stop_on_reset(DISABLE);

    return 0;
}
