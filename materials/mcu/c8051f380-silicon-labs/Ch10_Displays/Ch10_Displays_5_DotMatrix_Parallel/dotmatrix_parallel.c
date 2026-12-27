#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "functions.h"
#include "dotmatrix_parallel.h"

void matrix_parallel_show(U8 *rows)
{
	U8 i;
	for(i=0;i<8;i++){
		P2 = rows[i];
		P3 = ~(1<<i);
		delay_ms(2);
	}
}
