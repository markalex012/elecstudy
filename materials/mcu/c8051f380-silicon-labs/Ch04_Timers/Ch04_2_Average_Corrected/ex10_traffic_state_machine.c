/* Task 8: timed finite-state machine on P2.0/1/2 (active HIGH).
 * Sequence: RED 3 s -> RED+AMBER 1 s -> GREEN 4 s -> AMBER 1 s.
 * All other P2 bits LOW. Repeats every 9 seconds. No blocking delay.
 * External LED anodes via resistors to P2 pins, cathodes to GND. */
#include "board.h"
volatile U8 state = 0;
static U16 state_ms = 0;
void Timer2_ISR(void) interrupt 5
{
    U16 duration;
    TMR2CN &= 0x7F;
    if (state == 0) duration = 3000U;
    else if (state == 2) duration = 4000U;
    else duration = 1000U;
    if (++state_ms >= duration) {
        state_ms = 0;
        state = (state + 1U) & 3U;
        if (state == 0) P2 = 0x01;
        else if (state == 1) P2 = 0x03;
        else if (state == 2) P2 = 0x04;
        else P2 = 0x02;
    }
}
void main(void)
{
    board_init(); P2 = 0x01; timer2_start_1ms();
    while (1) { }
}
