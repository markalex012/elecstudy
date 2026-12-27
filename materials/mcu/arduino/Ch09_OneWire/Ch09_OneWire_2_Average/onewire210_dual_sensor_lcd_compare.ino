#include <OneWire.h>
#include <DallasTemperature.h>
#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 8);
OneWire oneWire(2);
DallasTemperature sensors(&oneWire);

void setup() {
  lcd.begin(16, 2);
  sensors.begin();
}

void loop() {
  sensors.requestTemperatures();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("T0:");
  lcd.print(sensors.getTempCByIndex(0));
  lcd.setCursor(0, 1);
  lcd.print("T1:");
  lcd.print(sensors.getTempCByIndex(1));
  delay(1000);
}
