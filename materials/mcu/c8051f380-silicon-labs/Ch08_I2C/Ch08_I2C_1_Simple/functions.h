void delay_ms(unsigned short ms);
void delay_us(unsigned short us);

void i2c_start(void);
void i2c_stop(void);
bit i2c_writebyte(U8 outchar);
U8 i2c_readbyte(bit ask_master);

#define U8   unsigned char
#define U16  unsigned int
#define U32  unsigned long
#define S8   char
#define S16  int
#define S32  long

sbit ACC_0 = ACC^0;
sbit ACC_1 = ACC^1;
sbit ACC_2 = ACC^2;
sbit ACC_3 = ACC^3;
sbit ACC_4 = ACC^4;
sbit ACC_5 = ACC^5;
sbit ACC_6 = ACC^6;
sbit ACC_7 = ACC^7;