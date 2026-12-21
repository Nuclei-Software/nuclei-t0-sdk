/*!
    \file  README.TXT
    \brief description of the CAPC keystroke test
*/
    Function description:
    This test configures CAPC0 channel 4 on pin 151. The sample window is 256,
    filtering is bypassed, and the absolute thresholds are 15000, 22000, 29000,
    and 34000. All four absolute-threshold interrupts are enabled and expected
    in reverse threshold order 3, 2, 1, and 0.

    Test result:
    On hart 0, the interrupt handler accumulates the sequence value to 10 after
    the fourth expected event, but immediately resets it to 0. The main loop
    waits for a value of 10, so the current implementation cannot reach its pass
    path. Other harts report "pass" immediately.
