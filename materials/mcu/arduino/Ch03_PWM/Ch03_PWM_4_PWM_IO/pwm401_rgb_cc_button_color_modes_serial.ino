const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
const int buttonPin = 8;
int mode = 0;
int lastButton = HIGH;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println("Press button to change RGB CC color mode.");
}

void loop() {
  if (digitalRead(buttonPin) == LOW && lastButton == HIGH) {
    mode = mode + 1;
    if (mode > 3) {
      mode = 0;
    }

    Serial.print("Current mode = ");
    Serial.println(mode);
    delay(200);
  }

  lastButton = digitalRead(buttonPin);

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
}
