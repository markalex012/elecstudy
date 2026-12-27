const int buttonPin = 2;
volatile unsigned long eventCount = 0;
unsigned long safeCopy = 0;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(buttonPin), countEvent, FALLING);
}

void loop() {
  noInterrupts();
  safeCopy = eventCount;
  interrupts();

  Serial.print("Safe counter copy = ");
  Serial.println(safeCopy);
  delay(500);
}

void countEvent() {
  eventCount++;
}
