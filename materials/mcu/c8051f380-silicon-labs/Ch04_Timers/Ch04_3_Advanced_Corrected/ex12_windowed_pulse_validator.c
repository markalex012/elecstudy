/* TASK 12: time-window protocol validator, not just an edge counter.
 * P0.2 receives rising edges: acquire first, then require 4 intervals 90..110 ms.
 * Acquisition timeout >110 ms resets progress; current next edge starts anew.
 * After 4 valid intervals, LED1 ON (locked). Any bad/late interval unlocks.
 * Track good_frames, errors (saturating 16-bit), progress and locked.
 * P2=progress 0..4; LED2 toggles per accepted group of four intervals.
 * 1 ms sampling; both levels >=2 ms. No debounce on signal input. */
#include "board.h"
static U16 age=0;
static U8 last=0,primed=0;
volatile U8 progress=0,locked=0;
volatile U16 good_frames=0,errors=0;
void Timer2_ISR(void) interrupt 5
{
    U8 raw;
    TMR2CN &= 0x7F; raw=signal_in;
    if(age<111U) ++age;
    if(primed&&age>110U) {
        primed=0; progress=0; locked=0;
        if(errors<65535U) ++errors;
    }
    if(raw&&!last) {
        if(primed) {
            if(age>=90U&&age<=110U) {
                if(progress==4U) progress=0;
                if(++progress==4U) {
                    locked=1; if(good_frames<65535U) ++good_frames; led2=!led2;
                }
            } else { progress=0; locked=0; if(errors<65535U) ++errors; }
        }
        primed=1; age=0;
    }
    last=raw; led=locked?0:1; P2=progress;
}
void main(void)
{
    board_init(); last=signal_in; timer2_start_1ms(); while(1) { }
}
