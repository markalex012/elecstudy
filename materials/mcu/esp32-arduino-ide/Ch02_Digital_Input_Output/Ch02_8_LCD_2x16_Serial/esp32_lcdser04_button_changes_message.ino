#include <LiquidCrystal.h>
LiquidCrystal lcd(23,22,21,19,18,5);
const int buttonPin = 13;
int modeValue=0;
void setup(){ pinMode(buttonPin, INPUT_PULLUP); lcd.begin(16,2); }
void loop(){ if(digitalRead(buttonPin)==LOW){ modeValue=(modeValue+1)%3; delay(200);} lcd.clear(); if(modeValue==0) lcd.print("Hello"); if(modeValue==1) lcd.print("Ready"); if(modeValue==2) lcd.print("Go!"); delay(150); }
