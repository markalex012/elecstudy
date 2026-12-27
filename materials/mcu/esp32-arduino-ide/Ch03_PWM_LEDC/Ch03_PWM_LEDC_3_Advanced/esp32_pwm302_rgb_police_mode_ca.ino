const int redPin = 2, greenPin = 4, bluePin = 5;
void setup() {
  ledcSetup(0, 5000, 8); ledcSetup(1, 5000, 8); ledcSetup(2, 5000, 8);
  ledcAttachPin(redPin, 0); ledcAttachPin(greenPin, 1); ledcAttachPin(bluePin, 2);
}
void setColor(int r, int g, int b) { ledcWrite(0, 255 - r); ledcWrite(1, 255 - g); ledcWrite(2, 255 - b); }
void loop() {
  for (int i = 0; i < 3; i++) { setColor(255, 0, 0); delay(120); setColor(0, 0, 0); delay(80); }
  for (int i = 0; i < 3; i++) { setColor(0, 0, 255); delay(120); setColor(0, 0, 0); delay(80); }
}
