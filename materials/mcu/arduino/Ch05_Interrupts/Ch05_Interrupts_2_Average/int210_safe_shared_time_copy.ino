const int buttonPin = 2;
volatile unsigned long lastInterruptTime = 0;
unsigned long safeTimeCopy = 0;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(buttonPin), saveInterruptTime, FALLING);
  Serial.println("Press interrupt button to save time stamp.");
}

void loop() {
  noInterrupts();
  safeTimeCopy = lastInterruptTime;
  interrupts();

  Serial.print("Last interrupt millis = ");
  Serial.println(safeTimeCopy);
  delay(500);
}

void saveInterruptTime() {
  lastInterruptTime = millis();
}
