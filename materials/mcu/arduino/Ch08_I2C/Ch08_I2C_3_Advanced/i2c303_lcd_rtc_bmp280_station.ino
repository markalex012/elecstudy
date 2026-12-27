#include <Wire.h>
#include <RTClib.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_BMP280.h>

RTC_DS1307 rtc;
LiquidCrystal_I2C lcd(0x27, 16, 2);
Adafruit_BMP280 bmp;

void setup() {
  Wire.begin();
  rtc.begin();
  bmp.begin(0x76);
  lcd.init();
  lcd.backlight();
}

void loop() {
  DateTime now = rtc.now();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(now.hour());
  lcd.print(":");
  lcd.print(now.minute());
  lcd.setCursor(0, 1);
  lcd.print(bmp.readTemperature());
  lcd.print("C ");
  lcd.print(bmp.readPressure() / 100.0);
  delay(1000);
}
