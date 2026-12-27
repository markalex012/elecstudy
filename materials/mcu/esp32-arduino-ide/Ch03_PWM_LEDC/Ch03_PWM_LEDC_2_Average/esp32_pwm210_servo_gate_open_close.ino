#include <ESP32Servo.h>
Servo myServo;
void setup() { myServo.attach(13); }
void loop() {
  myServo.write(0); delay(1500);
  myServo.write(90); delay(700);
  myServo.write(180); delay(1500);
  myServo.write(90); delay(700);
}
