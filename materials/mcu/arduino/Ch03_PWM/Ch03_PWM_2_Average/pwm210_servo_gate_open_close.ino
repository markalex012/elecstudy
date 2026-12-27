#include <Servo.h>

Servo myServo;

void setup() {
  myServo.attach(9);
}

void loop() {
  myServo.write(0);
  delay(1500);

  myServo.write(45);
  delay(800);

  myServo.write(90);
  delay(800);

  myServo.write(135);
  delay(800);

  myServo.write(180);
  delay(1500);

  myServo.write(90);
  delay(1000);
}
