const int button1 = 2;
const int button2 = 3;
const int led1 = 8;
const int led2 = 9;
volatile int ledState1 = LOW;
volatile int ledState2 = LOW;

void setup() {
  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(button1), toggleLed1, FALLING);
  attachInterrupt(digitalPinToInterrupt(button2), toggleLed2, FALLING);
}

void loop() {
  digitalWrite(led1, ledState1);
  digitalWrite(led2, ledState2);
}

void toggleLed1() {
  ledState1 = !ledState1;
}

void toggleLed2() {
  ledState2 = !ledState2;
}
