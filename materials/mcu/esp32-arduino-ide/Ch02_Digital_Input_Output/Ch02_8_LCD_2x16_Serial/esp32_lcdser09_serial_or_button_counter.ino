#include <LiquidCrystal.h>
LiquidCrystal lcd(23,22,21,19,18,5);
const int buttonPin=13;
int value=0;
void setup(){ Serial.begin(115200); pinMode(buttonPin, INPUT_PULLUP); lcd.begin(16,2); }
void loop(){ if(digitalRead(buttonPin)==LOW){ value++; delay(200);} if(Serial.available() && Serial.read()=='+') value++; lcd.setCursor(0,0); lcd.print("Count:      "); lcd.setCursor(7,0); lcd.print(value); }
