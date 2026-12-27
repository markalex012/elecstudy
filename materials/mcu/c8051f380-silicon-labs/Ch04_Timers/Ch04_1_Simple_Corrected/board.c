#include "board.h"
void board_init(void)
{
    PCA0MD &= 0xBF;           /* Disable watchdog before other setup. */
    EA = 0;
    SFRPAGE = 0x00;
    IE = 0x00;
    EIE1 = 0x00;
    TCON = 0x00;
    TMOD = 0x00;
    TMR3CN = 0x00;
    FLSCL = 0x90;            /* Flash read timing for SYSCLK up to 48 MHz. */
    OSCICN = 0xC3;
    CLKSEL = 0x03;           /* Internal HFO directly: nominal 48 MHz. */
    CKCON = 0x00;            /* T0/T1/T3: SYSCLK/12 = 4 MHz. */
    XBR1 = 0x00;
    XBR0 = 0x00;
    XBR2 = 0x00;
    P0MDIN = 0xFF;
    P1MDIN = 0xFF;
    P2MDIN = 0xFF;
    P0 = 0xFF;               /* Release open-drain input pins. */
    P1 = 0xFF;               /* LED initially off. */
    P2 = 0xFF;
    P0MDOUT = 0x00;
    P1MDOUT = 0x01;          /* Only P1.0 push-pull. */
    P2MDOUT = 0x00;          /* Examples 06/11/12 enable P2 output. */
    P0SKIP = 0xFF;
    P1SKIP = 0xFF;
    P2SKIP = 0xFF;
    P3SKIP = 0xFF;
    XBR1 = 0x40;             /* Crossbar + weak pullups; no peripherals. */
}
