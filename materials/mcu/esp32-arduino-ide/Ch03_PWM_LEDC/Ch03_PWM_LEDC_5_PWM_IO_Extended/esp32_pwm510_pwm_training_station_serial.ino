#include <ESP32Servo.h>
Servo myServo;
const int modeButton = 13;
const int redPin = 2, greenPin = 4, bluePin = 5;
int modeValue = 0;
void setup() {
  Serial.begin(115200); pinMode(modeButton, INPUT_PULLUP); myServo.attach(26);
  ledcSetup(0,5000,8); ledcSetup(1,5000,8); ledcSetup(2,5000,8);
  ledcAttachPin(redPin,0); ledcAttachPin(greenPin,1); ledcAttachPin(bluePin,2);
}
void loop() {
  if (digitalRead(modeButton) == LOW) { modeValue = (modeValue + 1) % 4; Serial.println(modeValue); delay(220); }
  if (modeValue == 0) { ledcWrite(0,255); ledcWrite(1,0); ledcWrite(2,0); myServo.write(0); }
  if (modeValue == 1) { ledcWrite(0,0); ledcWrite(1,255); ledcWrite(2,0); myServo.write(60); }
  if (modeValue == 2) { ledcWrite(0,0); ledcWrite(1,0); ledcWrite(2,255); myServo.write(120); }
  if (modeValue == 3) { ledcWrite(0,255); ledcWrite(1,255); ledcWrite(2,255); myServo.write(180); }
}
