/* Task 9: sample T0 low byte every 1 ms, alarm after 500 quiet samples.
 * Input 0..100 Hz CLEAN pulses on P0.0. LED1 ON means missing pulses.
 * LED2 toggles each time a changed count is observed.
 * A new observed pulse clears the alarm; at boot allow ~500 ms grace.
 * Bounded rate matters: 256 pulses between samples would alias to zero.
 * This detects missing pulses at 1 ms resolution, not exact edge timestamps. */
#include "board.h"
static U8 previous = 0;
static U16 quiet_ms = 0;
void Timer2_ISR(void) interrupt 5
{
    U8 now;
    TMR2CN &= 0x7F;
    now = TL0;
    if (now != previous) {
        previous = now; quiet_ms = 0; led2 = !led2;
    } else if (quiet_ms < 500U) ++quiet_ms;
    led = (quiet_ms >= 500U) ? 0 : 1;
}
void main(void)
{
    board_init(); counter0_route();
    TMOD = 0x05; TH0 = 0; TL0 = 0; TF0 = 0; TR0 = 1;
    timer2_start_1ms();
    while (1) { }
}
