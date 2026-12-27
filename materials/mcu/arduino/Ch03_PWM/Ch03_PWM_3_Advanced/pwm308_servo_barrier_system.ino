#include <Servo.h>

Servo myServo;

void setup() {
  myServo.attach(9);
}

void loop() {
  myServo.write(0);
  delay(1500);

  myServo.write(30);
  delay(400);

  myServo.write(60);
  delay(400);

  myServo.write(90);
  delay(400);

  myServo.write(120);
  delay(400);

  myServo.write(150);
  delay(400);

  myServo.write(180);
  delay(1500);

  myServo.write(90);
  delay(700);
}
