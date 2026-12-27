const int modeButton = 13;
const int leds[] = {2, 4, 5, 18, 19, 21, 22, 23};
int modeValue = 0;
bool lastState = HIGH;
void setup() { pinMode(modeButton, INPUT_PULLUP); for (int i = 0; i < 8; i++) pinMode(leds[i], OUTPUT); }
void writePattern(byte value) { for (int i = 0; i < 8; i++) digitalWrite(leds[i], (value >> i) & 1); }
void loop() {
  bool currentState = digitalRead(modeButton);
  if (lastState == HIGH && currentState == LOW) { modeValue = (modeValue + 1) % 3; delay(200); }
  lastState = currentState;
  if (modeValue == 0) { writePattern(0x18); delay(150); writePattern(0x24); delay(150); }
  if (modeValue == 1) { for (int i = 0; i < 8; i++) { writePattern(1 << i); delay(80); } }
  if (modeValue == 2) { writePattern(0x55); delay(120); writePattern(0xAA); delay(120); }
}
