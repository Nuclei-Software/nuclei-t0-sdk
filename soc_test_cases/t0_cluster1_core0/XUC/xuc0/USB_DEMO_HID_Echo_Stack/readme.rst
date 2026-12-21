.. _ctest_t0_cluster1_core0_xuc_xuc0_usb_demo_hid_echo_stack:

USB_DEMO_HID_Echo_Stack
=======================

Function description
--------------------

This demo shows a HID device which sends back what it receives, the data is transferred in polling mode. The demo uses the XUC0 controller with the inner USB 1.1 PHY in full speed mode (phy_type = USB_PHY_INNER, speed = USB_FS_SPEED).

Test steps
----------

.. code-block:: text

    1) Build the project, and download the image to the target chip after the build
       passes.
    2) Open the serial terminal on the PC, configure the port (115200 baud, 8 data
       bits, 1 stop bit, no parity) and open it.
    3) Reset the chip, or run the program under the debugger.
    4) Wait until the USB device enumeration is done.
    5) Open the HID tool on the PC and select the enumerated HID device (identified by
       its PID/VID), type a string in the send box and click "Send", the same string
       is printed in the receive box (used to test the HID function).

Test result
-----------

The string sent from the PC HID tool is received by the USB device and sent back from the HID IN endpoint, the receive box of the PC tool shows the same string.

IO connection information
-------------------------

.. code-block:: text

    XUC0 device port (inner USB1.1 PHY, full speed)  <->  PC USB host port
    UART (115200 baud, 8 data bits, 1 stop bit, no parity)  <->  PC serial terminal
