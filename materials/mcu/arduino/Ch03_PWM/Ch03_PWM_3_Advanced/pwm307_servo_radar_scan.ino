#include <Servo.h>

Servo myServo;
int angle;

void setup() {
  myServo.attach(9);
}

void loop() {
  for (angle = 20; angle <= 160; angle = angle + 2) {
    myServo.write(angle);
    delay(20);
  }

  for (angle = 160; angle >= 20; angle = angle - 2) {
    myServo.write(angle);
    delay(20);
  }
}
