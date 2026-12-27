#include <SPI.h>

const int ssPin = 10;
char text[] = "HELLO";
int i;

void setup() {
  Serial.begin(9600);
  pinMode(ssPin, OUTPUT);
  digitalWrite(ssPin, HIGH);
  SPI.begin();
  Serial.println("SPI send text as bytes");
}

void loop() {
  digitalWrite(ssPin, LOW);

  for (i = 0; text[i] != 0; i++) {
    SPI.transfer(text[i]);
  }

  digitalWrite(ssPin, HIGH);
  Serial.println("Sent word HELLO");
  delay(1500);
}
