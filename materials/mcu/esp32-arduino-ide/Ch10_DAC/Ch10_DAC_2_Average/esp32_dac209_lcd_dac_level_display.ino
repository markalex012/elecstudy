#include <LiquidCrystal.h>
LiquidCrystal lcd(23,22,21,19,18,5);
int value=0;
void setup(){ lcd.begin(16,2); }
void loop(){ dacWrite(25,value); lcd.setCursor(0,0); lcd.print("DAC: "); lcd.print(value); lcd.print("   "); value=(value+16)%256; delay(250); }
