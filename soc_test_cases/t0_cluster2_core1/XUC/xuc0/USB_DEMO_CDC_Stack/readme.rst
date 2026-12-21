.. _ctest_t0_cluster2_core1_xuc_xuc0_usb_demo_cdc_stack:

USB_DEMO_CDC_Stack
==================

Function description
--------------------

This demo shows a CDC ACM device working as a CDC to UART bridge, the data is transferred in polling mode. The demo uses the XUC0 controller with the inner USB 1.1 PHY in full speed mode (phy_type = USB_PHY_INNER, speed = USB_FS_SPEED).

Test steps
----------

.. code-block:: text

    1) Build the project, and download the image to the target chip after the build
       passes.
    2) Open the serial terminal on the PC, configure the port (115200 baud, 8 data
       bits, 1 stop bit, no parity) and open it.
    3) Reset the chip, or run the program under the debugger.
    4) Wait until the USB device enumeration is done.
    5) Open a second serial terminal window, and open the enumerated CDC device.
    6) Send data from the second serial tool, the same data is received in the first
       serial tool window. Send data from the UART of the first serial tool, the same
       data is received in the second serial tool window.

Test result
-----------

The data sent from the CDC device is forwarded to the UART, and the data sent from the UART is forwarded to the CDC device, the received data is the same as the data that was sent.

IO connection information
-------------------------

.. code-block:: text

    XUC0 device port (inner USB1.1 PHY, full speed)  <->  PC USB host port
    UART (115200 baud, 8 data bits, 1 stop bit, no parity)  <->  PC serial terminal
