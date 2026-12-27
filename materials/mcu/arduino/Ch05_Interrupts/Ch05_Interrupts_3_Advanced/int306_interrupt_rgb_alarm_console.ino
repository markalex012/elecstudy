const int alarmButton = 2;
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
volatile int alarmMode = 0;

void setup() {
  pinMode(alarmButton, INPUT_PULLUP);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(alarmButton), nextAlarmMode, FALLING);
  Serial.println("Interrupt button changes alarm color mode.");
}

void loop() {
  if (alarmMode == 0) {
    analogWrite(redPin, 0);
    analogWrite(greenPin, 255);
    analogWrite(bluePin, 0);
  }

  if (alarmMode == 1) {
    analogWrite(redPin, 255);
    analogWrite(greenPin, 180);
    analogWrite(bluePin, 0);
  }

  if (alarmMode == 2) {
    analogWrite(redPin, 255);
    analogWrite(greenPin, 0);
    analogWrite(bluePin, 0);
  }

  Serial.print("Alarm mode = ");
  Serial.println(alarmMode);
  delay(300);
}

void nextAlarmMode() {
  alarmMode++;
  if (alarmMode > 2) {
    alarmMode = 0;
  }
}
