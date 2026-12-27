const int buttonPin = 2;
volatile unsigned long pressCount = 0;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(buttonPin), countPress, FALLING);
}

void loop() {
  Serial.print("Press count = ");
  Serial.println(pressCount);
  delay(500);
}

void countPress() {
  pressCount++;
}
