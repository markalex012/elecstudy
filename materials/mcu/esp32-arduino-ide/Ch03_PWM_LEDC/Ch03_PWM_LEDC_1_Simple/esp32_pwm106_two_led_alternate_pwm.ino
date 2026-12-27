const int ledA = 2;
const int ledB = 4;

void setup() {
  ledcSetup(0, 5000, 8);
  ledcSetup(1, 5000, 8);
  ledcAttachPin(ledA, 0);
  ledcAttachPin(ledB, 1);
}

void loop() {
  ledcWrite(0, 220);
  ledcWrite(1, 30);
  delay(600);
  ledcWrite(0, 30);
  ledcWrite(1, 220);
  delay(600);
}
