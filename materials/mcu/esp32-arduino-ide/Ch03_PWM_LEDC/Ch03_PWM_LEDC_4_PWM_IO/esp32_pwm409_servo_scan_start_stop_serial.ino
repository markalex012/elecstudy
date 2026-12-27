#include <ESP32Servo.h>
Servo myServo;
const int buttonPin = 13;
bool runScan = false;
int angleValue = 0;
int directionValue = 5;
void setup() { Serial.begin(115200); pinMode(buttonPin, INPUT_PULLUP); myServo.attach(26); Serial.println("Press button to start or stop scan."); }
void loop() {
  if (digitalRead(buttonPin) == LOW) { runScan = !runScan; Serial.println(runScan ? "Scanning" : "Paused"); delay(250); }
  if (runScan) {
    myServo.write(angleValue); angleValue += directionValue;
    if (angleValue >= 180 || angleValue <= 0) directionValue = -directionValue;
    delay(80);
  }
}
