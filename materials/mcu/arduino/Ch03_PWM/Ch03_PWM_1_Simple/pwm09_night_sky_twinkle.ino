const int led1 = 9;
const int led2 = 10;
const int led3 = 11;

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  randomSeed(analogRead(A0));
}

void loop() {
  analogWrite(led1, random(0, 256));
  analogWrite(led2, random(0, 256));
  analogWrite(led3, random(0, 256));
  delay(200);
}
