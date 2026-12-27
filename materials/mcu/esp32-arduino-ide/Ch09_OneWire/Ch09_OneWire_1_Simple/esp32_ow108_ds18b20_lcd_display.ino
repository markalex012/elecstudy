#include <OneWire.h>
#include <DallasTemperature.h>
#include <LiquidCrystal.h>
OneWire oneWire(4); DallasTemperature sensors(&oneWire); LiquidCrystal lcd(23,22,21,19,18,5);
void setup(){ sensors.begin(); lcd.begin(16,2); }
void loop(){ sensors.requestTemperatures(); lcd.setCursor(0,0); lcd.print("Temp: "); lcd.print(sensors.getTempCByIndex(0)); lcd.print("   "); delay(800); }
