/* 09: Timer1, mode2, 8-bit automatic reload, polling.
 * 256-0x38 = 200 ticks; 200 * 0.25 us = 50 us.
 * 2000 overflows per toggle -> ~100 ms; LED period ~200 ms.
 * The foreground MUST service TF1 within 50 us. Flags do not queue events.
 * No delay functions or slow I/O may be added inside the polling loop. */
#include "board.h"
void main(void)
{
    U16 i;
    board_init();
    TMOD = 0x20;
    TH1 = 0x38;
    TL1 = 0x38;
    TF1 = 0;
    TR1 = 1;
    while (1) {
        for (i = 0; i < 2000U; ++i) {
            while (TF1 == 0) { }
            TF1 = 0;
        }
        led = !led;
    }
}
