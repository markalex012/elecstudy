#include <LiquidCrystal.h>
LiquidCrystal lcd(23, 22, 21, 19, 18, 5);
const int ledPin = 2;

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  lcd.begin(16, 2);
}

void loop() {
  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    line.trim();
    lcd.clear();
    lcd.print(line.substring(0, 16));
    digitalWrite(ledPin, !digitalRead(ledPin));
  }
}
