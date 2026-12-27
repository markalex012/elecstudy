#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);
String text;

void setup() {
  lcd.begin(16, 2);
  Serial.begin(9600);
  Serial.println("Send text to display on LCD.");
  lcd.print("Send text...");
}

void loop() {
  if (Serial.available() > 0) {
    text = Serial.readStringUntil('\n');
    text.trim();

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Serial says:");
    lcd.setCursor(0, 1);
    lcd.print(text);

    Serial.print("LCD shows: ");
    Serial.println(text);
  }
}
