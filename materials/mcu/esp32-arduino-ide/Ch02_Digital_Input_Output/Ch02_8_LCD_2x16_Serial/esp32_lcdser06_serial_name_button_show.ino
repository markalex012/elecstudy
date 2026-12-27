#include <LiquidCrystal.h>
LiquidCrystal lcd(23,22,21,19,18,5);
const int buttonPin=13;
String nameText="Mark";
void setup(){ Serial.begin(115200); pinMode(buttonPin, INPUT_PULLUP); lcd.begin(16,2); Serial.println("Type a new name and press Enter"); }
void loop(){ if(Serial.available()){ nameText = Serial.readStringUntil('\n'); nameText.trim(); }
  if(digitalRead(buttonPin)==LOW){ lcd.clear(); lcd.print(nameText.substring(0,16)); delay(400); }
}
