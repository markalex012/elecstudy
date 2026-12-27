#include <Wire.h>
#include <RTClib.h>
#include <LiquidCrystal_I2C.h>

RTC_DS1307 rtc;
LiquidCrystal_I2C lcd(0x27, 16, 2);
const int sensorPin = A0;

void setup() {
  Wire.begin();
  rtc.begin();
  lcd.init();
  lcd.backlight();
  Serial.begin(9600);
}

void loop() {
  DateTime now = rtc.now();
  int adcValue = analogRead(sensorPin);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(now.hour());
  lcd.print(":");
  lcd.print(now.minute());
  lcd.setCursor(0, 1);
  lcd.print("ADC:");
  lcd.print(adcValue);

  Serial.print("Time=");
  Serial.print(now.hour());
  Serial.print(":");
  Serial.print(now.minute());
  Serial.print(" ADC=");
  Serial.println(adcValue);
  delay(1000);
}
