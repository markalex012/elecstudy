#include <SPI.h>
#include <SD.h>
const int csPin = 5;
void setup() { Serial.begin(115200); SD.begin(csPin); Serial.println("Type text to save."); }
void loop() {
  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    File file = SD.open("/console.txt", FILE_APPEND);
    file.println(line);
    file.close();
  }
}
