#include <ESP32Servo.h>
Servo myServo;
void setup() { myServo.attach(13); }
void loop() {
  for (int angle = 20; angle <= 160; angle += 4) { myServo.write(angle); delay(50); }
  for (int angle = 160; angle >= 20; angle -= 4) { myServo.write(angle); delay(50); }
}
