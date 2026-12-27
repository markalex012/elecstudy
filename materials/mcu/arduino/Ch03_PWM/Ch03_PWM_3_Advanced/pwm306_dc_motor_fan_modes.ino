const int enA = 9;
const int in1 = 8;
const int in2 = 7;

void setup() {
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);

  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
}

void loop() {
  analogWrite(enA, 70);
  delay(2000);

  analogWrite(enA, 140);
  delay(2000);

  analogWrite(enA, 210);
  delay(2000);

  analogWrite(enA, 255);
  delay(2000);
}
