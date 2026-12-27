const int redPin = 2, greenPin = 4, bluePin = 5;
void setup() {
  ledcSetup(0, 5000, 8); ledcSetup(1, 5000, 8); ledcSetup(2, 5000, 8);
  ledcAttachPin(redPin, 0); ledcAttachPin(greenPin, 1); ledcAttachPin(bluePin, 2);
}
void loop() {
  ledcWrite(0, 255); ledcWrite(1, 255); ledcWrite(2, 0); delay(900);
  ledcWrite(0, 0); ledcWrite(1, 255); ledcWrite(2, 255); delay(900);
  ledcWrite(0, 255); ledcWrite(1, 0); ledcWrite(2, 255); delay(900);
  ledcWrite(0, 180); ledcWrite(1, 180); ledcWrite(2, 180); delay(900);
}
