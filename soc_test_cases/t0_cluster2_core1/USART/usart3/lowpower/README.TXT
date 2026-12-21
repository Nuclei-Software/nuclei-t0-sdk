/*!
    \file  README.TXT
    \brief description of the USART low-power wakeup test
    \version 2022-5-18, V1.0.1
*/
    Function description:
    Configure USART4 for low-power address wakeup with address 0x02. The wakeup
    interrupt releases the main loop after USART3 sends 9-bit address-mark data.

    Test result:
    The test checks the wakeup flag and the first three received 9-bit values.
    Matching values report pass; otherwise, the test reports fail.
