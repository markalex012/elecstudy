const int sensorColor = A0;
const int sensorTone = A1;
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
const int buzzerPin = 8;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
  Serial.println("A0 controls RGB color, A1 controls buzzer tone.");
}

void loop() {
  int colorValue = map(analogRead(sensorColor), 0, 1023, 0, 255);
  int toneValue = map(analogRead(sensorTone), 0, 1023, 300, 1800);

  analogWrite(redPin, colorValue);
  analogWrite(greenPin, 255 - colorValue);
  analogWrite(bluePin, colorValue / 2);
  tone(buzzerPin, toneValue);

  Serial.print("Color=");
  Serial.print(colorValue);
  Serial.print("  Tone=");
  Serial.println(toneValue);
  delay(120);
}
