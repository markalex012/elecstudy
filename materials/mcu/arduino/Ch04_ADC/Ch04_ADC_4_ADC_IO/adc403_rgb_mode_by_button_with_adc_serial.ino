const int sensorPin = A0;
const int modeButton = 8;
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
int mode = 0;
int lastButton = HIGH;
int value;
int pwmValue;

void setup() {
  pinMode(modeButton, INPUT_PULLUP);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  Serial.begin(9600);
  Serial.println("Button changes RGB mode. Potentiometer controls color or brightness.");
}

void loop() {
  if (digitalRead(modeButton) == LOW && lastButton == HIGH) {
    mode = mode + 1;
    if (mode > 2) {
      mode = 0;
    }
    Serial.print("RGB mode = ");
    Serial.println(mode);
    delay(200);
  }

  lastButton = digitalRead(modeButton);
  value = analogRead(sensorPin);
  pwmValue = map(value, 0, 1023, 0, 255);

  if (mode == 0) {
    analogWrite(redPin, pwmValue);
    analogWrite(greenPin, 0);
    analogWrite(bluePin, 255 - pwmValue);
  }

  if (mode == 1) {
    analogWrite(redPin, 255 - pwmValue);
    analogWrite(greenPin, pwmValue);
    analogWrite(bluePin, 80);
  }

  if (mode == 2) {
    analogWrite(redPin, pwmValue);
    analogWrite(greenPin, pwmValue);
    analogWrite(bluePin, pwmValue);
  }
}
