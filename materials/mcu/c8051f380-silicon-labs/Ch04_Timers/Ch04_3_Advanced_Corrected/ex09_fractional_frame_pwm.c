/* TASK 09: 12.5% average LED ON-duty using 1 ms slots and 20 ms frames.
 * Exact 2.5 slots/frame impossible. Error diffusion alternates 2 and 3 slots.
 * 50 Hz frame rate, 25 Hz two-frame superperiod; average ON time 12.5%.
 * Frame duty jitter is intentional, not a higher within-frame resolution.
 * Compare LED ON-time and electrical HIGH-duty (complements). */
#include "board.h"
static U8 phase=0,on_slots=2,error=50;
volatile U32 frames=0;
void Timer2_ISR(void) interrupt 5
{
    TMR2CN &= 0x7F;
    if(++phase==20U) {
        phase=0; ++frames;
        error+=50U;
        on_slots=2;
        if(error>=100U) { error-=100U; ++on_slots; }
    }
    led=(phase<on_slots)?0:1;
}
void main(void)
{
    board_init(); led=0; timer2_start_1ms(); while(1) { }
}
