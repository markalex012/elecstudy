const int in1 = 18, in2 = 19, enA = 23;
void setup() {
  pinMode(in1, OUTPUT); pinMode(in2, OUTPUT);
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  ledcSetup(0, 1000, 8); ledcAttachPin(enA, 0);
}
void loop() {
  ledcWrite(0, 80); delay(1500);
  ledcWrite(0, 160); delay(1500);
  ledcWrite(0, 255); delay(1500);
}
