const int sensorPin = A0;
const int buttonPin = 8;
const int ledPin = 9;
int threshold = 512;
int lastButton = HIGH;
int value;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
  Serial.println("Turn potentiometer to desired threshold and press button to save it.");
}

void loop() {
  value = analogRead(sensorPin);

  if (digitalRead(buttonPin) == LOW && lastButton == HIGH) {
    threshold = value;
    Serial.print("New threshold saved = ");
    Serial.println(threshold);
    delay(200);
  }

  lastButton = digitalRead(buttonPin);

  if (value > threshold) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }

  Serial.print("Now=");
  Serial.print(value);
  Serial.print("  Threshold=");
  Serial.println(threshold);
  delay(200);
}
