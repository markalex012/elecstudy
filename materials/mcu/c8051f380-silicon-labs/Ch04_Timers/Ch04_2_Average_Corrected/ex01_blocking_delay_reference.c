/* Reference A: use Timer3 helper delays. T0/T1 are not involved.
 * Task: blink LED with 100 ms per state, then explain why period is 200 ms.
 * A 100 ms helper delay is approximate and includes software overhead. */
#include "board.h"
#include "functions.h"
void main(void)
{
    board_init();
    while (1) {
        led = !led;
        delay_ms(100U);
    }
}
