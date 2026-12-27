/* 11: Timer1, mode1 EXTERNAL COUNTER.
 * Connect clean digital pulses to P0.1 and share GND.
 * Explicit routing: only T1 enabled; only P0.1 is NOT skipped.
 * Counts falling edges. Mechanical buttons need hardware debouncing.
 * P2 presents RAW low byte: wraps at 256 edges (LED polarity is board-specific).
 * P1.0 toggles after each full 65536-edge overflow.
 * TF1 must be serviced before the next 65536-edge overflow. */
#include "board.h"
void main(void)
{
    board_init();
    P2 = 0x00;
    P2MDOUT = 0xFF;
    XBR1 = 0x00;
    P0SKIP = 0xFD;
    XBR1 = 0x60;
    TMOD = 0x50;
    TH1 = 0x00;
    TL1 = 0x00;
    TF1 = 0;
    TR1 = 1;
    while (1) {
        P2 = TL1;
        if (TF1) {
            TF1 = 0;
            led = !led;
        }
    }
}
