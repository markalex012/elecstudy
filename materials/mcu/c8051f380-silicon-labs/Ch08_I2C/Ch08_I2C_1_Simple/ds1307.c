#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "stdio.h"  //replace according to the type of the screen
#include "functions.h"  //header for all basic and future functions
//************* DS1307 ***********
U8 bcdToDec(U8 val){
	val=val/16*10 + val%16; 
	return (val);
}

U8 decToBcd(U8 val){
	val= val/10*16 + val%10 ;
	return  val;
}

bit writeDs1307(unsigned char add,unsigned char outchar){
	bit ask=1;
	i2c_start();
	if(!i2c_writebyte(0xD0)) { // 11010000
		ask=i2c_writebyte(add);//address
		ask=i2c_writebyte(decToBcd(outchar));
	}
	i2c_stop();
	return ask; //if ask=0 data ok
}

unsigned char readDs1307(unsigned char add){
 unsigned char inchar = 0;
 i2c_start();
 if(!i2c_writebyte(0xD0)){
	i2c_writebyte(add);
	i2c_stop();
		i2c_start();
		i2c_writebyte(0xD1); // 11010001
		inchar=i2c_readbyte(1); //1- read byte and finish
	}
	i2c_stop();
	return bcdToDec(inchar);	
}

void setupTime(U8 hour,U8 minute, U8 second){
	writeDs1307(2, hour); //hour
	writeDs1307(1, minute);//minute
	writeDs1307(0, second);//sec
}

/*void printTime(U8 hour,U8 minute, U8 second){
LCD_printNumI(hour/10); 
LCD_printNumI(hour%10);
	LCD_print(":");
LCD_printNumI(minute/10);
LCD_printNumI(minute%10);
	LCD_print(":");
LCD_printNumI(second/10);
LCD_printNumI(second%10);
}*/

void printfTime(U8 hour,U8 minute, U8 second){
 printf("%d%d:",(int)hour/10  ,(int)hour%10);
 printf("%d%d:",(int)minute/10,(int)minute%10);
 printf("%d%d ",(int)second/10,(int)second%10);
}

//==================================================