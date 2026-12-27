/* TASK 01: extend a 16-bit T0 external counter to 32 bits.
 * T0=P0.0, clean input <=20 kHz. Timer0 ISR counts full overflows.
 * Timer2 takes a coherent snapshot every 100 ms, including a pending TF0.
 * Same default interrupt priority: these ISRs must NOT preempt each other.
 * Stop during snapshot creates short blind time. This is a deliberate tradeoff.
 * Watch total_pulses (wraps at 2^32), P2 is the low byte. */
#include "board.h"
static U16 upper = 0, sample_ms = 0;
volatile U32 total_pulses = 0;
void Timer0_ISR(void) interrupt 1 { ++upper; }
void Timer2_ISR(void) interrupt 5
{
    U16 low;
    TMR2CN &= 0x7F;
    if (++sample_ms == 100U) {
        sample_ms = 0; TR0 = 0;
        if (TF0) { TF0 = 0; ++upper; }
        low = ((U16)TH0 << 8) | TL0;
        total_pulses = ((U32)upper << 16) | low;
        TR0 = 1;
        P2 = (U8)total_pulses;
    }
}
void main(void)
{
    board_init(); counter0_route(); TMOD=0x05;
    TH0=0; TL0=0; TF0=0; ET0=1; TR0=1;
    timer2_start_1ms();
    while(1) { }
}
