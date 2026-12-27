#include <Servo.h>

Servo myServo;
int angle;

void setup() {
  myServo.attach(9);
}

void loop() {
  for (angle = 30; angle <= 70; angle = angle + 2) {
    myServo.write(angle);
    delay(30);
  }

  for (angle = 70; angle >= 30; angle = angle - 2) {
    myServo.write(angle);
    delay(30);
  }

  delay(500);

  for (angle = 110; angle <= 150; angle = angle + 2) {
    myServo.write(angle);
    delay(30);
  }

  for (angle = 150; angle >= 110; angle = angle - 2) {
    myServo.write(angle);
    delay(30);
  }

  delay(500);
}
