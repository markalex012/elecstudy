#include <ESP32Servo.h>
Servo myServo;
const int modeButton = 13;
int speedDelay = 70;
int angleValue = 0;
int directionValue = 4;
void setup() { Serial.begin(115200); pinMode(modeButton, INPUT_PULLUP); myServo.attach(26); }
void loop() {
  if (digitalRead(modeButton) == LOW) { if (speedDelay == 70) speedDelay = 30; else if (speedDelay == 30) speedDelay = 12; else speedDelay = 70; Serial.println(speedDelay); delay(220); }
  myServo.write(angleValue); angleValue += directionValue; if (angleValue <= 0 || angleValue >= 180) directionValue = -directionValue; delay(speedDelay);
}
