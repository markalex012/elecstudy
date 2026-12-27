#include "compiler_defs.h"
#include "C8051F380_defs.h"

//P2MDOUT=b1111 0000

sbit Ain0=P2^4;
sbit Ain1=P2^5;
sbit Bin0=P2^6;
sbit Bin1=P2^7;
void stop()
{
Ain0=0;
Ain1=0;
Bin0=0;
Bin1=0;
}

void forw()
{
Ain0=0;
Ain1=1;
Bin0=0;
Bin1=1;
}

void back()
{
Ain0=1;
Ain1=0;
Bin0=1;
Bin1=0;
}

void left()
{
Ain0=0;
Ain1=1;
Bin0=1;
Bin1=0;
}

void right()
{
Ain0=1;
Ain1=0;
Bin0=0;
Bin1=1;
}

void leftf()
{
Ain0=0;
Ain1=1;
Bin0=0;
Bin1=0;
}

void rightf()
{
Ain0=1;
Ain1=0;
Bin0=0;
Bin1=0;
}

void leftb()
{
Ain0=0;
Ain1=0;
Bin0=1;
Bin1=0;
}

void rightb()
{
Ain0=0;
Ain1=0;
Bin0=0;
Bin1=1;
}