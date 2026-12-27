#include <ESP32Servo.h>
Servo myServo;
void setup() { myServo.attach(13); }
void loop() {
  for (int angle = 0; angle <= 180; angle += 5) { myServo.write(angle); delay(120); }
  for (int angle = 180; angle >= 0; angle -= 5) { myServo.write(angle); delay(120); }
}
