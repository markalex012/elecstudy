const int redPin = 2;
const int yellowPin = 4;
const int greenPin = 5;

void setup() {
  ledcSetup(0, 5000, 8);
  ledcSetup(1, 5000, 8);
  ledcSetup(2, 5000, 8);
  ledcAttachPin(redPin, 0);
  ledcAttachPin(yellowPin, 1);
  ledcAttachPin(greenPin, 2);
}

void loop() {
  ledcWrite(0, 255); ledcWrite(1, 0); ledcWrite(2, 0); delay(1200);
  ledcWrite(0, 80);  ledcWrite(1, 0); ledcWrite(2, 0); delay(500);
  ledcWrite(0, 0);   ledcWrite(1, 200); ledcWrite(2, 0); delay(700);
  ledcWrite(0, 0);   ledcWrite(1, 0); ledcWrite(2, 255); delay(1200);
  ledcWrite(0, 0);   ledcWrite(1, 0); ledcWrite(2, 80); delay(500);
}
