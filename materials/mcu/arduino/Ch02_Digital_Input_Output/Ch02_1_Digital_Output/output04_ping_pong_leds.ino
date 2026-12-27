const int led1 = 8;
const int led2 = 9;
const int led3 = 10;
const int led4 = 11;

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(led4, OUTPUT);
}

void loop() {
  digitalWrite(led1, HIGH); digitalWrite(led2, LOW);  digitalWrite(led3, LOW);  digitalWrite(led4, LOW);  delay(180);
  digitalWrite(led1, LOW);  digitalWrite(led2, HIGH); digitalWrite(led3, LOW);  digitalWrite(led4, LOW);  delay(180);
  digitalWrite(led1, LOW);  digitalWrite(led2, LOW);  digitalWrite(led3, HIGH); digitalWrite(led4, LOW);  delay(180);
  digitalWrite(led1, LOW);  digitalWrite(led2, LOW);  digitalWrite(led3, LOW);  digitalWrite(led4, HIGH); delay(180);
  digitalWrite(led1, LOW);  digitalWrite(led2, LOW);  digitalWrite(led3, HIGH); digitalWrite(led4, LOW);  delay(180);
  digitalWrite(led1, LOW);  digitalWrite(led2, HIGH); digitalWrite(led3, LOW);  digitalWrite(led4, LOW);  delay(180);
}
