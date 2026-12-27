#include <LiquidCrystal.h>
LiquidCrystal lcd(23, 22, 21, 19, 18, 5);
String text = "Welcome to ESP32 course ";
void setup(){ lcd.begin(16,2); }
void loop(){ for(int i=0;i<text.length()-15;i++){ lcd.setCursor(0,0); lcd.print(text.substring(i, i+16)); delay(250);} }
