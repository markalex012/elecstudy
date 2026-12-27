#include <Wire.h>
#include <Adafruit_BMP280.h>
Adafruit_BMP280 bmp;
void setup() { Serial.begin(115200); Wire.begin(21, 22); bmp.begin(0x76); }
void loop() { Serial.println(bmp.readTemperature()); delay(1000); }
