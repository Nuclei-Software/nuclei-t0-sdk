#include "t0_sdk_hal.h"

#include "diskio.h"
#include "ff.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sdmmc.h"

/* ---------------------------------------------------- Variable ---------------------------------------------------- */

#define FATFS_WR_SIZE                      1024*8

extern SDMMC_HandleTypeDef g_sd_handle; /* SDCard handle */
char g_hs_sdio_sd_file_name[] = "hello.txt";
uint8_t g_hs_sdio_write_cnt =0;
uint8_t g_hs_sdio_write_buffer[] = "01 write buff to sd\r\n";

void iomux_config(void)
{

    iomux_ls_iof_oval_cfg(IOMUX_BASE, HS_SDIO0_SDCLK_IOF_OVAL, HS_SDIO0_SDCLK_PAD_SEL, HS_SDIO0_SDCLK_HS_SEL, 0, 0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE, HS_SDIO0_SDCMD_IOF_IVAL, HS_SDIO0_SDCMD_PAD_SEL, HS_SDIO0_SDCMD_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, HS_SDIO0_SDCMD_IOF_OVAL, HS_SDIO0_SDCMD_PAD_SEL, HS_SDIO0_SDCMD_HS_SEL, 0, 0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA0_IOF_IVAL,
                          HS_SDIO0_SDDATA0_PAD_SEL,
                          HS_SDIO0_SDDATA0_HS_SEL,
                          0,
                          0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA0_IOF_OVAL,
                          HS_SDIO0_SDDATA0_PAD_SEL,
                          HS_SDIO0_SDDATA0_HS_SEL,
                          0,
                          0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA1_IOF_IVAL,
                          HS_SDIO0_SDDATA1_PAD_SEL,
                          HS_SDIO0_SDDATA1_HS_SEL,
                          0,
                          0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA1_IOF_OVAL,
                          HS_SDIO0_SDDATA1_PAD_SEL,
                          HS_SDIO0_SDDATA1_HS_SEL,
                          0,
                          0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA2_IOF_IVAL,
                          HS_SDIO0_SDDATA2_PAD_SEL,
                          HS_SDIO0_SDDATA2_HS_SEL,
                          0,
                          0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA2_IOF_OVAL,
                          HS_SDIO0_SDDATA2_PAD_SEL,
                          HS_SDIO0_SDDATA2_HS_SEL,
                          0,
                          0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA3_IOF_IVAL,
                          HS_SDIO0_SDDATA3_PAD_SEL,
                          HS_SDIO0_SDDATA3_HS_SEL,
                          0,
                          0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA3_IOF_OVAL,
                          HS_SDIO0_SDDATA3_PAD_SEL,
                          HS_SDIO0_SDDATA3_HS_SEL,
                          0,
                          0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA4_IOF_IVAL,
                          HS_SDIO0_SDDATA4_PAD_SEL,
                          HS_SDIO0_SDDATA4_HS_SEL,
                          0,
                          0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA4_IOF_OVAL,
                          HS_SDIO0_SDDATA4_PAD_SEL,
                          HS_SDIO0_SDDATA4_HS_SEL,
                          0,
                          0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA5_IOF_IVAL,
                          HS_SDIO0_SDDATA5_PAD_SEL,
                          HS_SDIO0_SDDATA5_HS_SEL,
                          0,
                          0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA5_IOF_OVAL,
                          HS_SDIO0_SDDATA5_PAD_SEL,
                          HS_SDIO0_SDDATA5_HS_SEL,
                          0,
                          0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA6_IOF_IVAL,
                          HS_SDIO0_SDDATA6_PAD_SEL,
                          HS_SDIO0_SDDATA6_HS_SEL,
                          0,
                          0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA6_IOF_OVAL,
                          HS_SDIO0_SDDATA6_PAD_SEL,
                          HS_SDIO0_SDDATA6_HS_SEL,
                          0,
                          0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA7_IOF_IVAL,
                          HS_SDIO0_SDDATA7_PAD_SEL,
                          HS_SDIO0_SDDATA7_HS_SEL,
                          0,
                          0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA7_IOF_OVAL,
                          HS_SDIO0_SDDATA7_PAD_SEL,
                          HS_SDIO0_SDDATA7_HS_SEL,
                          0,
                          0);
}

