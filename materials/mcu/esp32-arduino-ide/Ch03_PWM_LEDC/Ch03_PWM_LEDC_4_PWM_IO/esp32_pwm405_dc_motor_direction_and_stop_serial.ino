const int in1 = 18, in2 = 19, enA = 23;
const int dirButton = 13, stopButton = 14;
bool forward = true, stopped = false;
void setup() {
  Serial.begin(115200);
  pinMode(dirButton, INPUT_PULLUP); pinMode(stopButton, INPUT_PULLUP);
  pinMode(in1, OUTPUT); pinMode(in2, OUTPUT);
  ledcSetup(0, 1000, 8); ledcAttachPin(enA, 0);
}
void applyMotor() {
  if (stopped) { ledcWrite(0, 0); return; }
  digitalWrite(in1, forward ? HIGH : LOW); digitalWrite(in2, forward ? LOW : HIGH); ledcWrite(0, 180);
}
void loop() {
  if (digitalRead(dirButton) == LOW) { forward = !forward; stopped = false; Serial.println(forward ? "Forward" : "Backward"); delay(220); }
  if (digitalRead(stopButton) == LOW) { stopped = !stopped; Serial.println(stopped ? "Stop" : "Run"); delay(220); }
  applyMotor();
}
