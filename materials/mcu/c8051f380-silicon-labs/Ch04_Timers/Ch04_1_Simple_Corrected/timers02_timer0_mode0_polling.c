/* 02: Timer0, mode0, polling.
 * Clock = 48 MHz / 12 = 4 MHz; tick = 0.25 us.
 * Stop/reload/loop overhead adds time; this is not a precision timebase. */
#include "board.h"
void main(void)
{
    U16 i;
    board_init();
    TMOD = 0x00;
    while (1) {
        for (i = 0; i < 100U; ++i) {
            TR0 = 0;
            TH0 = 0x3;
            TL0 = 0x00;
            TF0 = 0;
            TR0 = 1;
            while (TF0 == 0) { }
            TR0 = 0;
        }
        led = !led;
    }
}
