#include <LiquidCrystal.h>
LiquidCrystal lcd(23,22,21,19,18,5);
void setup(){ Serial.begin(115200); lcd.begin(16,2); Serial.println("Send 1,2,3"); }
void loop(){ if(Serial.available()){ char c=Serial.read(); lcd.clear(); if(c=='1') lcd.print("Robot wakes"); if(c=='2') lcd.print("Door opens"); if(c=='3') lcd.print("Mission goes"); } }
