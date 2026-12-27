const int in1 = 18, in2 = 19, enA = 23, upButton = 13, downButton = 14;
int speedValue = 120;
void setup() {
  Serial.begin(115200);
  pinMode(upButton, INPUT_PULLUP); pinMode(downButton, INPUT_PULLUP);
  pinMode(in1, OUTPUT); pinMode(in2, OUTPUT); digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  ledcSetup(0, 1000, 8); ledcAttachPin(enA, 0);
  Serial.println("Use buttons to change motor speed.");
}
void loop() {
  if (digitalRead(upButton) == LOW) { speedValue += 20; if (speedValue > 255) speedValue = 255; Serial.println(speedValue); delay(180); }
  if (digitalRead(downButton) == LOW) { speedValue -= 20; if (speedValue < 0) speedValue = 0; Serial.println(speedValue); delay(180); }
  ledcWrite(0, speedValue);
}
