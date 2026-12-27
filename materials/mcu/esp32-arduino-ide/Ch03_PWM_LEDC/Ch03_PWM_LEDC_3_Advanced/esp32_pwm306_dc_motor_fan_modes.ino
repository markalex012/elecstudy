const int in1 = 18, in2 = 19, enA = 23;
int speeds[] = {70, 140, 220, 255};
void setup() { pinMode(in1, OUTPUT); pinMode(in2, OUTPUT); digitalWrite(in1, HIGH); digitalWrite(in2, LOW); ledcSetup(0, 1000, 8); ledcAttachPin(enA, 0); }
void loop() { for (int i = 0; i < 4; i++) { ledcWrite(0, speeds[i]); delay(1400); } }
