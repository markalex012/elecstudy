const int ledPin = 2;

void setup() {
  Serial.begin(115200);
  ledcSetup(0, 5000, 8);
  ledcAttachPin(ledPin, 0);
  Serial.println("Use PWM:number");
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd.startsWith("PWM:")) {
      int value = constrain(cmd.substring(4).toInt(), 0, 255);
      ledcWrite(0, value);
    }
  }
}
