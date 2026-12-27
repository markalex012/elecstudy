/* 03: Timer0, mode1, polling.
 * Clock = 48 MHz / 12 = 4 MHz; tick = 0.25 us.
 * Mode1 initial = 0xF060 = 61536; 65536-61536 = 4000 ticks.
 * Each overflow: 1 ms. LED toggles every ~250 ms, period ~500 ms.
 * Stop/reload/loop overhead adds time; this is not a precision timebase. */
#include "board.h"
void main(void)
{
    U16 i;
    board_init();
    TMOD = 0x01;
    while (1) {
        for (i = 0; i < 250U; ++i) {
            TR0 = 0;
            TH0 = 0xF0;
            TL0 = 0x60;
            TF0 = 0;
            TR0 = 1;
            while (TF0 == 0) { }
            TR0 = 0;
        }
        led = !led;
    }
}
