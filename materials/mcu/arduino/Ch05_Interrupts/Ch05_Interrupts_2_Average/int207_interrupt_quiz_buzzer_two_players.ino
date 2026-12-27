const int player1Button = 2;
const int player2Button = 3;
const int led1 = 8;
const int led2 = 9;
volatile int winner = 0;

void setup() {
  pinMode(player1Button, INPUT_PULLUP);
  pinMode(player2Button, INPUT_PULLUP);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(player1Button), player1Wins, FALLING);
  attachInterrupt(digitalPinToInterrupt(player2Button), player2Wins, FALLING);
  Serial.println("Quiz buzzer ready. First press wins.");
}

void loop() {
  if (winner == 1) {
    digitalWrite(led1, HIGH);
    digitalWrite(led2, LOW);
    Serial.println("Player 1 wins");
    delay(1000);
    winner = 0;
    digitalWrite(led1, LOW);
  }

  if (winner == 2) {
    digitalWrite(led1, LOW);
    digitalWrite(led2, HIGH);
    Serial.println("Player 2 wins");
    delay(1000);
    winner = 0;
    digitalWrite(led2, LOW);
  }
}

void player1Wins() {
  if (winner == 0) {
    winner = 1;
  }
}

void player2Wins() {
  if (winner == 0) {
    winner = 2;
  }
}
