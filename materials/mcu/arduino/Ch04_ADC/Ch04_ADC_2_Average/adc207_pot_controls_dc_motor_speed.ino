const int sensorPin = A0;
const int enA = 9;
const int in1 = 8;
const int in2 = 7;
int value;
int speedValue;

void setup() {
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  Serial.begin(9600);
}

void loop() {
  value = analogRead(sensorPin);
  speedValue = map(value, 0, 1023, 0, 255);

  analogWrite(enA, speedValue);

  Serial.print("Motor speed = ");
  Serial.println(speedValue);
  delay(100);
}
