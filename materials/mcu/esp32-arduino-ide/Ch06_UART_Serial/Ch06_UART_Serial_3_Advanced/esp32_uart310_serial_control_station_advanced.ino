const int ledPin = 2;
int pwmValue = 0;

void setup() {
  Serial.begin(115200);
  ledcSetup(0, 5000, 8);
  ledcAttachPin(ledPin, 0);
  Serial.println("Commands: LED:ON, LED:OFF, PWM:0..255");
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd == "LED:ON") ledcWrite(0, 255);
    if (cmd == "LED:OFF") ledcWrite(0, 0);
    if (cmd.startsWith("PWM:")) {
      pwmValue = constrain(cmd.substring(4).toInt(), 0, 255);
      ledcWrite(0, pwmValue);
    }
  }
}
