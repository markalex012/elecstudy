#include <SPI.h>
#include <SD.h>

const int csPin = 10;

void setup() {
  Serial.begin(9600);
  Serial.println("SD card init test");

  if (SD.begin(csPin)) {
    Serial.println("SD card OK");
  } else {
    Serial.println("SD card failed");
  }
}

void loop() {
}
