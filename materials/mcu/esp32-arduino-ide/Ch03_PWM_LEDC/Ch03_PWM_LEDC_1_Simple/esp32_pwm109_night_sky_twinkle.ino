const int ledPins[] = {2, 4, 5};

void setup() {
  for (int i = 0; i < 3; i++) {
    ledcSetup(i, 5000, 8);
    ledcAttachPin(ledPins[i], i);
  }
  randomSeed(micros());
}

void loop() {
  for (int i = 0; i < 3; i++) {
    ledcWrite(i, random(20, 220));
  }
  delay(160);
}
