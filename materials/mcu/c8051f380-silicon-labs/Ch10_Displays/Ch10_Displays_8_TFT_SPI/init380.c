/////////////////////////////////////
//  Generated Initialization File  //
/////////////////////////////////////

#include "init380.h"

// Peripheral specific initialization functions,
// Called from the Init_Device() function
void PCA_Init()
{
    PCA0MD    &= ~0x40;
    PCA0MD    = 0x00;
}

void Timer_Init()
{
    TMR2CN    = 0x04;
    TMR2RLL   = 0x60;
    TMR2RLH   = 0xF0;
    TMR2L     = 0x60;
    TMR2H     = 0xF0;
}

void Timer4_Init()
{
    SFRPAGE   = CONFIG_PAGE;
    TMR4CN    = 0x04;
    TMR4RLL   = 0x60;
    TMR4RLH   = 0xF0;
    TMR4L     = 0x60;
    TMR4H     = 0xF0;
    SFRPAGE   = LEGACY_PAGE;
}

void Port_IO_Init()
{
	P3MDOUT   = 0x9B;
	XBR1      = 0x40;
}

void Oscillator_Init()
{
	FLSCL     = 0x90;
	CLKSEL    = 0x03;
	OSCICN    = 0xC3;
}

void Interrupts_Init()
{
//	EIE2      = 0x10;
//	IE        = 0x80;
    IE        = 0xA0;
}

// Initialization function for device,
// Call Init_Device() from your main program
void Init_Device(void)
{
	PCA_Init();
	Timer_Init();
	Port_IO_Init();
	Oscillator_Init();
	Interrupts_Init();
}
