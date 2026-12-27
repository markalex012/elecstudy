#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_BMP280.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Adafruit_BMP280 bmp;

void setup() {
  Wire.begin();
  lcd.init();
  lcd.backlight();
  bmp.begin(0x76);
}

void loop() {
  float temp = bmp.readTemperature();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temp:");
  lcd.print(temp);
  lcd.print("C");

  lcd.setCursor(0, 1);
  if (temp > 30) {
    lcd.print("ALARM: HOT");
  } else {
    lcd.print("Status: NORMAL");
  }

  delay(1000);
}
