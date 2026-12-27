/* TASK 10: adaptive missing-pulse watchdog with integer IIR period filter.
 * P0.2 rising edges, periods 20..500 ms; both levels >=2 ms.
 * Filter: estimate += (measured-estimate)/4, signed arithmetic in U16 range.
 * Alarm after 3*estimate ms without an edge. Initial estimate=100 ms.
 * On an out-of-range edge, discard the interval and retain estimate.
 * After alarm, first edge re-primes; it must not update filter from stale age.
 * Watch estimate_ms, alarm. LED1 ON when alarm asserted. */
#include "board.h"
volatile U16 estimate_ms=100U;
volatile U8 alarm=0;
static U16 age=0;
static U8 last=0,primed=0;
void Timer2_ISR(void) interrupt 5
{
    U8 raw;
    TMR2CN &= 0x7F; raw=signal_in;
    if(age<2000U) ++age;
    if(raw&&!last) {
        if(primed&&age>=20U&&age<=500U) {
            if(age>=estimate_ms) estimate_ms+=(age-estimate_ms)/4U;
            else estimate_ms-=(estimate_ms-age)/4U;
        }
        age=0; primed=1; alarm=0;
    }
    last=raw;
    if(age>=3U*estimate_ms) { alarm=1; primed=0; }
    led=alarm?0:1;
}
void main(void)
{
    board_init(); last=signal_in; timer2_start_1ms(); while(1) { }
}
