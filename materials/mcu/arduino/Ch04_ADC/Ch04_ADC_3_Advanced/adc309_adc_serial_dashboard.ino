const int sensor1 = A0;
const int sensor2 = A1;
const int sensor3 = A2;
int value1;
int value2;
int value3;

void setup() {
  Serial.begin(9600);
  Serial.println("ADC dashboard started");
}

void loop() {
  value1 = analogRead(sensor1);
  value2 = analogRead(sensor2);
  value3 = analogRead(sensor3);

  Serial.print("A0=");
  Serial.print(value1);
  Serial.print("  A1=");
  Serial.print(value2);
  Serial.print("  A2=");
  Serial.println(value3);
  delay(250);
}
