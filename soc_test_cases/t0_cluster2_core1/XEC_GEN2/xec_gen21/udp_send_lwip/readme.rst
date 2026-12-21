.. _ctest_t0_cluster2_core1_xec_gen2_xec_gen21_udp_send_lwip:

udp_send_lwip
=============

Function description
--------------------

This demo shows how to use the baremetal lwIP port under
``../port/baremetal/arch`` with the XEC_GEN2 Ethernet MAC. The XEC_GEN21 is
configured in GMII mode at 1000M full duplex, and the PHY is accessed in
clause 22 mode. After the network interface is initialized, the demo creates a
UDP PCB, binds the local port 8089, sends a demo payload, and echoes each
received UDP datagram back to the sender. The board default IP address is
192.168.200.10 (netmask 255.255.255.0), and the demo sends its demo payload to
the host address 192.168.200.5:8089.

Host configuration
------------------

This demo needs a host PC (upper computer) for testing. Configure the host
wired NIC with a static IP in the same subnet as the board, for example:

.. code-block:: text

    IP address : 192.168.200.5
    Netmask    : 255.255.255.0

Disable the host firewall or allow UDP port 8089, and make sure no other device
on the network uses 192.168.200.5 or 192.168.200.10.

Test steps
----------

.. code-block:: text

    1) Build the project, and download the image to the target chip after the build
       passes.
    2) Connect the XEC_GEN21 Ethernet port to the host PC Ethernet port with the
       same link settings.
    3) Configure the host PC IP address to 192.168.200.5/24 and open UDP port 8089.
    4) Open the serial terminal on the PC, configure the port (115200 baud, 8 data
       bits, 1 stop bit, no parity) and open it.
    5) Reset the chip, or run the program under the debugger.
    6) Wait until the log prints "phy link ok ..." and
       "udp_demo_test:connect ok".
    7) Use a host UDP test tool bound to 192.168.200.5:8089 to send UDP data to
       192.168.200.10:8089, the received data is echoed back to the host.

Test result
-----------

The log prints "xec config start", "wait phy link ...", "phy link ok ..." and
"udp_demo_test:connect ok". The UDP data sent from the host is echoed back with
the same content.

IO connection information
-------------------------

.. code-block:: text

    XEC_GEN21 GMII/MDIO (1000M full duplex)  <->  host PC Ethernet port
    UART (115200 baud, 8 data bits, 1 stop bit, no parity)  <->  PC serial terminal
