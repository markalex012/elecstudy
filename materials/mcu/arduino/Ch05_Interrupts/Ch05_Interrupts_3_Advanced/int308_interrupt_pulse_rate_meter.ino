const int pulsePin = 2;
volatile unsigned long pulseCount = 0;
unsigned long lastTime = 0;
unsigned long lastCount = 0;

void setup() {
  pinMode(pulsePin, INPUT_PULLUP);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(pulsePin), countPulse, FALLING);
  lastTime = millis();
}

void loop() {
  if (millis() - lastTime >= 1000) {
    noInterrupts();
    unsigned long currentCount = pulseCount;
    interrupts();

    Serial.print("Pulses per second = ");
    Serial.println(currentCount - lastCount);

    lastCount = currentCount;
    lastTime = millis();
  }
}

void countPulse() {
  pulseCount++;
}
