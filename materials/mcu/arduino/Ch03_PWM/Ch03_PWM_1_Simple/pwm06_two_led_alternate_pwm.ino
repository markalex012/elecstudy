const int led1 = 9;
const int led2 = 10;

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
}

void loop() {
  analogWrite(led1, 255);
  analogWrite(led2, 0);
  delay(500);

  analogWrite(led1, 128);
  analogWrite(led2, 128);
  delay(500);

  analogWrite(led1, 0);
  analogWrite(led2, 255);
  delay(500);
}
