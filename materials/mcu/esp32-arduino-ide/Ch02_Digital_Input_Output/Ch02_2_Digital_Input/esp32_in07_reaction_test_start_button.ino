const int buttonPin = 13;
const int ledPin = 2;
bool waitingForPress = false;
unsigned long startTime = 0;

void setup() {
  Serial.begin(115200);
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  Serial.println("Wait for LED, then press fast.");
}

void loop() {
  if (!waitingForPress) {
    delay(random(2000, 5000));
    digitalWrite(ledPin, HIGH);
    startTime = millis();
    waitingForPress = true;
  }

  if (waitingForPress && digitalRead(buttonPin) == LOW) {
    unsigned long reaction = millis() - startTime;
    Serial.print("Reaction: ");
    Serial.print(reaction);
    Serial.println(" ms");
    digitalWrite(ledPin, LOW);
    waitingForPress = false;
    delay(1000);
  }
}
