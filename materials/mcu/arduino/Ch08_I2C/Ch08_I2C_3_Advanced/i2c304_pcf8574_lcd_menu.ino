#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const byte pcfAddress = 0x20;
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Wire.begin();
  lcd.init();
  lcd.backlight();
}

void loop() {
  Wire.requestFrom(pcfAddress, (byte)1);

  if (Wire.available()) {
    byte value = Wire.read();
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("PCF input:");
    lcd.setCursor(0, 1);
    lcd.print(value, BIN);
  }

  delay(300);
}
