const int ledPin = 2;

void setup() {
  Serial.begin(115200);
  ledcSetup(0, 5000, 8);
  ledcAttachPin(ledPin, 0);
  Serial.println("Send brightness 0..255");
}

void loop() {
  if (Serial.available()) {
    int value = Serial.parseInt();
    value = constrain(value, 0, 255);
    ledcWrite(0, value);
    Serial.println(value);
  }
}
