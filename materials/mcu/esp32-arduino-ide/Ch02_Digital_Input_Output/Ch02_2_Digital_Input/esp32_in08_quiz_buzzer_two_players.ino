const int player1 = 13;
const int player2 = 14;
const int led1 = 2;
const int led2 = 4;

void setup() {
  Serial.begin(115200);
  pinMode(player1, INPUT_PULLUP);
  pinMode(player2, INPUT_PULLUP);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
}

void loop() {
  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);

  while (digitalRead(player1) == HIGH && digitalRead(player2) == HIGH) {
  }

  if (digitalRead(player1) == LOW) {
    digitalWrite(led1, HIGH);
    Serial.println("Player 1 wins");
  } else {
    digitalWrite(led2, HIGH);
    Serial.println("Player 2 wins");
  }
  delay(1500);
}
