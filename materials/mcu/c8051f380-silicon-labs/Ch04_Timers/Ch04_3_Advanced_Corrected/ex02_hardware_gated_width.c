/* TASK 02: hardware-GATE pulse width measurement on P0.2 / INT0.
 * GATE0=1, IN0PL=1: count while input HIGH, 1 MHz T0 clock.
 * 2..60 ms HIGH pulses, LOW gaps >=2 ms. Resolution 1 us, not accuracy.
 * Timer2 only detects completed pulses; hardware gates the counting itself.
 * First require LOW before arming; a HIGH at boot is ignored until LOW.
 * Watch width_us and valid. Too long HIGH -> invalid; rearm after LOW. */
#include "board.h"
volatile U16 width_us=0;
volatile U8 valid=0;
static U8 phase=0; /* 0=wait LOW, 1=armed, 2=seen HIGH, 3=bad HIGH */
void Timer2_ISR(void) interrupt 5
{
    TMR2CN &= 0x7F;
    if (phase==0 || phase==3) {
        if (!signal_in) { TH0=0; TL0=0; TF0=0; TR0=1; phase=1; }
    } else if (phase==1) {
        if (signal_in) { valid=0; phase=2; }
    } else {
        if (TF0) { TR0=0; valid=0; phase=3; }
        else if (!signal_in) {
            TR0=0; width_us=((U16)TH0<<8)|TL0;
            valid=(width_us>=2000U && width_us<=60000U)?1:0;
            P2=(U8)(width_us/1000U); phase=0;
        }
    }
    led=valid?0:1;
}
void main(void)
{
    board_init(); CKCON=0x02; /* SCA=SYSCLK/48: T0/T1=1 MHz; T2 unaffected. */
    IT01CF=0x0A; TMOD=0x09; /* INT0=P0.2, active HIGH; GATE0 mode1. */
    timer2_start_1ms();
    while(1) { }
}
