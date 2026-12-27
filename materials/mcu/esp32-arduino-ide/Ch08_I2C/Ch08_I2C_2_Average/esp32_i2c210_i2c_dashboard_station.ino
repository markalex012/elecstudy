#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2);
const int sensorPin=34;
void setup(){ Wire.begin(21,22); analogSetPinAttenuation(sensorPin, ADC_11db); lcd.init(); lcd.backlight(); }
void loop(){ int value=analogRead(sensorPin); lcd.setCursor(0,0); lcd.print("ADC:       "); lcd.setCursor(5,0); lcd.print(value); lcd.setCursor(0,1); lcd.print("Volt:      "); lcd.setCursor(6,1); lcd.print(value*3.3/4095.0,2); delay(300); }
