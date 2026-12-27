const int sensorPin = A0;
const int enA = 9;
const int in1 = 8;
const int in2 = 7;
int value;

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

  if (value < 300) {
    analogWrite(enA, 0);
    Serial.println("Motor OFF");
  }

  if (value >= 300 && value < 700) {
    analogWrite(enA, 120);
    Serial.println("Motor MEDIUM");
  }

  if (value >= 700) {
    analogWrite(enA, 255);
    Serial.println("Motor HIGH");
  }

  delay(150);
}
