const int redPin = 2, greenPin = 4, bluePin = 5;
void setup() {
  randomSeed(micros());
  ledcSetup(0, 5000, 8); ledcSetup(1, 5000, 8); ledcSetup(2, 5000, 8);
  ledcAttachPin(redPin, 0); ledcAttachPin(greenPin, 1); ledcAttachPin(bluePin, 2);
}
void loop() {
  ledcWrite(0, random(180, 255));
  ledcWrite(1, random(40, 120));
  ledcWrite(2, random(0, 30));
  delay(random(40, 120));
}
