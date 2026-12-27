#include <LiquidCrystal.h>
LiquidCrystal lcd(23,22,21,19,18,5);
void setup(){ Serial.begin(115200); lcd.begin(16,2); lcd.print("Send a char"); }
void loop(){ if(Serial.available()){ char c=Serial.read(); lcd.clear(); lcd.print("Char: "); lcd.print(c); } }
