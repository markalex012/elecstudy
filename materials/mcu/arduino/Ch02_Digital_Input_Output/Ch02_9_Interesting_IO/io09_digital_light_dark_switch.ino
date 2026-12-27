const int lightSensorPin = 8;
const int lampLed = 10;

void setup() {
  pinMode(lightSensorPin, INPUT);
  pinMode(lampLed, OUTPUT);
}

void loop() {
  if (digitalRead(lightSensorPin) == LOW) {
    digitalWrite(lampLed, HIGH);
  } else {
    digitalWrite(lampLed, LOW);
  }
}
