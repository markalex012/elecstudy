#include "board.h"
void board_init(void)
{
    PCA0MD &= 0xBF;
    EA = 0;
    SFRPAGE = 0;
    IE = 0;
    EIE1 = 0;
    TCON = 0;
    TMOD = 0;
    TMR2CN = 0;
    TMR3CN = 0;
    FLSCL = 0x90;
    OSCICN = 0xC3;
    CLKSEL = 0x03;
    CKCON = 0;
    XBR1 = 0;
    XBR0 = 0;
    XBR2 = 0;
    P0MDIN = 0xFF;
    P1MDIN = 0xFF;
    P2MDIN = 0xFF;
    P0 = 0xFF;
    P1 = 0xFF;
    P2 = 0;
    P0MDOUT = 0x60;
    P1MDOUT = 0;
    P2MDOUT = 0xFF;
    P0SKIP = 0xFF;
    P1SKIP = 0xFF;
    P2SKIP = 0xFF;
    P3SKIP = 0xFF;
    XBR1 = 0x40;
}
