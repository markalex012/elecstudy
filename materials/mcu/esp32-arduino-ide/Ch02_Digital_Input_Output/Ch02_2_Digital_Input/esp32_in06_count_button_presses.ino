const int buttonPin = 13;
bool lastState = HIGH;
int counter = 0;

void setup() {
  Serial.begin(115200);
  pinMode(buttonPin, INPUT_PULLUP);
}

void loop() {
  bool currentState = digitalRead(buttonPin);
  if (lastState == HIGH && currentState == LOW) {
    counter++;
    Serial.print("Presses: ");
    Serial.println(counter);
    delay(200);
  }
  lastState = currentState;
}
