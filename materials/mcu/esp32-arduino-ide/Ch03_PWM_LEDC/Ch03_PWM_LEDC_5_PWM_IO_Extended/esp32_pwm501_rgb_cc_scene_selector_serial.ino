const int redPin = 2, greenPin = 4, bluePin = 5;
const int nextButton = 13;
int sceneValue = 0;
void setup() {
  Serial.begin(115200); pinMode(nextButton, INPUT_PULLUP);
  ledcSetup(0, 5000, 8); ledcSetup(1, 5000, 8); ledcSetup(2, 5000, 8);
  ledcAttachPin(redPin, 0); ledcAttachPin(greenPin, 1); ledcAttachPin(bluePin, 2);
}
void loop() {
  if (digitalRead(nextButton) == LOW) { sceneValue = (sceneValue + 1) % 4; Serial.println(sceneValue); delay(220); }
  if (sceneValue == 0) { ledcWrite(0,255); ledcWrite(1,80); ledcWrite(2,0); }
  if (sceneValue == 1) { ledcWrite(0,0); ledcWrite(1,120); ledcWrite(2,255); }
  if (sceneValue == 2) { ledcWrite(0,255); ledcWrite(1,255); ledcWrite(2,255); }
  if (sceneValue == 3) { ledcWrite(0,100); ledcWrite(1,0); ledcWrite(2,180); }
}
