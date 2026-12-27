const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
const int redButton = 8;
const int greenButton = 7;
const int blueButton = 6;
int redValue = 0;
int greenValue = 0;
int blueValue = 0;
int lastRed = HIGH;
int lastGreen = HIGH;
int lastBlue = HIGH;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(redButton, INPUT_PULLUP);
  pinMode(greenButton, INPUT_PULLUP);
  pinMode(blueButton, INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println("Press R/G/B buttons to add color in steps of 51.");
}

void loop() {
  if (digitalRead(redButton) == LOW && lastRed == HIGH) {
    redValue = redValue + 51;
    if (redValue > 255) {
      redValue = 0;
    }
    printValues();
    delay(200);
  }

  if (digitalRead(greenButton) == LOW && lastGreen == HIGH) {
    greenValue = greenValue + 51;
    if (greenValue > 255) {
      greenValue = 0;
    }
    printValues();
    delay(200);
  }

  if (digitalRead(blueButton) == LOW && lastBlue == HIGH) {
    blueValue = blueValue + 51;
    if (blueValue > 255) {
      blueValue = 0;
    }
    printValues();
    delay(200);
  }

  lastRed = digitalRead(redButton);
  lastGreen = digitalRead(greenButton);
  lastBlue = digitalRead(blueButton);

  analogWrite(redPin, redValue);
  analogWrite(greenPin, greenValue);
  analogWrite(bluePin, blueValue);
}

void printValues() {
  Serial.print("R=");
  Serial.print(redValue);
  Serial.print(" G=");
  Serial.print(greenValue);
  Serial.print(" B=");
  Serial.println(blueValue);
}
