//===================DS1307.h=======================

#ifndef _1307_H
#define _1307_H
bit write_ds1307(unsigned char add,unsigned char outchar);
unsigned char readDs1307(unsigned char add);
void setupTime(U8 hour,U8 minute, U8 second);
//void printTime(U8 hour,U8 minute, U8 second);
void printfTime(U8 hour,U8 minute, U8 second);
#endif
//==================================================
