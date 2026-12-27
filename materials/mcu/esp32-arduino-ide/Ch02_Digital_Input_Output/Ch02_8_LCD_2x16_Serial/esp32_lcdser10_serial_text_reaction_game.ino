#include <LiquidCrystal.h>
LiquidCrystal lcd(23,22,21,19,18,5);
const int buttonPin=13;
bool armed=false;
unsigned long startTime=0;
void setup(){ Serial.begin(115200); pinMode(buttonPin, INPUT_PULLUP); lcd.begin(16,2); Serial.println("Send START"); }
void loop(){ if(Serial.available()){ String cmd=Serial.readStringUntil('\n'); cmd.trim(); if(cmd=="START"){ lcd.clear(); lcd.print("Wait..."); delay(random(1500,3000)); lcd.clear(); lcd.print("PRESS!"); startTime=millis(); armed=true; } }
  if(armed && digitalRead(buttonPin)==LOW){ lcd.clear(); lcd.print(millis()-startTime); lcd.print(" ms"); armed=false; delay(600); }
}
