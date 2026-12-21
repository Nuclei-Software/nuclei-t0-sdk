.. _ctest_t0_cluster1_core1_usart_usart3_smartcard_transmitter_receiver:

smartcard_transmitter_receiver
==============================

.. code-block:: text

    Function description:
    Configure USART3 and USART4 in smartcard mode. The baudrate is 115200 in
    simulation and 9600 otherwise. Both interfaces use 8 data bits, parity, and
    1.5 stop bits. Each side transmits and receives ten bytes using polling.

Test result: The test reports pass only when both received buffers match the data sent in the opposite direction; otherwise, it reports fail.
