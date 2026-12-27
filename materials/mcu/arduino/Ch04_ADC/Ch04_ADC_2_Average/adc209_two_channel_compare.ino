const int sensorPin1 = A0;
const int sensorPin2 = A1;
const int led1 = 8;
const int led2 = 9;
int value1;
int value2;

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  value1 = analogRead(sensorPin1);
  value2 = analogRead(sensorPin2);

  if (value1 > value2) {
    digitalWrite(led1, HIGH);
    digitalWrite(led2, LOW);
  } else {
    digitalWrite(led1, LOW);
    digitalWrite(led2, HIGH);
  }

  Serial.print("A0 = ");
  Serial.print(value1);
  Serial.print("  A1 = ");
  Serial.println(value2);
  delay(200);
}
