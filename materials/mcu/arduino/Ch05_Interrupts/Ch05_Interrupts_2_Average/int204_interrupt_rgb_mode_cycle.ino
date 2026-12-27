const int buttonPin = 2;
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
volatile int mode = 0;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(buttonPin), nextMode, FALLING);
  Serial.println("Press interrupt button to cycle RGB modes.");
}

void loop() {
  if (mode == 0) {
    analogWrite(redPin, 255);
    analogWrite(greenPin, 0);
    analogWrite(bluePin, 0);
  }

  if (mode == 1) {
    analogWrite(redPin, 0);
    analogWrite(greenPin, 255);
    analogWrite(bluePin, 0);
  }

  if (mode == 2) {
    analogWrite(redPin, 0);
    analogWrite(greenPin, 0);
    analogWrite(bluePin, 255);
  }

  if (mode == 3) {
    analogWrite(redPin, 255);
    analogWrite(greenPin, 255);
    analogWrite(bluePin, 255);
  }

  Serial.print("RGB mode = ");
  Serial.println(mode);
  delay(400);
}

void nextMode() {
  mode++;
  if (mode > 3) {
    mode = 0;
  }
}
