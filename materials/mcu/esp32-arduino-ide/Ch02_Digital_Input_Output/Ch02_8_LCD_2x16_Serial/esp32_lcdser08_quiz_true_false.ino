#include <LiquidCrystal.h>
LiquidCrystal lcd(23,22,21,19,18,5);
const int trueButton=13, falseButton=14;
void setup(){ pinMode(trueButton, INPUT_PULLUP); pinMode(falseButton, INPUT_PULLUP); lcd.begin(16,2); lcd.print("ESP32 has WiFi?"); }
void loop(){ if(digitalRead(trueButton)==LOW){ lcd.clear(); lcd.print("Correct!"); delay(500);} if(digitalRead(falseButton)==LOW){ lcd.clear(); lcd.print("Try again"); delay(500);} }
