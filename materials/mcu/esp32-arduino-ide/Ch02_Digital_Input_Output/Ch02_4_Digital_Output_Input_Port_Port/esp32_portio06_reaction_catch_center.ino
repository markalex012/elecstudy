const int buttonPin = 13;
const int leds[] = {2, 4, 5, 18, 19, 21, 22, 23};
int indexValue = 0;
int directionValue = 1;
void setup() { Serial.begin(115200); pinMode(buttonPin, INPUT_PULLUP); for (int i = 0; i < 8; i++) pinMode(leds[i], OUTPUT); }
void loop() {
  for (int i = 0; i < 8; i++) digitalWrite(leds[i], i == indexValue ? HIGH : LOW);
  if (digitalRead(buttonPin) == LOW) {
    Serial.println(indexValue == 3 || indexValue == 4 ? "Great!" : "Try again");
    delay(400);
  }
  delay(100);
  indexValue += directionValue;
  if (indexValue == 7 || indexValue == 0) directionValue = -directionValue;
}
