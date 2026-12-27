#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);
const int buttonPin = 8;
String userName = "Student";

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  lcd.begin(16, 2);
  Serial.begin(9600);
  lcd.print("Send your name");
}

void loop() {
  if (Serial.available() > 0) {
    userName = Serial.readStringUntil('\n');
    userName.trim();
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Name saved");
    delay(600);
  }

  if (digitalRead(buttonPin) == LOW) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Hello,");
    lcd.setCursor(0, 1);
    lcd.print(userName);
    delay(400);
  }
}
