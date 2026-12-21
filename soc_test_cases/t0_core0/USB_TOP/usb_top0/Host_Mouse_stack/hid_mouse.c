

/* Includes ------------------------------------------------------------------ */
// #include "main.h"
#include "usbh_core.h"
#include "usbh_hub.h"
#include "usbh_hid.h"
#include "FreeRTOS.h"
#include "task.h"
extern uint16_t xuc_usbh_get_pipe_info_ep_mps(struct xuc_pipe * p);

/* Private Macros ------------------------------------------------------------ */
/* Private Variables --------------------------------------------------------- */
USB_NOCACHE_RAM_SECTION USB_MEM_ALIGNX uint8_t g_hid_buffer[1024];
struct usbh_urb g_hid_intin_urb;

/* Public Variables ---------------------------------------------------------- */
/* Private Constants --------------------------------------------------------- */
/* Private function prototypes ----------------------------------------------- */
/* Private Function ---------------------------------------------------------- */
static void usbh_hid_callback(void *arg, int nbytes)
{
    size_t i;
    struct usbh_hid *hid_class = (struct usbh_hid *)arg;
    if (nbytes > 0)
    {
        for (i = 0; i < nbytes; i++)
            printf("0x%02x ", g_hid_buffer[i]);

        printf("\r\n");
    }

    usbh_int_urb_fill(&g_hid_intin_urb, hid_class->intin, g_hid_buffer, xuc_usbh_get_pipe_info_ep_mps(hid_class->intin), 0, usbh_hid_callback, hid_class);
    usbh_submit_urb(&g_hid_intin_urb);
}

void usbh_hid_run(struct usbh_hid *hid_class)
{
    usbh_int_urb_fill(&g_hid_intin_urb, hid_class->intin, g_hid_buffer, xuc_usbh_get_pipe_info_ep_mps(hid_class->intin), 0, usbh_hid_callback, hid_class);
    usbh_submit_urb(&g_hid_intin_urb);
}

void usbh_hid_stop(struct usbh_hid *hid_class)
{

}

/* Public Function ---------------------------------------------------------- */

/*******************************************************END OF FILE*************/
