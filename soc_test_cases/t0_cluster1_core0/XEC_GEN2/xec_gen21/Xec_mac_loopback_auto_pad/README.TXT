/*!
    \file  README.TXT
    \brief description of the XEC Send and receive in mac loopback mode
    \version 2022-09-29, V1.0.0
*/

Function description:
    This demo shows the function of automatically pad 0 for less than 64 byte packet to send if enable CRCE bit in MAC_CTRL_REG.
Test result:
    At the end of the transfer, if the received packet size is 64 byte, print pass ,if not print fail.