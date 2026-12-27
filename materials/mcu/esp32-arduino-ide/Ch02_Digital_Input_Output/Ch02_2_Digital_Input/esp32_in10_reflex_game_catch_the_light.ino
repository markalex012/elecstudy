const int buttonPin = 13;
const int leds[] = {2, 4, 5, 18, 19};
int indexValue = 0;
int directionValue = 1;

void setup() {
  Serial.begin(115200);
  pinMode(buttonPin, INPUT_PULLUP);
  for (int i = 0; i < 5; i++) {
    pinMode(leds[i], OUTPUT);
  }
}

void loop() {
  for (int i = 0; i < 5; i++) {
    digitalWrite(leds[i], LOW);
  }
  digitalWrite(leds[indexValue], HIGH);
  delay(120);

  if (digitalRead(buttonPin) == LOW) {
    if (indexValue == 2) {
      Serial.println("Great catch!");
    } else {
      Serial.println("Missed the center.");
    }
    delay(500);
  }

  indexValue += directionValue;
  if (indexValue == 4 || indexValue == 0) {
    directionValue = -directionValue;
  }
}
