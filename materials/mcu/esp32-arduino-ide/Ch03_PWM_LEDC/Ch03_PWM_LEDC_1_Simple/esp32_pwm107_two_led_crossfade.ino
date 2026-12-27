const int ledA = 2;
const int ledB = 4;

void setup() {
  ledcSetup(0, 5000, 8);
  ledcSetup(1, 5000, 8);
  ledcAttachPin(ledA, 0);
  ledcAttachPin(ledB, 1);
}

void loop() {
  for (int duty = 0; duty <= 255; duty++) {
    ledcWrite(0, duty);
    ledcWrite(1, 255 - duty);
    delay(10);
  }
}
