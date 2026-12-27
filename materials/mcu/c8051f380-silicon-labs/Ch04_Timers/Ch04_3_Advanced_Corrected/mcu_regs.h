/* Project-local subset, NOT the full Silicon Labs device header.
 * Keil C51 syntax. Addresses: C8051F38x datasheet Rev.1.5, Table 15.2.
 * Do not include REG51.H or a second device SFR header with this file.
 * TMR3 registers require SFRPAGE=0; other registers below are on all pages.
 */
#ifndef MCU_REGS_H
#define MCU_REGS_H
typedef unsigned char U8;
typedef unsigned short U16;
sfr P0 = 0x80;
sfr TCON = 0x88;
sfr TMOD = 0x89;
sfr TL0 = 0x8A;
sfr TL1 = 0x8B;
sfr TH0 = 0x8C;
sfr TH1 = 0x8D;
sfr CKCON = 0x8E;
sfr P1 = 0x90;
sfr TMR3CN = 0x91;
sfr TMR3RLL = 0x92;
sfr TMR3RLH = 0x93;
sfr TMR3L = 0x94;
sfr TMR3H = 0x95;
sfr P2 = 0xA0;
sfr P0MDOUT = 0xA4;
sfr P1MDOUT = 0xA5;
sfr P2MDOUT = 0xA6;
sfr IE = 0xA8;
sfr CLKSEL = 0xA9;
sfr OSCICN = 0xB2;
sfr FLSCL = 0xB6;
sfr SFRPAGE = 0xBF;
sfr P0SKIP = 0xD4;
sfr P1SKIP = 0xD5;
sfr P2SKIP = 0xD6;
sfr PCA0MD = 0xD9;
sfr P3SKIP = 0xDF;
sfr XBR0 = 0xE1;
sfr XBR1 = 0xE2;
sfr XBR2 = 0xE3;
sfr EIE1 = 0xE6;
sfr P0MDIN = 0xF1;
sfr P1MDIN = 0xF2;
sfr P2MDIN = 0xF3;
sbit TR0 = 0x8C;
sbit TF0 = 0x8D;
sbit TR1 = 0x8E;
sbit TF1 = 0x8F;
sbit ET0 = 0xA9;
sbit ET1 = 0xAB;
sbit EA = 0xAF;
sfr TMR2CN = 0xC8;
sfr TMR2RLL = 0xCA;
sfr TMR2RLH = 0xCB;
sfr TMR2L = 0xCC;
sfr TMR2H = 0xCD;
sbit ET2 = 0xAD;
typedef unsigned long U32;
sfr IT01CF = 0xE4;
sbit IT0 = 0x88;
sbit IE0 = 0x89;
sbit EX0 = 0xA8;
#endif
