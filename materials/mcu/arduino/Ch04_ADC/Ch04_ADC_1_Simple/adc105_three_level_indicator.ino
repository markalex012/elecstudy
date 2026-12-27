const int sensorPin = A0;
const int led1 = 8;
const int led2 = 9;
const int led3 = 10;
int value;

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  value = analogRead(sensorPin);
  Serial.println(value);

  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
  digitalWrite(led3, LOW);

  if (value < 341) {
    digitalWrite(led1, HIGH);
  }

  if (value >= 341 && value < 682) {
    digitalWrite(led2, HIGH);
  }

  if (value >= 682) {
    digitalWrite(led3, HIGH);
  }

  delay(300);
}
