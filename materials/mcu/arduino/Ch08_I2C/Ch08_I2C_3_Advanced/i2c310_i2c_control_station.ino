#include <Wire.h>
#include <RTClib.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_BMP280.h>

RTC_DS1307 rtc;
LiquidCrystal_I2C lcd(0x27, 16, 2);
Adafruit_BMP280 bmp;
char mode = 't';

void setup() {
  Serial.begin(9600);
  Wire.begin();
  rtc.begin();
  bmp.begin(0x76);
  lcd.init();
  lcd.backlight();
  Serial.println("Send t for time, p for pressure, c for temperature");
}

void loop() {
  if (Serial.available() > 0) {
    mode = Serial.read();
  }

  lcd.clear();

  if (mode == 't') {
    DateTime now = rtc.now();
    lcd.setCursor(0, 0);
    lcd.print("Time:");
    lcd.setCursor(0, 1);
    lcd.print(now.hour());
    lcd.print(":");
    lcd.print(now.minute());
  }

  if (mode == 'p') {
    lcd.setCursor(0, 0);
    lcd.print("Pressure:");
    lcd.setCursor(0, 1);
    lcd.print(bmp.readPressure() / 100.0);
    lcd.print(" hPa");
  }

  if (mode == 'c') {
    lcd.setCursor(0, 0);
    lcd.print("Temp:");
    lcd.setCursor(0, 1);
    lcd.print(bmp.readTemperature());
    lcd.print(" C");
  }

  delay(500);
}
