/*!
    \file  README.txt
    \brief description of the HID echo demo
    \version 2026-11-18, V1.0.0
*/
Function description:
    This demo shows a HID device which sends back what it receives, the data is
    transferred in polling mode.
Test steps:
    1) Build the project, and download the image to the target chip after the build
       passes.
    2) Open the serial terminal on the PC, configure the port (115200 baud, 8 data
       bits, 1 stop bit, no parity) and open it.
    3) Reset the chip, or run the program under the debugger.
    4) Wait until the USB device enumeration is done.
    5) Open the HID tool on the PC and select the enumerated HID device (identified by
       its PID/VID), type a string in the send box and click "Send", the same string
       is printed in the receive box (used to test the HID function).
Test result:
    The string sent from the PC HID tool is received by the USB device and sent back
    from the HID IN endpoint, the receive box of the PC tool shows the same string.
IO connection information:
    USB_TOP0 device port  <->  PC USB host port
    UART (115200 baud, 8 data bits, 1 stop bit, no parity)  <->  PC serial terminal
