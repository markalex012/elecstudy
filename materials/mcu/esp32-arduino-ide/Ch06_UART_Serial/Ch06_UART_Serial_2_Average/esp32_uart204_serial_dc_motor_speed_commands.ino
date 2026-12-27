const int in1 = 18, in2 = 19, enA = 23;

void setup() {
  Serial.begin(115200);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  ledcSetup(0, 1000, 8);
  ledcAttachPin(enA, 0);
  Serial.println("Send speed 0..255");
}

void loop() {
  if (Serial.available()) {
    int speedValue = constrain(Serial.parseInt(), 0, 255);
    ledcWrite(0, speedValue);
    Serial.println(speedValue);
  }
}
