/* 01: Free-running Timer0, mode1, no preload.
 * 65536 ticks * 0.25 us = 16.384 ms per overflow.
 * Toggle LED every 32 overflows: nominal 524.288 ms; period 1.048576 s.
 * Timer is never stopped/reloaded in the loop. Polling must not miss flags. */
#include "board.h"
#include "functions.h"
void main(void)
{
    U8 overflows = 0;
    board_init();
    delay_ms(100U);           /* One startup pause on Timer3; T0 still stopped. */
    TMOD = 0x01;
    TH0 = 0x00;
    TL0 = 0x00;
    TF0 = 0;
    TR0 = 1;
    while (1) {
        while (TF0 == 0) { }
        TF0 = 0;
        if (++overflows == 32) {
            overflows = 0;
            led = !led;
        }
    }
}
