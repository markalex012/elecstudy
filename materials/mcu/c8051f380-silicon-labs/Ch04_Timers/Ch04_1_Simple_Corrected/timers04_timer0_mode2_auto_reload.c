/* 04: Timer0, mode2, 8-bit automatic reload, polling.
 * 256-0x38 = 200 ticks; 200 * 0.25 us = 50 us.
 * 2000 overflows per toggle -> ~100 ms; LED period ~200 ms.
 * The foreground MUST service TF0 within 50 us. Flags do not queue events.
 * No delay functions or slow I/O may be added inside the polling loop. */
#include "board.h"
void main(void)
{
    U16 i;
    board_init();
    TMOD = 0x02;
    TH0 = 0x38;
    TL0 = 0x38;
    TF0 = 0;
    TR0 = 1;
    while (1) {
        for (i = 0; i < 2000U; ++i) {
            while (TF0 == 0) { }
            TF0 = 0;
        }
        led = !led;
    }
}
