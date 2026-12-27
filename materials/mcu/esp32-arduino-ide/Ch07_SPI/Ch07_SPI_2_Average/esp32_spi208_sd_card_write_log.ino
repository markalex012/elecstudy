#include <SPI.h>
#include <SD.h>
const int csPin = 5;
void setup() {
  Serial.begin(115200);
  if (SD.begin(csPin)) {
    File file = SD.open("/log.txt", FILE_APPEND);
    file.println("ESP32 log line");
    file.close();
  }
}
void loop() {}
