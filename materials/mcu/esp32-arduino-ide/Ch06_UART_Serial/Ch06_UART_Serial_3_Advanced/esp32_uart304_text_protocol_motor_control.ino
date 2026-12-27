const int in1 = 18, in2 = 19, enA = 23;

void setup() {
  Serial.begin(115200);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  ledcSetup(0, 1000, 8);
  ledcAttachPin(enA, 0);
  Serial.println("Use MOTOR:FWD:120 or MOTOR:BACK:120");
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd.startsWith("MOTOR:FWD:")) {
      digitalWrite(in1, HIGH);
      digitalWrite(in2, LOW);
      ledcWrite(0, constrain(cmd.substring(10).toInt(), 0, 255));
    }
    if (cmd.startsWith("MOTOR:BACK:")) {
      digitalWrite(in1, LOW);
      digitalWrite(in2, HIGH);
      ledcWrite(0, constrain(cmd.substring(11).toInt(), 0, 255));
    }
  }
}
