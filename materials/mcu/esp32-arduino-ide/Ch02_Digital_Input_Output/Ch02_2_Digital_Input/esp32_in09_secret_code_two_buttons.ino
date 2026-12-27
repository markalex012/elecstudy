const int buttonA = 13;
const int buttonB = 14;
const int ledPin = 2;
char code[5] = {'A', 'B', 'A', 'A', 'B'};
char input[5];
int indexValue = 0;
bool lastA = HIGH;
bool lastB = HIGH;

void setup() {
  Serial.begin(115200);
  pinMode(buttonA, INPUT_PULLUP);
  pinMode(buttonB, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  Serial.println("Enter 5-step code with A and B.");
}

void loop() {
  bool currentA = digitalRead(buttonA);
  bool currentB = digitalRead(buttonB);

  if (lastA == HIGH && currentA == LOW && indexValue < 5) {
    input[indexValue++] = 'A';
    Serial.println("A");
    delay(200);
  }

  if (lastB == HIGH && currentB == LOW && indexValue < 5) {
    input[indexValue++] = 'B';
    Serial.println("B");
    delay(200);
  }

  lastA = currentA;
  lastB = currentB;

  if (indexValue == 5) {
    bool match = true;
    for (int i = 0; i < 5; i++) {
      if (input[i] != code[i]) {
        match = false;
      }
    }
    digitalWrite(ledPin, match ? HIGH : LOW);
    Serial.println(match ? "Correct code" : "Wrong code");
    delay(1500);
    digitalWrite(ledPin, LOW);
    indexValue = 0;
  }
}
