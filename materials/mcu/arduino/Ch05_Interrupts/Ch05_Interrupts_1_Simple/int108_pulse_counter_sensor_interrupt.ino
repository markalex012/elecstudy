const int sensorPin = 2;
volatile unsigned long pulseCount = 0;

void setup() {
  pinMode(sensorPin, INPUT_PULLUP);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(sensorPin), countPulse, FALLING);
}

void loop() {
  Serial.print("Pulses = ");
  Serial.println(pulseCount);
  delay(1000);
}

void countPulse() {
  pulseCount++;
}
