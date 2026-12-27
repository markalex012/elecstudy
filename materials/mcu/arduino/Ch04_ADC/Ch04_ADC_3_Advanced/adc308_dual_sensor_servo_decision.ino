#include <Servo.h>

Servo myServo;
const int sensorLeft = A0;
const int sensorRight = A1;
int leftValue;
int rightValue;
int angle;

void setup() {
  myServo.attach(9);
  Serial.begin(9600);
}

void loop() {
  leftValue = analogRead(sensorLeft);
  rightValue = analogRead(sensorRight);

  if (leftValue > rightValue + 50) {
    angle = 30;
  } else if (rightValue > leftValue + 50) {
    angle = 150;
  } else {
    angle = 90;
  }

  myServo.write(angle);

  Serial.print("Left=");
  Serial.print(leftValue);
  Serial.print(" Right=");
  Serial.print(rightValue);
  Serial.print(" Servo=");
  Serial.println(angle);
  delay(120);
}
