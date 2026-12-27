/* 12: Timer0 and Timer1, mode1, independent polling.
 * T0: 4000 ticks = 1 ms; toggle LED after 250 events (~250 ms).
 * T1: 40000 ticks = 10 ms; P2 presents low byte of software event count.
 * T1 P2 output wraps after 256 events (~2.56 s).
 * Stop/reload overhead and polling latency ADD time to both intervals.
 * This example illustrates two timers, not synchronization/precision timing. */
#include "board.h"
void main(void)
{
    U16 count0 = 0;
    U8 count1 = 0;
    board_init();
    P2 = 0x00;
    P2MDOUT = 0xFF;
    TMOD = 0x11;
    TH0 = 0xF0;
    TL0 = 0x60;
    TH1 = 0x63;
    TL1 = 0xC0;
    TF0 = 0;
    TF1 = 0;
    TR0 = 1;
    TR1 = 1;
    while (1) {
        if (TF0) {
            TR0 = 0;
            TH0 = 0xF0;
            TL0 = 0x60;
            TF0 = 0;
            TR0 = 1;
            if (++count0 >= 250U) {
                count0 = 0;
                led = !led;
            }
        }
        if (TF1) {
            TR1 = 0;
            TH1 = 0x63;
            TL1 = 0xC0;
            TF1 = 0;
            TR1 = 1;
            ++count1;
            P2 = count1;
        }
    }
}
