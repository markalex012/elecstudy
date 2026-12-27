const int enA = 9;
const int in1 = 8;
const int in2 = 7;
int speedValue;

void setup() {
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);

  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
}

void loop() {
  for (speedValue = 0; speedValue <= 255; speedValue = speedValue + 3) {
    analogWrite(enA, speedValue);
    delay(40);
  }

  delay(1200);

  for (speedValue = 255; speedValue >= 0; speedValue = speedValue - 3) {
    analogWrite(enA, speedValue);
    delay(40);
  }

  delay(800);
}
