const int interruptButton = 2;
const int ledPin = 9;
volatile int interruptForce = 0;
char serialMode = 'a';

void setup() {
  pinMode(interruptButton, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(interruptButton), forceManualMode, FALLING);
  Serial.println("Send a for auto PWM, m for manual low level. Interrupt forces full power.");
}

void loop() {
  if (Serial.available() > 0) {
    serialMode = Serial.read();
  }

  if (interruptForce == 1) {
    analogWrite(ledPin, 255);
    Serial.println("Interrupt override active");
  } else {
    if (serialMode == 'a') {
      analogWrite(ledPin, 120);
      Serial.println("Serial mode AUTO");
    }

    if (serialMode == 'm') {
      analogWrite(ledPin, 40);
      Serial.println("Serial mode MANUAL");
    }
  }

  delay(250);
}

void forceManualMode() {
  interruptForce = !interruptForce;
}
