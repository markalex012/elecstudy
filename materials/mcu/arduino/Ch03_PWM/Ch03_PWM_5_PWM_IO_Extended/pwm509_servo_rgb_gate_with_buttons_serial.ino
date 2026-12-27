#include <Servo.h>

Servo myServo;
const int openButton = 4;
const int closeButton = 5;
const int redPin = 10;
const int greenPin = 11;
const int bluePin = 6;

void setup() {
  myServo.attach(9);
  pinMode(openButton, INPUT_PULLUP);
  pinMode(closeButton, INPUT_PULLUP);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  Serial.begin(9600);
  Serial.println("Open button opens gate. Close button closes gate.");
}

void loop() {
  if (digitalRead(openButton) == LOW) {
    myServo.write(180);
    analogWrite(redPin, 0);
    analogWrite(greenPin, 255);
    analogWrite(bluePin, 0);
    Serial.println("Gate opened");
    delay(250);
  }

  if (digitalRead(closeButton) == LOW) {
    myServo.write(0);
    analogWrite(redPin, 255);
    analogWrite(greenPin, 0);
    analogWrite(bluePin, 0);
    Serial.println("Gate closed");
    delay(250);
  }
}
