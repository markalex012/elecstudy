#include "board.h"
void counter1_route(void)
{
    XBR1 = 0;
    P0SKIP = 0xFD;
    XBR1 = 0x60;             /* Only T1, on only unskipped pin P0.1. */
}