void sdio_config(void)
{
    sdio_struct_init(&g_sd_handle.Sdio_init);
    g_sd_handle.Instance = ((SDIO_TypeDef *) HS_SDIO0_BASE);
    g_sd_handle.Sdio_init.ClkDiv = 0x64;
    g_sd_handle.Sdio_init.AutoStop = DISABLE;

    g_sd_handle.Sdio_init.ClkStop = DISABLE;
    g_sd_handle.Sdio_init.HighWidthMode = ENABLE;
    g_sd_handle.Sdio_init.DataCrcChk = ENABLE;

    sdio_dma_interrupt_en(g_sd_handle.Instance, SDIO_RX_FTRANS_IRQ_EN, ENABLE);
    sdio_dma_interrupt_en(g_sd_handle.Instance, SDIO_TX_FTRANS_IRQ_EN, ENABLE);

    g_sd_handle.Sdio_cfg.BusMode = SDIO_SDR_MODE;
    g_sd_handle.Sdio_cfg.BusWidth = SDIO_8LINE;
    g_sd_handle.Sdio_cfg.DeviceMode = SDIO_DMA_MODE;
    g_sd_handle.Sdio_cfg.CardType = SDIO_MULTIMEDIA_CARD;
}

__attribute__((aligned(4))) uint8_t buffer_all[FATFS_WR_SIZE];
void copyfile(uint8_t *srcfilename, uint8_t *destfilename)
{

    UINT br, bw;
    uint32_t f_res;
    FIL file_src;
    FIL file_dest;

    f_res = f_open(&file_src, srcfilename,
                   FA_OPEN_EXISTING | FA_READ | FA_OPEN_ALWAYS);
    if (f_res == FR_OK) {
        f_res = f_open(&file_dest, destfilename,
                       FA_CREATE_ALWAYS | FA_WRITE | FA_READ | FA_OPEN_ALWAYS);
        if (f_res != FR_OK) {
            return;
        }
    }
    printf("start copy file.... \r\n");
    while (f_res == 0) {
        f_res = f_read(&file_src, buffer_all, FATFS_WR_SIZE, &br);
        printf("f_res = %d,br= %d   ", f_res, br);
        if (f_res || br == 0)
            break;
        f_res = f_write(&file_dest, buffer_all, br, &bw);
        printf("f_res = %d,br= %d,bw=%d \r\n", f_res, br, bw);
        if (f_res || bw < br)
            break;
    }
    f_close(&file_src);
    f_close(&file_dest);
    printf("\r\ncopyfile finish\r\n");
}

int main(void)
{
    #ifdef MISC_HAS_SDIO0_HAS_CLK
    hs_sdio0_clk_en(ENABLE);

    #endif
    #ifdef MISC_HAS_SDIO0_RST
    hs_sdio0_set_rst(DISABLE);
    hs_sdio0_set_rst(ENABLE);

    #endif

    iomux_config();
    sdio_config();

    FIL file;
    FATFS fatfs;
    static FRESULT res;
    UINT Bw;

    BYTE work[FF_MAX_SS];               /* Working buffer */

    /* filesystem parameter: format = FAT32, other use default val */
    MKFS_PARM fs_parm = {
    /* filesystem parameter: format = FAT32, other use default val */
        .fmt = FS_FAT32, .n_fat = 0, .au_size = 0, .align = 0, .n_root = 0,
    };

    res = f_mount(&fatfs, "0:", 1);

    if (res == FR_NO_FILESYSTEM) {
        printf("flahs has no file system, start make filesystem...\n");
        res = f_mkfs((const TCHAR *)"0:", &fs_parm, work, sizeof(work));
        if (res != FR_OK) {
            printf("f_mkfs fail : %d!\r\n", res);
            goto fail;
        } else {
            printf("f_mkfs successful!\n");
            res = f_mount(&fatfs, "0:", 1);
        }
    }
    else if (res == FR_OK) {
        printf("mount success! \r\n");
    }
    else{
        printf("mount fail! \r\n");
        goto fail;
    }

    f_setlabel((const TCHAR *)"0:Nuclei");

    res = f_open(&file, g_hs_sdio_sd_file_name, FA_OPEN_ALWAYS | FA_WRITE);
    if ((res & FR_DENIED) == FR_DENIED) {
        printf("Card storage is full, write failed!\r\n");
    }

    f_lseek(&file, f_size(&file));
    if (res == FR_OK) {
        printf("Open successfully/Create file successfully!\r\n");
        res = f_write(&file, g_hs_sdio_write_buffer, sizeof(g_hs_sdio_write_buffer), &Bw);
        if (res == FR_OK) {
            printf("file was written successfully! \r\n");
        }
        else {
            printf("file was written fail! \r\n");
            goto fail;
        }
    }
    else {
        printf("fail to open the file!\r\n");
        goto fail;
    }

    f_close(&file);

    copyfile("0:/hello.txt", "0:/hello_cp.txt");

success:
    simulation_pass();
    while (1) {}

fail:
    simulation_fail();
    while (1) {}
}
