#include "functions.h"
/* T3MH=T3ML=0, T3XCLK=0: 16-bit Timer3 uses SYSCLK/12 = 4 MHz.
 * Preserve other timers' clock selection, SFR page and ET3 enable.
 * These helpers deliberately own/reconfigure Timer3; not reentrant. */
static void timer3_wait_ticks(U16 ticks)
{
    U16 reload;
    reload = (U16)(0UL - (unsigned long)ticks);
    TMR3CN = 0x00;
    TMR3RLH = (U8)(reload >> 8);
    TMR3RLL = (U8)reload;
    TMR3H = (U8)(reload >> 8);
    TMR3L = (U8)reload;
    TMR3CN = 0x04;
    while ((TMR3CN & 0x80) == 0) { }
    TMR3CN = 0x00;
}
void delay_us(U16 us)
{
    U8 saved_page;
    U8 saved_et3;
    U8 saved_t3clk;
    U16 chunk;
    if (us == 0) return;
    saved_page = SFRPAGE;
    SFRPAGE = 0x00;
    saved_et3 = EIE1 & 0x80;
    EIE1 &= 0x7F;             /* ET3 off while polling TF3H. */
    saved_t3clk = CKCON & 0xC0;
    CKCON &= 0x3F;
    while (us != 0) {
        chunk = (us > 16000U) ? 16000U : us;
        timer3_wait_ticks((U16)(chunk * 4U));
        us -= chunk;
    }
    CKCON = (CKCON & 0x3F) | saved_t3clk;
    EIE1 = (EIE1 & 0x7F) | saved_et3;
    SFRPAGE = saved_page;
}
void delay_ms(U16 ms)
{
    while (ms != 0) {
        delay_us(1000U);
        --ms;
    }
}
