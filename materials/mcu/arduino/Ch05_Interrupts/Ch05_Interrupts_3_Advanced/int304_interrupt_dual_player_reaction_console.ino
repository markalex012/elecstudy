const int startButton = 2;
const int playerButton = 3;
volatile unsigned long reactionStart = 0;
volatile unsigned long reactionStop = 0;
volatile int started = 0;
volatile int finished = 0;

void setup() {
  pinMode(startButton, INPUT_PULLUP);
  pinMode(playerButton, INPUT_PULLUP);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(startButton), startReaction, FALLING);
  attachInterrupt(digitalPinToInterrupt(playerButton), stopReaction, FALLING);
  Serial.println("Press START interrupt, then PLAYER interrupt.");
}

void loop() {
  if (finished == 1) {
    Serial.print("Reaction time = ");
    Serial.print(reactionStop - reactionStart);
    Serial.println(" ms");
    finished = 0;
    started = 0;
    delay(500);
  }
}

void startReaction() {
  reactionStart = millis();
  started = 1;
}

void stopReaction() {
  if (started == 1) {
    reactionStop = millis();
    finished = 1;
  }
}
