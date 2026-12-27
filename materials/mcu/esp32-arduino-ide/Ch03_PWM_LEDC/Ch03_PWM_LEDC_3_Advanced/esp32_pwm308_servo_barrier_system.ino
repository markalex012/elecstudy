#include <ESP32Servo.h>
Servo myServo;
void setup() { myServo.attach(13); }
void loop() {
  myServo.write(0); delay(1500);
  for (int angle = 0; angle <= 90; angle += 3) { myServo.write(angle); delay(40); }
  delay(1200);
  for (int angle = 90; angle >= 0; angle -= 3) { myServo.write(angle); delay(40); }
}
