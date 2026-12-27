#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2);
int modeValue=0;
void setup(){ Serial.begin(115200); Wire.begin(21,22); lcd.init(); lcd.backlight(); }
void loop(){ if(Serial.available()) modeValue=Serial.parseInt(); lcd.setCursor(0,0); lcd.print("I2C Station"); lcd.setCursor(0,1); lcd.print("Mode "); lcd.print(modeValue); lcd.print("      "); delay(250); }
