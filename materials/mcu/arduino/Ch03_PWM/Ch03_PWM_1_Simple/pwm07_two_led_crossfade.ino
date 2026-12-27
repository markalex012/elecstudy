const int led1 = 9;
const int led2 = 10;
int value = 0;

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
}

void loop() {
  analogWrite(led1, value);
  analogWrite(led2, 255 - value);
  delay(20);

  value = value + 5;
  if (value > 255) {
    value = 0;
  }
}
