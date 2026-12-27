const int alarmButton = 2;
const int resetButton = 3;
const int ledPin = 8;
volatile int alarmLatched = 0;

void setup() {
  pinMode(alarmButton, INPUT_PULLUP);
  pinMode(resetButton, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(alarmButton), setAlarm, FALLING);
  attachInterrupt(digitalPinToInterrupt(resetButton), resetAlarm, FALLING);
}

void loop() {
  digitalWrite(ledPin, alarmLatched);
}

void setAlarm() {
  alarmLatched = 1;
}

void resetAlarm() {
  alarmLatched = 0;
}
