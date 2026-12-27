/* TASK 07: atomic trigger handoff to a nonblocking timed pulse sequencer.
 * B1 debounced press triggers: ON10,OFF20,ON30,OFF40,ON50,OFF60 ms.
 * Requests while busy are rejected/counted, not queued. LED2 ON while busy.
 * Active-low LED1 output; exact phase durations in 1 ms ticks.
 * Sequence tables are const; ISR has bounded work and no delay functions. */
#include "board.h"
#include "debounce.h"
static const U16 durations[6]={10U,20U,30U,40U,50U,60U};
static U16 remaining=0;
static U8 step=0,stable=1,deb_age=0;
volatile U8 busy=0;
volatile U16 rejected=0;
void Timer2_ISR(void) interrupt 5
{
    U8 raw,press;
    TMR2CN &= 0x7F;
    raw=button1; DEBOUNCE(raw,stable,deb_age,press);
    if(busy && --remaining==0) {
        if(++step==6U) { busy=0; led=1; }
        else { remaining=durations[step]; led=(step&1U)?1:0; }
    }
    if(press) {
        if(busy) ++rejected;
        else { busy=1; step=0; remaining=durations[0]; led=0; }
    }
    led2=busy?0:1;
}
void main(void)
{
    board_init(); timer2_start_1ms(); while(1) { }
}
