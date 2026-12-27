#include <ESP32Servo.h>
Servo myServo;
const int redPin = 2, greenPin = 4, bluePin = 5, buttonPin = 13;
int modeValue = 0;
void setup() {
  Serial.begin(115200); pinMode(buttonPin, INPUT_PULLUP); myServo.attach(26);
  ledcSetup(0, 5000, 8); ledcSetup(1, 5000, 8); ledcSetup(2, 5000, 8);
  ledcAttachPin(redPin, 0); ledcAttachPin(greenPin, 1); ledcAttachPin(bluePin, 2);
  Serial.println("Press button to cycle station modes.");
}
void loop() {
  if (digitalRead(buttonPin) == LOW) { modeValue = (modeValue + 1) % 3; Serial.println(modeValue); delay(250); }
  if (modeValue == 0) { ledcWrite(0,255); ledcWrite(1,0); ledcWrite(2,0); myServo.write(0); }
  if (modeValue == 1) { ledcWrite(0,0); ledcWrite(1,255); ledcWrite(2,0); myServo.write(90); }
  if (modeValue == 2) { ledcWrite(0,0); ledcWrite(1,0); ledcWrite(2,255); myServo.write(180); }
}
