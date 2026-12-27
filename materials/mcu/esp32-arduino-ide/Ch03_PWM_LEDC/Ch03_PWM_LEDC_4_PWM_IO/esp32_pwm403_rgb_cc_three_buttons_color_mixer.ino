const int redPin = 2, greenPin = 4, bluePin = 5;
const int redButton = 13, greenButton = 14, blueButton = 25;
int r = 0, g = 0, b = 0;
void setup() {
  Serial.begin(115200);
  pinMode(redButton, INPUT_PULLUP); pinMode(greenButton, INPUT_PULLUP); pinMode(blueButton, INPUT_PULLUP);
  ledcSetup(0, 5000, 8); ledcSetup(1, 5000, 8); ledcSetup(2, 5000, 8);
  ledcAttachPin(redPin, 0); ledcAttachPin(greenPin, 1); ledcAttachPin(bluePin, 2);
}
void loop() {
  if (digitalRead(redButton) == LOW) { r = (r + 40) % 256; delay(180); }
  if (digitalRead(greenButton) == LOW) { g = (g + 40) % 256; delay(180); }
  if (digitalRead(blueButton) == LOW) { b = (b + 40) % 256; delay(180); }
  ledcWrite(0, r); ledcWrite(1, g); ledcWrite(2, b);
}
