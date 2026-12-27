#include <SPI.h>
#include <SD.h>
const int sdCs = 5;
const int latchPin = 27;
void setup() { Serial.begin(115200); pinMode(latchPin, OUTPUT); SPI.begin(18,19,23,sdCs); SD.begin(sdCs); }
void loop() {
  digitalWrite(latchPin, LOW);
  SPI.transfer(0x3C);
  digitalWrite(latchPin, HIGH);
  File file = SD.open("/station.txt", FILE_APPEND);
  file.println("SPI station tick");
  file.close();
  delay(1000);
}
