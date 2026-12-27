const int lapButton = 2;
volatile unsigned long lapTime = 0;
volatile int newLap = 0;
unsigned long startTime;

void setup() {
  pinMode(lapButton, INPUT_PULLUP);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(lapButton), saveLap, FALLING);
  startTime = millis();
  Serial.println("Lap timer started. Press interrupt button to save lap.");
}

void loop() {
  if (newLap == 1) {
    Serial.print("Lap time ms = ");
    Serial.println(lapTime);
    newLap = 0;
  }

  delay(100);
}

void saveLap() {
  lapTime = millis() - startTime;
  startTime = millis();
  newLap = 1;
}
