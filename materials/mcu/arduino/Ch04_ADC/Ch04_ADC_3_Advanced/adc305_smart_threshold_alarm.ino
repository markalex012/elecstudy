const int sensorPin = A0;
const int ledPin = 8;
const int buzzerPin = 9;
int baseline = 0;
int value;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);

  baseline = analogRead(sensorPin);
  Serial.print("Baseline = ");
  Serial.println(baseline);
}

void loop() {
  value = analogRead(sensorPin);

  if (value > baseline + 100) {
    digitalWrite(ledPin, HIGH);
    tone(buzzerPin, 1200);
    Serial.println("ALARM: value is much higher than baseline");
  } else {
    digitalWrite(ledPin, LOW);
    noTone(buzzerPin);
  }

  delay(150);
}
