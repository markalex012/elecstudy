const int buttonPin = 2;
const int buzzerPin = 9;
volatile int alarmLevel = 0;
int frequencies[4] = {0, 400, 800, 1500};

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(buttonPin), nextAlarmLevel, FALLING);
  Serial.println("Press interrupt button to increase alarm level.");
}

void loop() {
  if (alarmLevel == 0) {
    noTone(buzzerPin);
  } else {
    tone(buzzerPin, frequencies[alarmLevel]);
  }

  Serial.print("Alarm level = ");
  Serial.println(alarmLevel);
  delay(500);
}

void nextAlarmLevel() {
  alarmLevel++;
  if (alarmLevel > 3) {
    alarmLevel = 0;
  }
}
