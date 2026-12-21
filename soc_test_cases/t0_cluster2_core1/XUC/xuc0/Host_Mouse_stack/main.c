#include "nuclei_sdk_hal.h"
#include <string.h>
#include "FreeRTOS.h" /* Must come first. */
#include "queue.h"    /* RTOS queue related API prototypes. */
#include "semphr.h"   /* Semaphore related API prototypes. */
#include "task.h"     /* RTOS task related API prototypes. */
#include "timers.h"   /* Software timer related API prototypes. */
#include "usbh_core.h"
#include "usbh_xuc.h"

/**
 * @brief Print a periodic message from the auto-reload timer callback.
 */
static void vExampleTimerCallback(TimerHandle_t xTimer)
{
    /* The timer has expired.  Count the number of times this happens.  The
    timer that calls this function is an auto re-load timer, so it will
    execute periodically. */
    static int cnt = 0;
    printf("timers Callback %d\r\n", cnt++);
}

/**
 * @brief FreeRTOS idle hook; no work is performed here.
 */
void vApplicationIdleHook(void)
{
    /* The idle task hook is enabled by setting configUSE_IDLE_HOOK to 1 in
    FreeRTOSConfig.h.

    This function is called on each cycle of the idle task.  In this case it
    does nothing useful, other than report the amount of FreeRTOS heap that
    remains unallocated. */
    /* By now, the kernel has allocated everything it is going to, so
    if there is a lot of heap remaining unallocated then
    the value of configTOTAL_HEAP_SIZE in FreeRTOSConfig.h can be
    reduced accordingly. */
}


/**
 * @brief FreeRTOS tick hook; no work is performed here.
 */
void vApplicationTickHook(void)
{

    /* The RTOS tick hook function is enabled by setting configUSE_TICK_HOOK to
    1 in FreeRTOSConfig.h.

    "Give" the semaphore on every 500th tick interrupt. */

    /* If xHigherPriorityTaskWoken is pdTRUE then a context switch should
    normally be performed before leaving the interrupt (because during the
    execution of the interrupt a task of equal or higher priority than the
    running task was unblocked).  The syntax required to context switch from
    an interrupt is port dependent, so check the documentation of the port you
    are using.

    In this case, the function is running in the context of the tick interrupt,
    which will automatically check for the higher priority task to run anyway,
    so no further action is required. */
}
/*-----------------------------------------------------------*/

/**
 * @brief Report a FreeRTOS heap allocation failure and halt.
 */
void vApplicationMallocFailedHook(void)
{
    /* The malloc failed hook is enabled by setting
    configUSE_MALLOC_FAILED_HOOK to 1 in FreeRTOSConfig.h.

    Called if a call to pvPortMalloc() fails because there is insufficient
    free memory available in the FreeRTOS heap.  pvPortMalloc() is called
    internally by FreeRTOS API functions that create tasks, queues, software
    timers, and semaphores.  The size of the FreeRTOS heap is set by the
    configTOTAL_HEAP_SIZE configuration constant in FreeRTOSConfig.h. */
    printf("malloc failed\n");
    while (1);
}
/**
 * @brief Report a FreeRTOS task stack overflow and halt.
 */
void vApplicationStackOverflowHook(TaskHandle_t xTask, char* pcTaskName)
{
    /* Run time stack overflow checking is performed if
    configconfigCHECK_FOR_STACK_OVERFLOW is defined to 1 or 2.  This hook
    function is called if a stack overflow is detected.  pxCurrentTCB can be
    inspected in the debugger if the task name passed into this function is
    corrupt. */
    printf("Stack Overflow\n");
    while (1);
}
#define XUC_COM_CFG_BASE  XUC0_BASE

uint8_t SetupGetDevDescr[8] = { 0x80, 0x06, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00 };

extern void XUC0_IRQHandler(void);

/**
 * @brief Route the XUC0 pins used by the USB host demo.
 */
void iomux_config(void)
{
    iomux_ls_iof_oval_cfg(IOMUX_BASE, PAD111, PAD111, 2, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, PAD111, PAD111, 2, 0, 0);

    iomux_ls_iof_oval_cfg(IOMUX_BASE, PAD112, PAD112, 2, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, PAD112, PAD112, 2, 0, 0);

    iomux_ls_iof_oval_cfg(IOMUX_BASE, PAD113, PAD113, 2, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, PAD113, PAD113, 2, 0, 0);

    iomux_ls_iof_oval_cfg(IOMUX_BASE, PAD114, PAD114, 2, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, PAD114, PAD114, 2, 0, 0);

    iomux_ls_iof_oval_cfg(IOMUX_BASE, PAD115, PAD115, 2, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, PAD115, PAD115, 2, 0, 0);

    iomux_ls_iof_oval_cfg(IOMUX_BASE, PAD116, PAD116, 2, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, PAD116, PAD116, 2, 0, 0);

    iomux_ls_iof_oval_cfg(IOMUX_BASE, PAD117, PAD117, 2, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, PAD117, PAD117, 2, 0, 0);

    iomux_ls_iof_oval_cfg(IOMUX_BASE, PAD118, PAD118, 2, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, PAD118, PAD118, 2, 0, 0);

    iomux_ls_iof_oval_cfg(IOMUX_BASE, XUC0_XRSTN_PAD_IOF_OVAL, 120, 2, 0, 0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE, PAD106, PAD106, 2, 0, 0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE, PAD108, PAD108, 2, 0, 0);

    iomux_ls_iof_oval_cfg(IOMUX_BASE, PAD107, PAD107, 2, 0, 0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE, PAD110, PAD110, 2, 0, 0);
}

/**
 * @brief Run the XUC0 USB host HID mouse demo.
 */
void main(void)
{
    printf("[XUC0] USB Host HID: mouse report demo\r\n");

    /* Mark the non-cacheable memory region for USB DMA buffers */
    board_init_pmp();

    /* Enable the controller clock and release reset */
    xuc0_clk_en(ENABLE);
    xuc0_set_rst(DISABLE);
    xuc0_set_rst(ENABLE);

    /* Configure the controller PHY and clocks, then route its pins */
    xuc_clk_phy_div(7);
    xuc_clk_init();
    iomux_config();

    /* Enable interrupts and register the controller IRQ handler */
    __enable_irq();
    ECLIC_Register_IRQ(XUC0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                       ECLIC_LEVEL_TRIGGER, 3, 1,
                       XUC0_IRQHandler);

    /* Initialize host stack on the built-in PHY (full speed) */
    usbh_initialize();
    xuc_hcd_init(XUC0);

    usb_cfg_t u_cfg;
    u_cfg.mode = USB_HOST_MODE;
    u_cfg.phy_type = USB_PHY_INNER;
    u_cfg.speed = USB_FS_SPEED;
    usb_init(XUC0, &u_cfg);

    /* Start the RTOS scheduler */
    vTaskStartScheduler();
    printf("\rrtos start fail!\r\n");

    /* Scheduler did not start: keep the task alive */
    while (1) {
        delay_1ms(1000);
    }
}
