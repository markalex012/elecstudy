#include <ESP32Servo.h>
Servo myServo;
const int leftButton = 13, rightButton = 14;
int angleValue = 90;
void setup() { Serial.begin(115200); pinMode(leftButton, INPUT_PULLUP); pinMode(rightButton, INPUT_PULLUP); myServo.attach(26); myServo.write(angleValue); }
void loop() {
  if (digitalRead(leftButton) == LOW) { angleValue -= 5; if (angleValue < 0) angleValue = 0; myServo.write(angleValue); Serial.println(angleValue); delay(120); }
  if (digitalRead(rightButton) == LOW) { angleValue += 5; if (angleValue > 180) angleValue = 180; myServo.write(angleValue); Serial.println(angleValue); delay(120); }
}
