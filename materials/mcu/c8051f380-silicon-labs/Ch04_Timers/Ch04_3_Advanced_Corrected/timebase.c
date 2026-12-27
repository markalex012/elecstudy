#include "board.h"
/* T2 16-bit autoreload: 65536-4000=0xF060. Hardware period 1 ms.
 * CKCON bits5:4=0, T2XCLK=0 -> SYSCLK/12; independent of T0/T1 SCA.
 * ISR must clear TF2H manually. All provided code stays on SFRPAGE=0. */
void timer2_start_1ms(void)
{
    TMR2CN = 0;
    CKCON &= 0xCF;
    TMR2RLH = 0xF0;
    TMR2RLL = 0x60;
    TMR2H = 0xF0;
    TMR2L = 0x60;
    ET2 = 1;
    TMR2CN = 0x04;
    EA = 1;
}
