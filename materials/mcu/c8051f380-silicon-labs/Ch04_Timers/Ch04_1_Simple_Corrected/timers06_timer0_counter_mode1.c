/* 06: Timer0, mode1 EXTERNAL COUNTER.
 * Connect clean digital pulses to P0.0 and share GND.
 * Explicit routing: only T0 enabled; only P0.0 is NOT skipped.
 * Counts falling edges. Mechanical buttons need hardware debouncing.
 * P2 presents RAW low byte: wraps at 256 edges (LED polarity is board-specific).
 * P1.0 toggles after each full 65536-edge overflow.
 * TF0 must be serviced before the next 65536-edge overflow. */
#include "board.h"
void main(void)
{
    board_init();
    P2 = 0x00;
    P2MDOUT = 0xFF;
    XBR1 = 0x00;
    P0SKIP = 0xFE;
    XBR1 = 0x50;
    TMOD = 0x05;
    TH0 = 0x00;
    TL0 = 0x00;
    TF0 = 0;
    TR0 = 1;
    while (1) {
        P2 = TL0;
        if (TF0) {
            TF0 = 0;
            led = !led;
        }
    }
}
