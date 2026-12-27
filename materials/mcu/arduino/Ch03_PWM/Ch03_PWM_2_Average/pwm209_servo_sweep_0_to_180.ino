#include <Servo.h>

Servo myServo;
int angle;

void setup() {
  myServo.attach(9);
}

void loop() {
  for (angle = 0; angle <= 180; angle = angle + 5) {
    myServo.write(angle);
    delay(80);
  }

  for (angle = 180; angle >= 0; angle = angle - 5) {
    myServo.write(angle);
    delay(80);
  }
}
