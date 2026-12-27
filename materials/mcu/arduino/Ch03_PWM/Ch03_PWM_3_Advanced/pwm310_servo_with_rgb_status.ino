#include <Servo.h>

Servo myServo;
const int redPin = 10;
const int greenPin = 11;
const int bluePin = 6;

void setup() {
  myServo.attach(9);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
}

void loop() {
  myServo.write(0);
  analogWrite(redPin, 255);
  analogWrite(greenPin, 0);
  analogWrite(bluePin, 0);
  delay(1200);

  myServo.write(90);
  analogWrite(redPin, 255);
  analogWrite(greenPin, 180);
  analogWrite(bluePin, 0);
  delay(1200);

  myServo.write(180);
  analogWrite(redPin, 0);
  analogWrite(greenPin, 255);
  analogWrite(bluePin, 0);
  delay(1200);
}
