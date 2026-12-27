void setup() { Serial.begin(115200); }
void loop() { if (Serial.available()) { int value = constrain(Serial.parseInt(), 0, 255); dacWrite(25, value); Serial.println(value); } }
