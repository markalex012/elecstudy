#include <SPI.h>
#include <SD.h>
const int csPin = 5;
void setup() { Serial.begin(115200); if (SD.begin(csPin)) Serial.println("SD OK"); else Serial.println("SD FAIL"); }
void loop() {}
