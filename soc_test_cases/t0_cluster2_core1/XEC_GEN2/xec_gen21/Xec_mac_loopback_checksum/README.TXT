/*!
    \file  README.TXT
    \brief description of the XEC Send and receive in mac loopback mode
    \version 2022-09-29, V1.0.0
*/

Function description:
    This demo shows the function of checking the received packet whether has right checksum including IPv4 TCP, IPv4 UDP & IPv4 ICMP, and 
the function of hard insert right checksum to send packet automatically.
Test result:
    At the end of the transfer, the above two function is valid, print pass, if not print fail.