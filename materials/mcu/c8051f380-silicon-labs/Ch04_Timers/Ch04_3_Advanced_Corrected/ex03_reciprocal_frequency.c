/* TASK 03: reciprocal frequency from INT0 falling edges, free-running T1.
 * P0.2 input, 20..500 Hz, period 2000..50000 us; T1 at 1 MHz.
 * Modular 16-bit subtraction handles a T1 wrap; periods MUST be <65536 us.
 * After 60 quiet ms invalidate and require a new first edge.
 * Divider runs in foreground, not ISR. Watch frequency_cHz and ready.
 * Software timestamp includes variable interrupt-entry latency. */
#include "board.h"
static U16 previous=0;
static U8 primed=0, quiet=0;
volatile U16 period_us=0;
volatile U8 ready=0;
volatile U32 frequency_cHz=0;
void Edge_ISR(void) interrupt 0
{
    U8 hi,lo;
    U16 now,delta;
    hi=TH1; lo=TL1;
    if (TH1!=hi) { hi=TH1; lo=TL1; }
    now=((U16)hi<<8)|lo;
    quiet=0;
    if (primed) {
        delta=(U16)(now-previous);
        period_us=delta;
        ready=(delta>=2000U && delta<=50000U)?1:0;
    }
    previous=now; primed=1;
}
void Timer2_ISR(void) interrupt 5
{
    TMR2CN &= 0x7F;
    if (quiet<60U) ++quiet;
    if (quiet>=60U) { ready=0; primed=0; }
}
void app_poll(void)
{
    U8 saved,ok;
    U16 p;
    saved=EA; EA=0; p=period_us; ok=ready; EA=saved;
    frequency_cHz=ok?(100000000UL/p):0;
    led=ok?0:1;
}
void main(void)
{
    board_init(); CKCON=0x02; TMOD=0x10; TH1=0; TL1=0; TR1=1;
    IT01CF=0x02; IT0=1; IE0=0; EX0=1;
    timer2_start_1ms();
    while(1) { app_poll(); }
}
