#include <SPI.h>
#include <SD.h>
const int sdCs = 5;
const int adcCs = 27;
int readMCP3008(byte channel) { digitalWrite(adcCs, LOW); SPI.transfer(0x01); byte highByte = SPI.transfer((0x08 | channel) << 4); byte lowByte = SPI.transfer(0x00); digitalWrite(adcCs, HIGH); return ((highByte & 0x03) << 8) | lowByte; }
void setup() { Serial.begin(115200); pinMode(adcCs, OUTPUT); SPI.begin(18,19,23,sdCs); SD.begin(sdCs); }
void loop() { File file = SD.open("/adc_log.txt", FILE_APPEND); file.println(readMCP3008(0)); file.close(); delay(1000); }
