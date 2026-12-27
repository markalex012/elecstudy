#include <OneWire.h>
#include <DallasTemperature.h>
#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 8);
OneWire oneWire(2);
DallasTemperature sensors(&oneWire);
float minTemp = 1000.0;
float maxTemp = -1000.0;

void setup() {
  lcd.begin(16, 2);
  Serial.begin(9600);
  sensors.begin();
}

void loop() {
  float tempC;

  sensors.requestTemperatures();
  tempC = sensors.getTempCByIndex(0);

  if (tempC < minTemp) {
    minTemp = tempC;
  }

  if (tempC > maxTemp) {
    maxTemp = tempC;
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(tempC);
  lcd.setCursor(0, 1);
  lcd.print("L:");
  lcd.print(minTemp);
  lcd.print(" H:");
  lcd.print(maxTemp);

  Serial.print("Current=");
  Serial.print(tempC);
  Serial.print(" Min=");
  Serial.print(minTemp);
  Serial.print(" Max=");
  Serial.println(maxTemp);
  delay(1000);
}
