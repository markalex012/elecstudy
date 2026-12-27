const int in1 = 18, in2 = 19, enA = 23;
const int forwardButton = 13, backButton = 14;
void setup() { Serial.begin(115200); pinMode(forwardButton, INPUT_PULLUP); pinMode(backButton, INPUT_PULLUP); pinMode(in1, OUTPUT); pinMode(in2, OUTPUT); ledcSetup(0,1000,8); ledcAttachPin(enA,0); }
void loop() {
  if (digitalRead(forwardButton) == LOW) { digitalWrite(in1,HIGH); digitalWrite(in2,LOW); ledcWrite(0,180); Serial.println("Forward"); delay(200); }
  if (digitalRead(backButton) == LOW) { digitalWrite(in1,LOW); digitalWrite(in2,HIGH); ledcWrite(0,180); Serial.println("Backward"); delay(200); }
  if (digitalRead(forwardButton) == HIGH && digitalRead(backButton) == HIGH) ledcWrite(0,0);
}
