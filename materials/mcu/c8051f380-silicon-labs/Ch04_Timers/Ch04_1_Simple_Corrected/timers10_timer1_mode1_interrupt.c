/* 10: Timer1, mode1, interrupt 3.
 * 4000 ticks = 1 ms counting time. Each interrupt adds entry/reload overhead.
 * Toggle after 500 interrupts: slightly MORE than 500 ms; period >1 s.
 * Timer is stopped during reload to avoid a running two-byte update.
 * This is an interrupt demonstration, NOT an exact millisecond clock. */
#include "board.h"
static U16 ticks = 0;          /* Used only by this ISR. */
void Timer1_ISR(void) interrupt 3
{
    TR1 = 0;
    TH1 = 0xF0;
    TL1 = 0x60;
    TF1 = 0;
    TR1 = 1;
    if (++ticks >= 500U) {
        ticks = 0;
        led = !led;
    }
}
void main(void)
{
    board_init();
    TMOD = 0x10;
    TH1 = 0xF0;
    TL1 = 0x60;
    TF1 = 0;
    ET1 = 1;
    EA = 1;
    TR1 = 1;
    while (1) { }
}
