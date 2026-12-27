#include <ESP32Servo.h>
Servo myServo;
void setup() { myServo.attach(13); }
void loop() {
  myServo.write(35); delay(700);
  myServo.write(70); delay(700);
  myServo.write(110); delay(700);
  myServo.write(145); delay(700);
}
