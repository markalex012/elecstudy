const int redPin = 2, greenPin = 4, bluePin = 5, modeButton = 13;
int modeValue = 0; bool lastState = HIGH;
void setup() {
  Serial.begin(115200); pinMode(modeButton, INPUT_PULLUP);
  ledcSetup(0, 5000, 8); ledcSetup(1, 5000, 8); ledcSetup(2, 5000, 8);
  ledcAttachPin(redPin, 0); ledcAttachPin(greenPin, 1); ledcAttachPin(bluePin, 2);
  Serial.println("Press button to change RGB mode.");
}
void showMode() {
  if (modeValue == 0) { ledcWrite(0,255); ledcWrite(1,0); ledcWrite(2,0); }
  if (modeValue == 1) { ledcWrite(0,0); ledcWrite(1,255); ledcWrite(2,0); }
  if (modeValue == 2) { ledcWrite(0,0); ledcWrite(1,0); ledcWrite(2,255); }
  if (modeValue == 3) { ledcWrite(0,255); ledcWrite(1,255); ledcWrite(2,255); }
}
void loop() {
  bool s = digitalRead(modeButton);
  if (lastState == HIGH && s == LOW) { modeValue = (modeValue + 1) % 4; Serial.println(modeValue); delay(200); }
  lastState = s; showMode();
}
