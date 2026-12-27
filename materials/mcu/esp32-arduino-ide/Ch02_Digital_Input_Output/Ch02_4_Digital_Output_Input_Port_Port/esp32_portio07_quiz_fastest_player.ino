const int player1 = 13;
const int player2 = 14;
const int leds[] = {2, 4, 5, 18, 19, 21, 22, 23};
void setup() { Serial.begin(115200); pinMode(player1, INPUT_PULLUP); pinMode(player2, INPUT_PULLUP); for (int i = 0; i < 8; i++) pinMode(leds[i], OUTPUT); }
void loop() {
  for (int i = 0; i < 8; i++) digitalWrite(leds[i], LOW);
  while (digitalRead(player1) == HIGH && digitalRead(player2) == HIGH) {}
  if (digitalRead(player1) == LOW) { for (int i = 0; i < 4; i++) digitalWrite(leds[i], HIGH); Serial.println("Player 1"); }
  else { for (int i = 4; i < 8; i++) digitalWrite(leds[i], HIGH); Serial.println("Player 2"); }
  delay(1500);
}
