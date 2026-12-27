#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
Adafruit_SSD1306 display(128, 64, &Wire, -1);
const int sensorPin = 34;
void setup() { analogSetPinAttenuation(sensorPin, ADC_11db); Wire.begin(21, 22); display.begin(SSD1306_SWITCHCAPVCC, 0x3C); }
void loop() { int value=analogRead(sensorPin); display.clearDisplay(); display.setTextSize(1); display.setTextColor(SSD1306_WHITE); display.setCursor(0,0); display.print("ADC: "); display.println(value); display.display(); delay(250); }
