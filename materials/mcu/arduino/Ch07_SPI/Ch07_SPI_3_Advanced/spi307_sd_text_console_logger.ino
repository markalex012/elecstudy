#include <SPI.h>
#include <SD.h>

const int csPin = 10;
String text;

void setup() {
  Serial.begin(9600);
  if (SD.begin(csPin)) {
    Serial.println("Type text lines to save to SD card");
  } else {
    Serial.println("SD init failed");
  }
}

void loop() {
  if (Serial.available() > 0) {
    text = Serial.readStringUntil('\n');
    text.trim();

    File logFile = SD.open("notes.txt", FILE_WRITE);
    if (logFile) {
      logFile.println(text);
      logFile.close();
      Serial.println("Line saved");
    }
  }
}
