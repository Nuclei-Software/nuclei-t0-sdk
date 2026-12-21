.. _ctest_t0_cluster2_core0_xuc_xuc0_usb_demo_mcs_ram:

USB_DEMO_MCS_ram
================

Function description
--------------------

This demo shows a MSC (mass storage) device. The disk is emulated in RAM (64 blocks x 512 bytes, FAT12 file system, volume label "NUCLEI MSC"), the root directory contains one file README.TXT, its content is "This is CherryUSB's MassStorage Class demo.". No real storage device is used, so the data written by the PC is kept in RAM only. The demo uses the XUC0 controller with the inner USB 1.1 PHY in full speed mode (phy_type = USB_PHY_INNER, speed = USB_FS_SPEED).

Test steps
----------

.. code-block:: text

    1) Build the project, and download the image to the target chip after the build
       passes.
    2) Open the serial terminal on the PC, configure the port (115200 baud, 8 data
       bits, 1 stop bit, no parity) and open it.
    3) Reset the chip, or run the program under the debugger.
    4) Wait until the USB device enumeration is done.
    5) After the enumeration succeeds, the device is ready to be accessed.
    6) A U disk can be recognized on the PC, open the U disk, there is a txt file in
       it, the file can be opened and modified.

Test result
-----------

A removable disk is shown on the PC, the README.TXT file in the root directory can be opened, its content is "This is CherryUSB's MassStorage Class demo.", the file can be modified. The modification is kept in the RAM disk and is lost after the chip is reset.

IO connection information
-------------------------

.. code-block:: text

    XUC0 device port (inner USB1.1 PHY, full speed)  <->  PC USB host port
    UART (115200 baud, 8 data bits, 1 stop bit, no parity)  <->  PC serial terminal
