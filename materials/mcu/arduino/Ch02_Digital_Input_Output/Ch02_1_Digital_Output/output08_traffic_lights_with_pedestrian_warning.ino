const int redLed = 8;
const int yellowLed = 9;
const int greenLed = 10;
int i;

void setup() {
  pinMode(redLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
}

void loop() {
  digitalWrite(redLed, HIGH);
  digitalWrite(yellowLed, LOW);
  digitalWrite(greenLed, LOW);
  delay(2500);

  digitalWrite(redLed, LOW);
  digitalWrite(yellowLed, LOW);
  digitalWrite(greenLed, HIGH);
  delay(2500);

  for (i = 0; i < 6; i++) {
    digitalWrite(greenLed, LOW);
    delay(200);
    digitalWrite(greenLed, HIGH);
    delay(200);
  }

  digitalWrite(redLed, LOW);
  digitalWrite(yellowLed, HIGH);
  digitalWrite(greenLed, LOW);
  delay(1000);
}
