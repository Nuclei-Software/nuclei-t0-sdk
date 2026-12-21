#include "nuclei_sdk_hal.h"
#include <string.h>
#include "FreeRTOS.h" /* Must come first. */
#include "queue.h"    /* RTOS queue related API prototypes. */
#include "semphr.h"   /* Semaphore related API prototypes. */
#include "task.h"     /* RTOS task related API prototypes. */
#include "timers.h"   /* Software timer related API prototypes. */
#include "usbh_core.h"
#include "usbh_xuc.h"

static void vExampleTimerCallback(TimerHandle_t xTimer)
{
    /* The timer has expired.  Count the number of times this happens.  The
    timer that calls this function is an auto re-load timer, so it will
    execute periodically. */
    static int cnt = 0;
    printf("timers Callback %d\r\n", cnt++);
}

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

extern void USB_TOP0_IRQHandler(void);

void main(void)
{
    printf("[USB_TOP0] USB Host HID: mouse report demo\r\n");

    /* Mark the non-cacheable memory region for USB DMA buffers */
    board_init_pmp();

    /* Enable the controller clock and release reset */
    usb_top0_clk_en(ENABLE);
    usb_top0_set_rst(DISABLE);
    usb_top0_set_rst(ENABLE);

    /* Configure PHY and core clock dividers */
    usb_top0_clk_div(2);
    usb_top_clkcore_div(19);
    usb_top_clk_init();

    /* Enable interrupts and register the controller IRQ handler */
    __enable_irq();
    ECLIC_Register_IRQ(USB_TOP0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                       ECLIC_LEVEL_TRIGGER, 3, 1,
                       USB_TOP0_IRQHandler);

    /* Initialize host stack on the top controller (high-speed, external PHY) */
    usbh_initialize();
    xuc_hcd_init((XUC_TypeDef *)USB_TOP0);

    usb_cfg_t u_cfg;
    u_cfg.mode = USB_HOST_MODE;
    u_cfg.phy_type = USB_PHY_TOP;
    u_cfg.speed = USB_HS_SPEED;
    usb_init((XUC_TypeDef *)USB_TOP0, &u_cfg);

    /* Start the RTOS scheduler */
    vTaskStartScheduler();
    printf("\r rtos start fail!\r\n");

    /* Scheduler did not start: keep the task alive */
    while (1) {
        delay_1ms(1000);
    }
}
