#include <Servo.h>

Servo myServo;
const int plusButton = 4;
const int minusButton = 5;
int angle = 90;
int lastPlus = HIGH;
int lastMinus = HIGH;

void setup() {
  myServo.attach(9);
  myServo.write(angle);
  pinMode(plusButton, INPUT_PULLUP);
  pinMode(minusButton, INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println("Servo: PLUS adds 10 degrees, MINUS subtracts 10 degrees.");
}

void loop() {
  if (digitalRead(plusButton) == LOW && lastPlus == HIGH) {
    angle = angle + 10;
    if (angle > 180) {
      angle = 180;
    }
    myServo.write(angle);
    Serial.print("Angle = ");
    Serial.println(angle);
    delay(200);
  }

  if (digitalRead(minusButton) == LOW && lastMinus == HIGH) {
    angle = angle - 10;
    if (angle < 0) {
      angle = 0;
    }
    myServo.write(angle);
    Serial.print("Angle = ");
    Serial.println(angle);
    delay(200);
  }

  lastPlus = digitalRead(plusButton);
  lastMinus = digitalRead(minusButton);
}
