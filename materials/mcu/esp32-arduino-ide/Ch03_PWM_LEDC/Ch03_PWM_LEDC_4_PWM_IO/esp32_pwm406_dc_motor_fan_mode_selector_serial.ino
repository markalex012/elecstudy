const int in1 = 18, in2 = 19, enA = 23;
const int nextButton = 13;
int modeValue = 0; int speeds[] = {0, 90, 160, 255};
void setup() {
  Serial.begin(115200); pinMode(nextButton, INPUT_PULLUP);
  pinMode(in1, OUTPUT); pinMode(in2, OUTPUT); digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  ledcSetup(0, 1000, 8); ledcAttachPin(enA, 0);
}
void loop() {
  if (digitalRead(nextButton) == LOW) { modeValue = (modeValue + 1) % 4; Serial.println(modeValue); delay(220); }
  ledcWrite(0, speeds[modeValue]);
}
