/* TASK 06: sampled quadrature decoder with illegal-transition diagnostics.
 * A=P0.2, B=P0.3, clean Gray sequence; no button debounce.
 * Positive: 00->01->11->10->00; each valid transition is one count (x4).
 * Limit: <=100 transitions/s, each state held >=2 ms. Not an encoder capture unit.
 * position is modulo-2^32 unsigned; reverse from zero reads 0xFFFFFFFF.
 * Two-bit jumps increment invalid_transitions and resynchronize without counting.
 * P2 is position low byte; LED1 toggles on illegal transitions. */
#include "board.h"
static U8 previous=0;
volatile U32 position=0;
volatile U16 invalid_transitions=0;
void Timer2_ISR(void) interrupt 5
{
    U8 now,key;
    TMR2CN &= 0x7F;
    now=(signal_in?2U:0U)|(channel_b?1U:0U);
    key=(previous<<2)|now;
    if(key==1U||key==7U||key==14U||key==8U) ++position;
    else if(key==2U||key==11U||key==13U||key==4U) --position;
    else if(now!=previous) { ++invalid_transitions; led=!led; }
    previous=now; P2=(U8)position;
}
void main(void)
{
    board_init(); previous=(signal_in?2U:0U)|(channel_b?1U:0U);
    timer2_start_1ms(); while(1) { }
}
