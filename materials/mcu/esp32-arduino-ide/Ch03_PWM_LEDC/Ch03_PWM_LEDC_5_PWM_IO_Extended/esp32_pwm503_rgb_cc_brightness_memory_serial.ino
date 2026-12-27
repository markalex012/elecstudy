const int redPin = 2, greenPin = 4, bluePin = 5, saveButton = 13, applyButton = 14;
int currentValue = 80, savedValue = 200;
void setup() {
  Serial.begin(115200); pinMode(saveButton, INPUT_PULLUP); pinMode(applyButton, INPUT_PULLUP);
  ledcSetup(0, 5000, 8); ledcSetup(1, 5000, 8); ledcSetup(2, 5000, 8);
  ledcAttachPin(redPin, 0); ledcAttachPin(greenPin, 1); ledcAttachPin(bluePin, 2);
}
void loop() {
  if (Serial.available()) { currentValue = Serial.parseInt(); if (currentValue < 0) currentValue = 0; if (currentValue > 255) currentValue = 255; }
  if (digitalRead(saveButton) == LOW) { savedValue = currentValue; delay(220); }
  if (digitalRead(applyButton) == LOW) { currentValue = savedValue; delay(220); }
  ledcWrite(0,currentValue); ledcWrite(1,currentValue); ledcWrite(2,currentValue);
}
