/* 07: Timer1, mode0, polling.
 * Clock = 48 MHz / 12 = 4 MHz; tick = 0.25 us.
 * Mode0 initial = TH*32 + (TL & 31) = 4192; 8192-4192 = 4000 ticks.
 * Each overflow: 1 ms. LED toggles every ~100 ms, period ~200 ms.
 * Stop/reload/loop overhead adds time; this is not a precision timebase. */
#include "board.h"
void main(void)
{
    U16 i;
    board_init();
    TMOD = 0x00;
    while (1) {
        for (i = 0; i < 100U; ++i) {
            TR1 = 0;
            TH1 = 0x83;
            TL1 = 0x00;
            TF1 = 0;
            TR1 = 1;
            while (TF1 == 0) { }
            TR1 = 0;
        }
        led = !led;
    }
}
