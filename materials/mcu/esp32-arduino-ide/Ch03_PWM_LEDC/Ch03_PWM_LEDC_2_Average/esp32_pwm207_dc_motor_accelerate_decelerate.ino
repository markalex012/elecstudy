const int in1 = 18, in2 = 19, enA = 23;
void setup() {
  pinMode(in1, OUTPUT); pinMode(in2, OUTPUT);
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  ledcSetup(0, 1000, 8); ledcAttachPin(enA, 0);
}
void loop() {
  for (int speedValue = 0; speedValue <= 255; speedValue++) { ledcWrite(0, speedValue); delay(15); }
  for (int speedValue = 255; speedValue >= 0; speedValue--) { ledcWrite(0, speedValue); delay(15); }
}
