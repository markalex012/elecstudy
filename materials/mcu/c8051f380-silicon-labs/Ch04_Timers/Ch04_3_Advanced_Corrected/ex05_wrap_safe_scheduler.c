/* TASK 05: phase-preserving cooperative scheduler with late-release accounting.
 * T2 increments a 32-bit ms clock. Jobs: 17,113,997 ms; no blocking calls.
 * Deadline arithmetic handles 32-bit wrap if lateness stays <2^31 ms.
 * Run each due job once; count skipped releases and jump deadline in O(1).
 * U32 counters wrap modulo 2^32. Set clock_ms near wrap in debugger to test.
 * Foreground 32-bit snapshots are atomic; ISR does no task work. */
#include "board.h"
volatile U32 clock_ms=0;
volatile U32 skipped=0;
static U32 deadlines[3]={17UL,113UL,997UL};
static U16 periods[3]={17U,113U,997U};
void Timer2_ISR(void) interrupt 5 { TMR2CN &= 0x7F; ++clock_ms; }
void app_poll(void)
{
    U8 saved,i;
    U32 now,late,n;
    saved=EA; EA=0; now=clock_ms; EA=saved;
    for(i=0;i<3U;++i) {
        late=(U32)(now-deadlines[i]);
        if(late<0x80000000UL) {
            n=late/periods[i]+1UL;
            skipped+=n-1UL;
            deadlines[i]+=n*periods[i];
            if(i==0) led=!led;
            else if(i==1) led2=!led2;
            else ++P2;
        }
    }
}
void main(void)
{
    board_init(); timer2_start_1ms();
    while(1) { app_poll(); }
}
