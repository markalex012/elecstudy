const int sensorPin = A0;
const int led1 = 8;
const int led2 = 9;
const int led3 = 10;
const int led4 = 11;
const int led5 = 12;
int value;
int level;

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(led4, OUTPUT);
  pinMode(led5, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  value = analogRead(sensorPin);
  level = map(value, 0, 1023, 0, 5);

  digitalWrite(led1, level >= 1);
  digitalWrite(led2, level >= 2);
  digitalWrite(led3, level >= 3);
  digitalWrite(led4, level >= 4);
  digitalWrite(led5, level >= 5);

  Serial.print("Level = ");
  Serial.println(level);
  delay(100);
}
