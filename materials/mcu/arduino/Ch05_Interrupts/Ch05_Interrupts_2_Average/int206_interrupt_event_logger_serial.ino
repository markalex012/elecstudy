const int buttonPin = 2;
volatile unsigned long eventCount = 0;
volatile int eventFlag = 0;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(buttonPin), logEvent, FALLING);
  Serial.println("Event logger started.");
}

void loop() {
  if (eventFlag == 1) {
    Serial.print("Interrupt event number ");
    Serial.println(eventCount);
    eventFlag = 0;
  }
}

void logEvent() {
  eventCount++;
  eventFlag = 1;
}
