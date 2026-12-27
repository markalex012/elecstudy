/* TASK 04: measure period and HIGH duty using sampled transitions.
 * P0.2 input, period 10..1000 ms, BOTH levels >=2 ms. 1 ms quantization.
 * Watch period_ms, high_ms, duty_permille (HIGH duty 0..1000), valid.
 * No complete cycle for 2000 ms invalidates measurement. Not hardware capture.
 * Foreground division uses an atomic coherent measurement copy. */
#include "board.h"
static U16 elapsed=0, high_ticks=0, age=0;
static U8 last=0, armed=0;
volatile U16 period_ms=0, high_ms=0, duty_permille=0;
volatile U8 valid=0;
void Timer2_ISR(void) interrupt 5
{
    U8 raw;
    TMR2CN &= 0x7F; raw=signal_in;
    if (age<2000U) ++age;
    if (armed) { ++elapsed; if(last) ++high_ticks; }
    if (raw && !last) {
        if (armed) {
            period_ms=elapsed; high_ms=high_ticks;
            valid=(elapsed>=10U && elapsed<=1000U && high_ticks>=2U && (U16)(elapsed-high_ticks)>=2U)?1:0;
        }
        elapsed=0; high_ticks=0; age=0; armed=1;
    }
    last=raw;
    if (age>=2000U) { valid=0; armed=0; }
}
void app_poll(void)
{
    U8 saved,ok;
    U16 p,h;
    saved=EA; EA=0; p=period_ms; h=high_ms; ok=valid; EA=saved;
    duty_permille=ok?(U16)((U32)h*1000UL/p):0;
    led=ok?0:1;
}
void main(void)
{
    board_init(); last=signal_in; timer2_start_1ms();
    while(1) { app_poll(); }
}
