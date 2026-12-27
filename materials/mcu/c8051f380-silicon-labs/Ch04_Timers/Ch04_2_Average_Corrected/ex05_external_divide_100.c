/* Task 3: T0 mode2 counter. Toggle LED each 100 FALLING edges.
 * TH0=TL0=256-100=156=0x9C. Output square-wave frequency = input/200.
 * Test: 1 kHz input -> 100 ms per toggle, 5 Hz full output waveform.
 * Educational operating range: 1..1000 Hz clean input, not a raw button.
 * At least one ISR service is required per 100 input pulses. */
#include "board.h"
void Timer0_ISR(void) interrupt 1
{
    led = !led;              /* TF0 cleared automatically on ISR entry. */
}
void main(void)
{
    board_init(); counter0_route();
    TMOD = 0x06;
    TH0 = 0x9C; TL0 = 0x9C;
    TF0 = 0; ET0 = 1; EA = 1; TR0 = 1;
    while (1) { }
}
