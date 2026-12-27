const int redPin = 2, greenPin = 4, bluePin = 5, upButton = 13, downButton = 14;
int levelValue = 120;
void setup() {
  Serial.begin(115200); pinMode(upButton, INPUT_PULLUP); pinMode(downButton, INPUT_PULLUP);
  ledcSetup(0, 5000, 8); ledcSetup(1, 5000, 8); ledcSetup(2, 5000, 8);
  ledcAttachPin(redPin, 0); ledcAttachPin(greenPin, 1); ledcAttachPin(bluePin, 2);
  Serial.println("Use two buttons to change white brightness.");
}
void loop() {
  if (digitalRead(upButton) == LOW) { levelValue += 15; if (levelValue > 255) levelValue = 255; Serial.println(levelValue); delay(180); }
  if (digitalRead(downButton) == LOW) { levelValue -= 15; if (levelValue < 0) levelValue = 0; Serial.println(levelValue); delay(180); }
  ledcWrite(0, 255 - levelValue); ledcWrite(1, 255 - levelValue); ledcWrite(2, 255 - levelValue);
}
