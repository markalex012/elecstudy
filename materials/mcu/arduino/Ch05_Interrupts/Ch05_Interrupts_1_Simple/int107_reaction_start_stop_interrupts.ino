const int startButton = 2;
const int stopButton = 3;
volatile unsigned long startTime = 0;
volatile unsigned long stopTime = 0;
volatile int finished = 0;

void setup() {
  pinMode(startButton, INPUT_PULLUP);
  pinMode(stopButton, INPUT_PULLUP);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(startButton), startTimer, FALLING);
  attachInterrupt(digitalPinToInterrupt(stopButton), stopTimer, FALLING);
  Serial.println("Press START, then press STOP.");
}

void loop() {
  if (finished == 1) {
    Serial.print("Reaction time ms = ");
    Serial.println(stopTime - startTime);
    finished = 0;
    delay(500);
  }
}

void startTimer() {
  startTime = millis();
}

void stopTimer() {
  stopTime = millis();
  finished = 1;
}
