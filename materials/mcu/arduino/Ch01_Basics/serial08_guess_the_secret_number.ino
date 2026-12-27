int secretNumber = 7;
int userNumber = 0;

void setup() {
  Serial.begin(9600);
  Serial.println("Guess the secret number from 0 to 9.");
  Serial.println("Send one digit.");
}

void loop() {
  if (Serial.available() > 0) {
    userNumber = Serial.read() - '0';

    Serial.print("Your number: ");
    Serial.println(userNumber);

    if (userNumber == secretNumber) {
      Serial.println("Correct!");
    }

    if (userNumber < secretNumber) {
      Serial.println("Too small.");
    }

    if (userNumber > secretNumber) {
      Serial.println("Too big.");
    }
  }
}
