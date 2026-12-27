const int in1 = 18, in2 = 19, enA = 23, nextButton = 13;
int speeds[] = {0, 70, 120, 180, 255};
int modeValue = 0;
void setup() { Serial.begin(115200); pinMode(nextButton, INPUT_PULLUP); pinMode(in1, OUTPUT); pinMode(in2, OUTPUT); digitalWrite(in1,HIGH); digitalWrite(in2,LOW); ledcSetup(0,1000,8); ledcAttachPin(enA,0); }
void loop() { if (digitalRead(nextButton) == LOW) { modeValue = (modeValue + 1) % 5; Serial.println(speeds[modeValue]); delay(220); } ledcWrite(0, speeds[modeValue]); }
