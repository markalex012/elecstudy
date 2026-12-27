#include <LiquidCrystal.h>
LiquidCrystal lcd(23,22,21,19,18,5);
const int upButton=13, downButton=14;
int item=0;
const char* menu[]={"LED","Motor","Servo"};
void setup(){ pinMode(upButton, INPUT_PULLUP); pinMode(downButton, INPUT_PULLUP); lcd.begin(16,2); }
void loop(){ if(digitalRead(upButton)==LOW){ item=(item+1)%3; delay(200);} if(digitalRead(downButton)==LOW){ item=(item+2)%3; delay(200);} lcd.clear(); lcd.print("Menu: "); lcd.print(menu[item]); delay(150); }
