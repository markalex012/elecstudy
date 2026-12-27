#include <OneWire.h>
#include <DallasTemperature.h>
#include <LiquidCrystal.h>
OneWire oneWire(4); DallasTemperature sensors(&oneWire); LiquidCrystal lcd(23,22,21,19,18,5);
void setup(){ sensors.begin(); lcd.begin(16,2); }
void loop(){ sensors.requestTemperatures(); lcd.setCursor(0,0); lcd.print("T1: "); lcd.print(sensors.getTempCByIndex(0)); lcd.print("   "); lcd.setCursor(0,1); lcd.print("T2: "); lcd.print(sensors.getTempCByIndex(1)); lcd.print("   "); delay(900); }
