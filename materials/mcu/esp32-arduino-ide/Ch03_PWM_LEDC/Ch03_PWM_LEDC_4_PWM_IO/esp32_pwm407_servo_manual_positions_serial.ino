#include <ESP32Servo.h>
Servo myServo;
const int nextButton = 13;
int positions[] = {0, 45, 90, 135, 180};
int indexValue = 0;
void setup() { Serial.begin(115200); pinMode(nextButton, INPUT_PULLUP); myServo.attach(26); Serial.println("Press button to change servo position."); }
void loop() {
  if (digitalRead(nextButton) == LOW) { indexValue = (indexValue + 1) % 5; myServo.write(positions[indexValue]); Serial.println(positions[indexValue]); delay(220); }
}
