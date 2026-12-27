#include <LiquidCrystal.h>
LiquidCrystal lcd(23,22,21,19,18,5);
String word="";
void setup(){ Serial.begin(115200); lcd.begin(16,2); }
void loop(){ while(Serial.available()){ char c=Serial.read(); if(c=='\n'){ lcd.clear(); lcd.print(word.substring(0,16)); word=""; } else if(c!='\r'){ word += c; } } }
