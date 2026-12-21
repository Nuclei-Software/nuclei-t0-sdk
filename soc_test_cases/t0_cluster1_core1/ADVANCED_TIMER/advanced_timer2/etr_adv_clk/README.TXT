/*!
    \file  readme.txt
    \brief description of the advanced timer ctest

    \version 2019-6-5, V1.0.0
*/
    Function description:
    This demo selects ETRF as the ADVANCED_TIMER2 trigger source and uses
    external-clock slave mode. The external signal on ADV_ETR drives the timer
    counter.

    Channels 1 and 2 generate PWM1 outputs with a period of 16000 timer counts.
    Their compare values are 4000 and 8000 timer counts, producing duty cycles
    of approximately 25% and 50%, respectively.
