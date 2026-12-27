#include "board.h"
void counter0_route(void)
{
    XBR1 = 0;
    P0SKIP = 0xFE;
    XBR1 = 0x50;             /* Only T0, on only unskipped pin P0.0. */
}
