const int freezeButton = 2;
const int sensorPin = A0;
volatile int frozen = 0;
int frozenValue = 0;

void setup() {
  pinMode(freezeButton, INPUT_PULLUP);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(freezeButton), toggleFreeze, FALLING);
  Serial.println("Interrupt button freezes and unfreezes ADC display.");
}

void loop() {
  int value = analogRead(sensorPin);

  if (frozen == 0) {
    frozenValue = value;
    Serial.print("Live ADC = ");
    Serial.println(value);
  } else {
    Serial.print("Frozen ADC = ");
    Serial.println(frozenValue);
  }

  delay(200);
}

void toggleFreeze() {
  frozen = !frozen;
}
