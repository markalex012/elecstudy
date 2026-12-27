#include <ESP32Servo.h>
Servo myServo;
const int openButton = 13, closeButton = 14;
const int redPin = 2, greenPin = 4, bluePin = 5;
void setup() {
  Serial.begin(115200); pinMode(openButton, INPUT_PULLUP); pinMode(closeButton, INPUT_PULLUP); myServo.attach(26);
  ledcSetup(0,5000,8); ledcSetup(1,5000,8); ledcSetup(2,5000,8);
  ledcAttachPin(redPin,0); ledcAttachPin(greenPin,1); ledcAttachPin(bluePin,2);
}
void loop() {
  if (digitalRead(openButton) == LOW) { myServo.write(180); ledcWrite(0,0); ledcWrite(1,255); ledcWrite(2,0); Serial.println("Open"); delay(220); }
  if (digitalRead(closeButton) == LOW) { myServo.write(0); ledcWrite(0,255); ledcWrite(1,0); ledcWrite(2,0); Serial.println("Close"); delay(220); }
}
