const int interruptButton = 2;
const int sensorPin = A0;
const int ledPin = 9;
volatile int overrideMode = 0;

void setup() {
  pinMode(interruptButton, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(interruptButton), toggleOverride, FALLING);
  Serial.println("Interrupt button toggles AUTO and OVERRIDE LED mode.");
}

void loop() {
  int sensorValue = analogRead(sensorPin);

  if (overrideMode == 0) {
    analogWrite(ledPin, map(sensorValue, 0, 1023, 0, 255));
    Serial.print("AUTO mode, ADC = ");
    Serial.println(sensorValue);
  } else {
    analogWrite(ledPin, 255);
    Serial.println("OVERRIDE mode, LED forced ON");
  }

  delay(150);
}

void toggleOverride() {
  overrideMode = !overrideMode;
}
