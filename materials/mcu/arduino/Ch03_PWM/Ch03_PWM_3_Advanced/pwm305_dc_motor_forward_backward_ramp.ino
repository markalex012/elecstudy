const int enA = 9;
const int in1 = 8;
const int in2 = 7;
int speedValue;

void setup() {
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
}

void loop() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);

  for (speedValue = 0; speedValue <= 220; speedValue = speedValue + 5) {
    analogWrite(enA, speedValue);
    delay(40);
  }

  for (speedValue = 220; speedValue >= 0; speedValue = speedValue - 5) {
    analogWrite(enA, speedValue);
    delay(40);
  }

  delay(500);

  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);

  for (speedValue = 0; speedValue <= 220; speedValue = speedValue + 5) {
    analogWrite(enA, speedValue);
    delay(40);
  }

  for (speedValue = 220; speedValue >= 0; speedValue = speedValue - 5) {
    analogWrite(enA, speedValue);
    delay(40);
  }

  delay(500);
}
