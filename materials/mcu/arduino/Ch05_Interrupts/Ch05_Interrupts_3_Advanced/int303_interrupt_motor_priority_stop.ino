const int stopButton = 2;
const int sensorPin = A0;
const int enA = 9;
const int in1 = 8;
const int in2 = 7;
volatile int emergencyStop = 0;

void setup() {
  pinMode(stopButton, INPUT_PULLUP);
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(stopButton), stopMotorNow, FALLING);
  Serial.println("Interrupt button is emergency stop for motor.");
}

void loop() {
  if (emergencyStop == 0) {
    int speedValue = map(analogRead(sensorPin), 0, 1023, 0, 255);
    analogWrite(enA, speedValue);
    Serial.print("Motor speed = ");
    Serial.println(speedValue);
  } else {
    analogWrite(enA, 0);
    Serial.println("Emergency stop active");
  }

  delay(150);
}

void stopMotorNow() {
  emergencyStop = 1;
}
