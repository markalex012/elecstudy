const int in1 = 18, in2 = 19, enA = 23;
void setup() { pinMode(in1, OUTPUT); pinMode(in2, OUTPUT); ledcSetup(0, 1000, 8); ledcAttachPin(enA, 0); }
void rampMotor(bool forward) {
  digitalWrite(in1, forward ? HIGH : LOW);
  digitalWrite(in2, forward ? LOW : HIGH);
  for (int speedValue = 0; speedValue <= 200; speedValue++) { ledcWrite(0, speedValue); delay(10); }
  delay(800);
  for (int speedValue = 200; speedValue >= 0; speedValue--) { ledcWrite(0, speedValue); delay(10); }
}
void loop() { rampMotor(true); delay(400); rampMotor(false); delay(400); }
