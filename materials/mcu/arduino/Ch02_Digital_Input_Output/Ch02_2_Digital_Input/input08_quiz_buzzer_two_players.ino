const int player1Button = 2;
const int player2Button = 3;
const int player1Led = 8;
const int player2Led = 9;

void setup() {
  pinMode(player1Button, INPUT_PULLUP);
  pinMode(player2Button, INPUT_PULLUP);
  pinMode(player1Led, OUTPUT);
  pinMode(player2Led, OUTPUT);
}

void loop() {
  digitalWrite(player1Led, LOW);
  digitalWrite(player2Led, LOW);

  while (digitalRead(player1Button) == HIGH && digitalRead(player2Button) == HIGH) {
  }

  if (digitalRead(player1Button) == LOW) {
    digitalWrite(player1Led, HIGH);
    delay(1500);
  }

  if (digitalRead(player2Button) == LOW) {
    digitalWrite(player2Led, HIGH);
    delay(1500);
  }
}
