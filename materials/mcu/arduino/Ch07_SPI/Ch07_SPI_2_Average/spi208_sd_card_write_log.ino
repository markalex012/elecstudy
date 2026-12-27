#include <SPI.h>
#include <SD.h>

const int csPin = 10;

void setup() {
  Serial.begin(9600);
  if (SD.begin(csPin)) {
    File logFile = SD.open("log.txt", FILE_WRITE);

    if (logFile) {
      logFile.println("Arduino SPI log line");
      logFile.close();
      Serial.println("Log written to SD");
    } else {
      Serial.println("File open failed");
    }
  } else {
    Serial.println("SD init failed");
  }
}

void loop() {
}
