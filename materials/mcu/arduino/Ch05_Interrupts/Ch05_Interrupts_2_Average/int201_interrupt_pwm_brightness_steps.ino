const int buttonPin = 2;
const int ledPin = 9;
volatile int level = 0;
int pwmLevels[5] = {0, 64, 128, 192, 255};

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(buttonPin), nextBrightness, FALLING);
  Serial.println("Press interrupt button to change PWM brightness.");
}

void loop() {
  analogWrite(ledPin, pwmLevels[level]);
  Serial.print("Brightness PWM = ");
  Serial.println(pwmLevels[level]);
  delay(400);
}

void nextBrightness() {
  level++;
  if (level > 4) {
    level = 0;
  }
}
