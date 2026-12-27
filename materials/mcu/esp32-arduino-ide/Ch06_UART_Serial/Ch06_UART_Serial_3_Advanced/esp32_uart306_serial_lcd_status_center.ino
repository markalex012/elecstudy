#include <LiquidCrystal.h>
LiquidCrystal lcd(23, 22, 21, 19, 18, 5);

void setup() {
  Serial.begin(115200);
  lcd.begin(16, 2);
  lcd.print("Send text");
}

void loop() {
  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    line.trim();
    lcd.clear();
    lcd.print(line.substring(0, 16));
  }
}
