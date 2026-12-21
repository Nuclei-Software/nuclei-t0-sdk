# SAI0 PCM Interrupt Loopback Test

## Function

This test configures SAI0 SAI2 A as master TX and SAI1 B as slave RX in PCM format. Frame synchronization is one bit long, frame definition is disabled, and the first-bit offset is enabled. Both blocks use 8-bit data and two slots per frame with 16-byte buffers. Transmit data is loaded into the FIFO before start. SAI FIFO-frequency and overrun/underrun interrupts are enabled, and the receive ISR reads data byte by byte.

## Test Result

The receive buffer is aligned from the first `0x12` value and compared with the corresponding transmit data. Matching data reports pass; otherwise, the test reports fail.
