const int sensorPin = A0;
const int ledPin = 9;
const int buttonPin = 8;
int mode = 0;
int lastButton = HIGH;
int value;
int pwmValue;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println("Press button to switch LED modes: brightness, blink speed, threshold.");
}

void loop() {
  if (digitalRead(buttonPin) == LOW && lastButton == HIGH) {
    mode = mode + 1;
    if (mode > 2) {
      mode = 0;
    }
    Serial.print("Mode = ");
    Serial.println(mode);
    delay(200);
  }

  lastButton = digitalRead(buttonPin);
  value = analogRead(sensorPin);
  pwmValue = map(value, 0, 1023, 0, 255);

  if (mode == 0) {
    analogWrite(ledPin, pwmValue);
  }

  if (mode == 1) {
    digitalWrite(ledPin, HIGH);
    delay(map(value, 0, 1023, 50, 500));
    digitalWrite(ledPin, LOW);
    delay(map(value, 0, 1023, 50, 500));
  }

  if (mode == 2) {
    digitalWrite(ledPin, value > 512);
  }
}
