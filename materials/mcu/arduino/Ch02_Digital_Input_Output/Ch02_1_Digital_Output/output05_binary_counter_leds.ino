const int led1 = 8;
const int led2 = 9;
const int led3 = 10;
const int led4 = 11;
int number = 0;

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(led4, OUTPUT);
}

void loop() {
  digitalWrite(led1, bitRead(number, 0));
  digitalWrite(led2, bitRead(number, 1));
  digitalWrite(led3, bitRead(number, 2));
  digitalWrite(led4, bitRead(number, 3));

  delay(600);

  number = number + 1;
  if (number > 15) {
    number = 0;
  }
}
