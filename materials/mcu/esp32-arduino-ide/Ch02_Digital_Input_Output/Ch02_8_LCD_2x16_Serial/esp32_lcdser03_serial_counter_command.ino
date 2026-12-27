#include <LiquidCrystal.h>
LiquidCrystal lcd(23,22,21,19,18,5);
int value=0;
void setup(){ Serial.begin(115200); lcd.begin(16,2); Serial.println("+ to increment, - to decrement"); }
void loop(){ if(Serial.available()){ char c=Serial.read(); if(c=='+') value++; if(c=='-') value--; lcd.clear(); lcd.print("Value: "); lcd.print(value); } }
