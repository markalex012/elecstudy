const int redPin = 2, greenPin = 4, bluePin = 5;
const int upButton = 13, downButton = 14;
int levelValue = 0;
void setup() {
  Serial.begin(115200); pinMode(upButton, INPUT_PULLUP); pinMode(downButton, INPUT_PULLUP);
  ledcSetup(0, 5000, 8); ledcSetup(1, 5000, 8); ledcSetup(2, 5000, 8);
  ledcAttachPin(redPin, 0); ledcAttachPin(greenPin, 1); ledcAttachPin(bluePin, 2);
}
void setColor(int r, int g, int b) { ledcWrite(0,255-r); ledcWrite(1,255-g); ledcWrite(2,255-b); }
void loop() {
  if (digitalRead(upButton) == LOW) { levelValue++; if (levelValue > 2) levelValue = 2; delay(200); }
  if (digitalRead(downButton) == LOW) { levelValue--; if (levelValue < 0) levelValue = 0; delay(200); }
  if (levelValue == 0) setColor(0,255,0);
  if (levelValue == 1) setColor(255,180,0);
  if (levelValue == 2) setColor(255,0,0);
}
