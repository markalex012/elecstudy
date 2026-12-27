#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);
const int buttonPin = 8;
char command;
int score = 0;
int lastButton = HIGH;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  lcd.begin(16, 2);
  Serial.begin(9600);
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.read();
    if (command == '+') {
      score = score + 1;
    }
  }

  if (digitalRead(buttonPin) == LOW && lastButton == HIGH) {
    score = score + 1;
    delay(200);
  }

  lastButton = digitalRead(buttonPin);

  lcd.setCursor(0, 0);
  lcd.print("Score:");
  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(0, 1);
  lcd.print(score);
}
