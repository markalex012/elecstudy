const int sensorPin = A0;
const int freezeButton = 8;
int frozen = 0;
int lastButton = HIGH;
int liveValue;
int frozenValue = 0;

void setup() {
  pinMode(freezeButton, INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println("Press button to freeze/unfreeze the ADC reading.");
}

void loop() {
  liveValue = analogRead(sensorPin);

  if (digitalRead(freezeButton) == LOW && lastButton == HIGH) {
    frozen = !frozen;
    if (frozen == 1) {
      frozenValue = liveValue;
      Serial.println("Reading frozen");
    } else {
      Serial.println("Reading unfrozen");
    }
    delay(200);
  }

  lastButton = digitalRead(freezeButton);

  if (frozen == 1) {
    Serial.print("Frozen value = ");
    Serial.println(frozenValue);
  } else {
    Serial.print("Live value = ");
    Serial.println(liveValue);
  }

  delay(200);
}
