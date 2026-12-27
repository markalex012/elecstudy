/* 05: Timer0, mode1, interrupt 1.
 * 4000 ticks = 1 ms counting time. Each interrupt adds entry/reload overhead.
 * Toggle after 500 interrupts: slightly MORE than 500 ms; period >1 s.
 * Timer is stopped during reload to avoid a running two-byte update.
 * This is an interrupt demonstration, NOT an exact millisecond clock. */
#include "board.h"
static U16 ticks = 0;          /* Used only by this ISR. */
void Timer0_ISR(void) interrupt 1
{
    TR0 = 0;
    TH0 = 0xF0;
    TL0 = 0x60;
    TF0 = 0;
    TR0 = 1;
    if (++ticks >= 500U) {
        ticks = 0;
        led = !led;
    }
}
void main(void)
{
    board_init();
    TMOD = 0x01;
    TH0 = 0xF0;
    TL0 = 0x60;
    TF0 = 0;
    ET0 = 1;
    EA = 1;
    TR0 = 1;
    while (1) { }
}
