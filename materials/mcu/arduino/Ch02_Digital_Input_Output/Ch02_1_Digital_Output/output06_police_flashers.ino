const int blueLed = 8;
const int redLed = 9;

void setup() {
  pinMode(blueLed, OUTPUT);
  pinMode(redLed, OUTPUT);
}

void loop() {
  digitalWrite(blueLed, HIGH);
  digitalWrite(redLed, LOW);
  delay(120);
  digitalWrite(blueLed, LOW);
  delay(120);

  digitalWrite(blueLed, HIGH);
  delay(120);
  digitalWrite(blueLed, LOW);
  delay(120);

  digitalWrite(redLed, HIGH);
  delay(120);
  digitalWrite(redLed, LOW);
  delay(120);

  digitalWrite(redLed, HIGH);
  delay(120);
  digitalWrite(redLed, LOW);
  delay(120);

  delay(250);
}
