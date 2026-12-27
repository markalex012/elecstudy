const int buttonPin = 2;
const int ledPin = 8;
volatile int ledState = LOW;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(buttonPin), toggleLed, FALLING);
}

void loop() {
  digitalWrite(ledPin, ledState);
}

void toggleLed() {
  ledState = !ledState;
}
