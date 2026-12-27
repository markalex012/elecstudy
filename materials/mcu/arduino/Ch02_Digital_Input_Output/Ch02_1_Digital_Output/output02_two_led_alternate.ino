const int redLed = 8;
const int greenLed = 9;

void setup() {
  pinMode(redLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
}

void loop() {
  digitalWrite(redLed, HIGH);
  digitalWrite(greenLed, LOW);
  delay(500);

  digitalWrite(redLed, LOW);
  digitalWrite(greenLed, HIGH);
  delay(500);
}
