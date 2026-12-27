#include <ESP32Servo.h>
Servo myServo;
const int redPin = 2, greenPin = 4, bluePin = 5;
void setup() {
  myServo.attach(13);
  ledcSetup(0, 5000, 8); ledcSetup(1, 5000, 8); ledcSetup(2, 5000, 8);
  ledcAttachPin(redPin, 0); ledcAttachPin(greenPin, 1); ledcAttachPin(bluePin, 2);
}
void loop() {
  myServo.write(0); ledcWrite(0,255); ledcWrite(1,0); ledcWrite(2,0); delay(1200);
  myServo.write(90); ledcWrite(0,255); ledcWrite(1,180); ledcWrite(2,0); delay(1200);
  myServo.write(180); ledcWrite(0,0); ledcWrite(1,255); ledcWrite(2,0); delay(1200);
}
