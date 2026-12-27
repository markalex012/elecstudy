const int in1 = 18, in2 = 19, enA = 23, modeButton = 13;
bool turboMode = false;
void setup() {
  Serial.begin(115200); pinMode(modeButton, INPUT_PULLUP);
  pinMode(in1, OUTPUT); pinMode(in2, OUTPUT); digitalWrite(in1,HIGH); digitalWrite(in2,LOW);
  ledcSetup(0,1000,8); ledcAttachPin(enA,0);
}
void loop() {
  if (digitalRead(modeButton) == LOW) { turboMode = !turboMode; Serial.println(turboMode ? "TURBO" : "ECO"); delay(220); }
  ledcWrite(0, turboMode ? 230 : 110);
}
